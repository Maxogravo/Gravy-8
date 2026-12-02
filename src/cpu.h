#ifndef CPU_H
#define CPU_H

#include <cstdint>
#include <array>
#include "memory.h"

#define NUM_CORES 4
#define NUM_REGS 16
#define STACK_BASE 0x1200

enum CoreType {
    CORE_EFFICIENCY = 0,
    CORE_POWER = 1
};

enum Opcode : uint8_t {
    OP_NOP        = 0x00,
    OP_MOV        = 0x01,
    OP_MOVI       = 0x02,
    OP_SWAP       = 0x03,
    OP_LOAD       = 0x04,
    OP_STORE      = 0x05,
    OP_STOREI     = 0x06,
    OP_LOAD_IND   = 0x07,
    OP_STORE_IND  = 0x08,
    OP_PUSH       = 0x09,
    OP_POP        = 0x0A,
    OP_CALL       = 0x0B,
    OP_RET        = 0x0C,
    OP_ADD        = 0x0D,
    OP_SUB        = 0x0E,
    OP_DIV        = 0x0F,
    OP_MUL        = 0x10,
    OP_LSHIFT     = 0x11,
    OP_RSHIFT     = 0x12,
    OP_INC        = 0x13,
    OP_DEC        = 0x14,
    OP_JMP        = 0x15,
    OP_JZ         = 0x16,
    OP_JN         = 0x17,
    OP_JC         = 0x18,
    OP_JNZ        = 0x19,
    OP_JNN        = 0x1A,
    OP_JNC        = 0x1B,
    OP_AND        = 0x1C,
    OP_OR         = 0x1D,
    OP_XOR        = 0x1E,
    OP_NOT        = 0x1F,
    OP_SET_C2     = 0x20,
    OP_SET_C3     = 0x21,
    OP_SET_C4     = 0x22,
    OP_TOGGLE_C2  = 0x23,
    OP_TOGGLE_C3  = 0x24,
    OP_TOGGLE_C4  = 0x25,
    OP_RESET      = 0x26,
    OP_HALT       = 0x27
};

struct Flags {
    uint8_t zero : 1;
    uint8_t negative : 1;
    uint8_t carry : 1;
    uint8_t reserved : 5;
};

struct Core {
    uint16_t pc;
    std::array<uint8_t, NUM_REGS> regs;
    Flags flags;
    bool active;
    bool halted;
    CoreType type;
    uint8_t pipeline_stage;
    uint8_t pipe_opcode;
    uint8_t pipe_operand1;
    uint8_t pipe_operand2;
    uint16_t pipe_addr;
};

extern Core cores[NUM_CORES];
extern uint8_t current_core;

void cpu_init();
void cpu_reset();
void cpu_step();
void core_fetch(uint8_t core_id);
void core_decode(uint8_t core_id);
void core_execute(uint8_t core_id);
void core_pipeline_step(uint8_t core_id);
bool check_condition(uint8_t core_id, uint8_t opcode);
uint16_t read_word(uint16_t addr);
void write_word(uint16_t addr, uint16_t value);
uint8_t get_reg(uint8_t core_id, uint8_t reg_num);
void set_reg(uint8_t core_id, uint8_t reg_num, uint8_t value);
void push_stack(uint8_t core_id, uint8_t value);
uint8_t pop_stack(uint8_t core_id);

#endif