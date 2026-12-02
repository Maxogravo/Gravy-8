#include "memory.h"

uint8_t RAM[65536];
uint8_t ROM[65536];

bool loadrom(const char* filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return false;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    if (size > 65536) size = 65536;

    file.read(reinterpret_cast<char*>(ROM), size);
    file.close();

    return true;
}