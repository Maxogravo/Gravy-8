#!/usr/bin/env python3

import sys

OPCODES = {
    'NOP': 0x00,
    'MOV': 0x01,
    'MOVI': 0x02,
    'SWAP': 0x03,
    'LOAD': 0x04,
    'STORE': 0x05,
    'STOREI': 0x06,
    'LOAD_IND': 0x07,
    'STORE_IND': 0x08,
    'PUSH': 0x09,
    'POP': 0x0A,
    'CALL': 0x0B,
    'RET': 0x0C,
    'ADD': 0x0D,
    'SUB': 0x0E,
    'DIV': 0x0F,
    'MUL': 0x10,
    'LSHIFT': 0x11,
    'RSHIFT': 0x12,
    'INC': 0x13,
    'DEC': 0x14,
    'JMP': 0x15,
    'JZ': 0x16,
    'JN': 0x17,
    'JC': 0x18,
    'JNZ': 0x19,
    'JNN': 0x1A,
    'JNC': 0x1B,
    'AND': 0x1C,
    'OR': 0x1D,
    'XOR': 0x1E,
    'NOT': 0x1F,
    'SET_C2': 0x20,
    'SET_C3': 0x21,
    'SET_C4': 0x22,
    'TOGGLE_C2': 0x23,
    'TOGGLE_C3': 0x24,
    'TOGGLE_C4': 0x25,
    'RESET': 0x26,
    'HALT': 0x27,
}

WORD_COUNTS = {
    'NOP': 1, 'MOV': 2, 'MOVI': 3, 'SWAP': 2,
    'LOAD': 4, 'STORE': 4, 'STOREI': 4, 'LOAD_IND': 2, 'STORE_IND': 2,
    'PUSH': 2, 'POP': 2, 'CALL': 3, 'RET': 1,
    'ADD': 2, 'SUB': 2, 'DIV': 2, 'MUL': 2,
    'LSHIFT': 2, 'RSHIFT': 2, 'INC': 2, 'DEC': 2,
    'JMP': 3, 'JZ': 3, 'JN': 3, 'JC': 3, 'JNZ': 3, 'JNN': 3, 'JNC': 3,
    'AND': 2, 'OR': 2, 'XOR': 2, 'NOT': 2,
    'SET_C2': 3, 'SET_C3': 3, 'SET_C4': 3,
    'TOGGLE_C2': 1, 'TOGGLE_C3': 1, 'TOGGLE_C4': 1,
    'RESET': 1, 'HALT': 1,
}

def parse_reg(reg_str):
    reg_str = reg_str.upper().strip()
    if reg_str.startswith('R'):
        return int(reg_str[1:]) & 0xF
    return int(reg_str) & 0xF

def parse_addr(addr_str):
    addr_str = addr_str.strip()
    if addr_str.startswith('0x') or addr_str.startswith('0X'):
        return int(addr_str, 16)
    return int(addr_str)

def assemble_line(line, labels, pc):
    line = line.split(';')[0].strip()
    if not line or line.endswith(':'):
        return None, 0

    parts = line.replace(',', ' ').split()
    mnemonic = parts[0].upper()

    if mnemonic not in OPCODES:
        raise ValueError(f"Unknown instruction: {mnemonic}")

    opcode = OPCODES[mnemonic]
    words = WORD_COUNTS[mnemonic]
    result = bytearray()
    result.append((opcode << 2) | (words - 1))

    if mnemonic in ['MOV', 'SWAP', 'ADD', 'SUB', 'MUL', 'DIV', 'LSHIFT', 'RSHIFT', 'AND', 'OR', 'XOR']:
        reg_a = parse_reg(parts[1])
        reg_b = parse_reg(parts[2])
        reg_c = parse_reg(parts[3]) if len(parts) > 3 else 0
        result.append((reg_a << 4) | reg_b)
        result.append((reg_c << 4) | 0x0)

    elif mnemonic in ['MOVI', 'PUSH', 'POP', 'INC', 'DEC', 'NOT']:
        reg_a = parse_reg(parts[1])
        if mnemonic == 'MOVI':
            imm = int(parts[2], 0) & 0xFF
            result.append((reg_a << 4) | 0x0)
            result.append(imm)
        elif mnemonic == 'NOT':
            reg_b = parse_reg(parts[2])
            result.append((reg_a << 4) | reg_b)
            result.append(0x00)
        else:
            result.append((reg_a << 4) | 0x0)
            result.append(0x00)

    elif mnemonic in ['LOAD_IND', 'STORE_IND']:
        reg_a = parse_reg(parts[1])
        reg_b = parse_reg(parts[2])
        reg_c = parse_reg(parts[3])
        result.append((reg_a << 4) | reg_b)
        result.append((reg_c << 4) | 0x0)

    elif mnemonic in ['LOAD', 'STORE', 'STOREI', 'CALL', 'JMP', 'JZ', 'JN', 'JC', 'JNZ', 'JNN', 'JNC', 'SET_C2', 'SET_C3', 'SET_C4']:
        if mnemonic in ['LOAD', 'STORE']:
            reg_a = parse_reg(parts[1])
            addr = parse_addr(parts[2])
            result.append((reg_a << 4) | 0x0)
        elif mnemonic == 'STOREI':
            addr = parse_addr(parts[1])
            imm = int(parts[2], 0) & 0xFF
            result.append(0x00)
            result.append(imm)
        elif mnemonic in ['CALL', 'JMP', 'JZ', 'JN', 'JC', 'JNZ', 'JNN', 'JNC', 'SET_C2', 'SET_C3', 'SET_C4']:
            addr_str = parts[1]
            if addr_str in labels:
                addr = labels[addr_str]
            else:
                addr = parse_addr(addr_str)
            result.append(0x00)

        result.append((addr >> 8) & 0xFF)
        result.append(addr & 0xFF)

    elif mnemonic in ['NOP', 'RET', 'TOGGLE_C2', 'TOGGLE_C3', 'TOGGLE_C4', 'RESET', 'HALT']:
        pass

    return result, len(result)

def get_instruction_size(mnemonic):
    return WORD_COUNTS.get(mnemonic.upper(), 1)

def assemble(source_file, output_file):
    with open(source_file, 'r') as f:
        lines = f.readlines()

    labels = {}
    pc = 0

    # First pass: collect labels and calculate sizes
    for line in lines:
        line = line.split(';')[0].strip()
        if line.endswith(':'):
            label = line[:-1].strip()
            labels[label] = pc
        elif line:
            parts = line.replace(',', ' ').split()
            mnemonic = parts[0].upper()
            pc += get_instruction_size(mnemonic)

    rom = bytearray(65536)
    rom[0] = 0x00
    rom[1] = 0x02

    pc = 2
    for line in lines:
        line = line.split(';')[0].strip()
        if not line or line.endswith(':'):
            continue

        result, size = assemble_line(line, labels, pc)
        if result:
            for i, byte in enumerate(result):
                if pc + i < 65536:
                    rom[pc + i] = byte
            pc += size

    with open(output_file, 'wb') as f:
        f.write(rom)

    print(f"Assembled {source_file} -> {output_file} ({pc} bytes)")

if __name__ == '__main__':
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} <source.asm> <output.rom>")
        sys.exit(1)
    assemble(sys.argv[1], sys.argv[2])