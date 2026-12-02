#include "cpu.h"

Core cores[NUM_CORES];
uint8_t current_core = 0;

void cpu_init() {
    for (int i = 0; i < NUM_CORES; i++) {
        cores[i].pc = 0;
        cores[i].regs.fill(0);
        cores[i].flags = {0, 0, 0, 0};
        cores[i].active = (i == 0);
        cores[i].halted = false;
        cores[i].type = (i < 2) ? CORE_EFFICIENCY : CORE_POWER;
        cores[i].pipeline_stage = 0;
        cores[i].pipe_opcode = 0;
        cores[i].pipe_operand1 = 0;
        cores[i].pipe_operand2 = 0;
        cores[i].pipe_addr = 0;
    }

    uint16_t reset_vec = read_word(0x0000);
    cores[0].pc = reset_vec;
}

void cpu_reset() {
    cpu_init();
}

uint8_t get_reg(uint8_t core_id, uint8_t reg_num) {
    return cores[core_id].regs[reg_num & 0xF];
}

void set_reg(uint8_t core_id, uint8_t reg_num, uint8_t value) {
    cores[core_id].regs[reg_num & 0xF] = value;
    cores[core_id].flags.zero = (value == 0);
    cores[core_id].flags.negative = (value & 0x80);
}

void push_stack(uint8_t core_id, uint8_t value) {
    uint16_t sp = (cores[core_id].regs[14] << 8) | cores[core_id].regs[15];
    if (sp > STACK_BASE) {
        RAM[--sp] = value;
        cores[core_id].regs[14] = (sp >> 8) & 0xFF;
        cores[core_id].regs[15] = sp & 0xFF;
    }
}

uint8_t pop_stack(uint8_t core_id) {
    uint16_t sp = (cores[core_id].regs[14] << 8) | cores[core_id].regs[15];
    if (sp < 0xFFFF) {
        uint8_t value = RAM[sp++];
        cores[core_id].regs[14] = (sp >> 8) & 0xFF;
        cores[core_id].regs[15] = sp & 0xFF;
        return value;
    }
    return 0;
}

bool check_condition(uint8_t core_id, uint8_t opcode) {
    switch (opcode) {
        case OP_JZ:   return cores[core_id].flags.zero;
        case OP_JN:   return cores[core_id].flags.negative;
        case OP_JC:   return cores[core_id].flags.carry;
        case OP_JNZ:  return !cores[core_id].flags.zero;
        case OP_JNN:  return !cores[core_id].flags.negative;
        case OP_JNC:  return !cores[core_id].flags.carry;
        default:      return true;
    }
}

void core_fetch(uint8_t core_id) {
    if (cores[core_id].halted || !cores[core_id].active) return;

    Core& core = cores[core_id];
    core.pipe_opcode = ROM[core.pc++];
    uint8_t word_count = core.pipe_opcode & 0x03;
    core.pipe_opcode >>= 2;

    if (word_count >= 1) core.pipe_operand1 = ROM[core.pc++];
    if (word_count >= 2) core.pipe_operand2 = ROM[core.pc++];
    if (word_count == 3) {
        core.pipe_addr = read_word(core.pc);
        core.pc += 2;
    }
}

void core_decode(uint8_t core_id) {
    if (cores[core_id].type == CORE_POWER) {
        cores[core_id].pipeline_stage = 1;
    }
}

void core_execute(uint8_t core_id) {
    if (cores[core_id].halted || !cores[core_id].active) return;

    Core& core = cores[core_id];
    uint8_t opcode = core.pipe_opcode;
    uint8_t op1 = core.pipe_operand1;
    uint8_t op2 = core.pipe_operand2;
    uint16_t addr = core.pipe_addr;

    uint8_t reg_a = (op1 >> 4) & 0xF;
    uint8_t reg_b = op1 & 0xF;
    uint8_t reg_c = (op2 >> 4) & 0xF;

    uint16_t result16 = 0;
    uint16_t indirect_addr = 0;

    switch (opcode) {
        case OP_NOP:
            break;

        case OP_MOV:
            set_reg(core_id, reg_b, get_reg(core_id, reg_a));
            break;

        case OP_MOVI:
            set_reg(core_id, reg_a, op2);
            break;

        case OP_SWAP: {
            uint8_t tmp = get_reg(core_id, reg_a);
            set_reg(core_id, reg_a, get_reg(core_id, reg_b));
            set_reg(core_id, reg_b, tmp);
            break;
        }

        case OP_LOAD:
            set_reg(core_id, reg_b, RAM[addr]);
            break;

        case OP_STORE:
            RAM[addr] = get_reg(core_id, reg_a);
            break;

        case OP_STOREI:
            RAM[addr] = op2;
            break;

        case OP_LOAD_IND:
            indirect_addr = (get_reg(core_id, reg_b) << 8) | get_reg(core_id, reg_c);
            set_reg(core_id, reg_a, RAM[indirect_addr]);
            break;

        case OP_STORE_IND:
            indirect_addr = (get_reg(core_id, reg_b) << 8) | get_reg(core_id, reg_c);
            RAM[indirect_addr] = get_reg(core_id, reg_a);
            break;

        case OP_PUSH:
            push_stack(core_id, get_reg(core_id, reg_a));
            break;

        case OP_POP:
            set_reg(core_id, reg_a, pop_stack(core_id));
            break;

        case OP_CALL: {
            uint16_t ret_addr = core.pc;
            push_stack(core_id, (ret_addr >> 8) & 0xFF);
            push_stack(core_id, ret_addr & 0xFF);
            core.pc = addr;
            break;
        }

        case OP_RET: {
            uint8_t lo = pop_stack(core_id);
            uint8_t hi = pop_stack(core_id);
            core.pc = (hi << 8) | lo;
            break;
        }

        case OP_ADD: {
            result16 = get_reg(core_id, reg_a) + get_reg(core_id, reg_b);
            core.flags.carry = (result16 > 0xFF);
            set_reg(core_id, reg_c, result16 & 0xFF);
            break;
        }

        case OP_SUB: {
            uint8_t a = get_reg(core_id, reg_a);
            uint8_t b = get_reg(core_id, reg_b);
            core.flags.carry = (a < b);
            set_reg(core_id, reg_c, a - b);
            break;
        }

        case OP_MUL: {
            result16 = get_reg(core_id, reg_a) * get_reg(core_id, reg_b);
            core.flags.carry = (result16 > 0xFF);
            set_reg(core_id, reg_c, result16 & 0xFF);
            break;
        }

        case OP_DIV: {
            uint8_t a = get_reg(core_id, reg_a);
            uint8_t b = get_reg(core_id, reg_b);
            if (b != 0) {
                set_reg(core_id, reg_c, a / b);
            }
            break;
        }

        case OP_LSHIFT: {
            uint8_t val = get_reg(core_id, reg_a);
            uint8_t shift = get_reg(core_id, reg_b) & 0x7;
            core.flags.carry = (val >> (8 - shift)) & 1;
            set_reg(core_id, reg_c, val << shift);
            break;
        }

        case OP_RSHIFT: {
            uint8_t val = get_reg(core_id, reg_a);
            uint8_t shift = get_reg(core_id, reg_b) & 0x7;
            core.flags.carry = (val >> (shift - 1)) & 1;
            set_reg(core_id, reg_c, val >> shift);
            break;
        }

        case OP_INC:
            set_reg(core_id, reg_a, get_reg(core_id, reg_a) + 1);
            break;

        case OP_DEC:
            set_reg(core_id, reg_a, get_reg(core_id, reg_a) - 1);
            break;

        case OP_JMP:
            core.pc = addr;
            break;

        case OP_JZ:
        case OP_JN:
        case OP_JC:
        case OP_JNZ:
        case OP_JNN:
            if (check_condition(core_id, opcode)) {
                core.pc = addr;
            }
            break;

        case OP_AND:
            set_reg(core_id, reg_c, get_reg(core_id, reg_a) & get_reg(core_id, reg_b));
            break;

        case OP_OR:
            set_reg(core_id, reg_c, get_reg(core_id, reg_a) | get_reg(core_id, reg_b));
            break;

        case OP_XOR:
            set_reg(core_id, reg_c, get_reg(core_id, reg_a) ^ get_reg(core_id, reg_b));
            break;

        case OP_NOT:
            set_reg(core_id, reg_b, ~get_reg(core_id, reg_a));
            break;

        case OP_SET_C2:
            cores[1].pc = addr;
            break;

        case OP_SET_C3:
            cores[2].pc = addr;
            break;

        case OP_SET_C4:
            cores[3].pc = addr;
            break;

        case OP_TOGGLE_C2:
            cores[1].active = !cores[1].active;
            break;

        case OP_TOGGLE_C3:
            cores[2].active = !cores[2].active;
            break;

        case OP_TOGGLE_C4:
            cores[3].active = !cores[3].active;
            break;

        case OP_RESET:
            cpu_reset();
            break;

        case OP_HALT:
            core.halted = true;
            break;

        default:
            break;
    }

    if (core.type == CORE_POWER) {
        core.pipeline_stage = 2;
    }
}

void core_pipeline_step(uint8_t core_id) {
    Core& core = cores[core_id];
    if (core.halted || !core.active) return;

    if (core.type == CORE_EFFICIENCY) {
        core_fetch(core_id);
        core_decode(core_id);
        core_execute(core_id);
    } else {
        switch (core.pipeline_stage) {
            case 0:
                core_fetch(core_id);
                core.pipeline_stage = 1;
                break;
            case 1:
                core_decode(core_id);
                core_fetch(core_id);
                core.pipeline_stage = 2;
                break;
            case 2:
                core_execute(core_id);
                core_decode(core_id);
                core_fetch(core_id);
                break;
        }
    }
}

void cpu_step() {
    for (int i = 0; i < NUM_CORES; i++) {
        if (cores[i].active && !cores[i].halted) {
            core_pipeline_step(i);
        }
    }
}