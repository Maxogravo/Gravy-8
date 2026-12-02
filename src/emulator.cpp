#include <iostream>
#include <cstdint>
#include "memory.h"
#include "cpu.h"
#include "graphics.h"

int main(int argc, char* argv[]) {
    std::string rom_path;
    uint8_t fps = 60;

    if (argc > 1) {
        rom_path = argv[1];
    } else {
        std::cout << "Gravy 8 Emulator" << std::endl;
        std::cout << "Enter path to ROM: ";
        std::cin >> rom_path;
    }

    if (argc > 2) {
        fps = static_cast<uint8_t>(std::stoi(argv[2]));
    } else if (argc == 1) {
        std::cout << "Enter FPS (default 60): ";
        std::cin >> fps;
        if (fps == 0) fps = 60;
    }

    if (!loadrom(rom_path.c_str())) {
        std::cerr << "Failed to load ROM: " << rom_path << std::endl;
        return 1;
    }

    cpu_init();

    for (int i = 0; i < 16; i++) {
        cores[0].regs[i] = 0;
    }
    cores[0].regs[14] = 0xFF;
    cores[0].regs[15] = 0xFE;

    init_graphics(fps);

    const int cycles_per_frame = 10000;

    while (!WindowShouldClose()) {
        for (int i = 0; i < cycles_per_frame; i++) {
            cpu_step();
            if (cores[0].halted && cores[1].halted && cores[2].halted && cores[3].halted) {
                break;
            }
        }
        render();
    }

    shutdown_graphics();
    return 0;
}