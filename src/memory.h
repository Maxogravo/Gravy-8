#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <fstream>
#include <string>

extern uint8_t RAM[65536];
extern uint8_t ROM[65536];

bool loadrom(const char* filename);

inline uint16_t read_word(uint16_t addr) {
    return (ROM[addr] << 8) | ROM[addr + 1];
}

inline void write_word(uint16_t addr, uint16_t value) {
    RAM[addr] = (value >> 8) & 0xFF;
    RAM[addr + 1] = value & 0xFF;
}

#endif