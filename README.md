# Gravy 8
A modern and fairly powerful 8-bit CPU emulator with quad-core support.

## Specs
* Based on Harvard Architecture
* Up to 64KB RAM
* Up to 64KB ROM
* Support for up to 64x64 displays
* Quad Core (2 efficiency + 2 performance cores)
* Pipelining on performance cores

## Building

### Quick Start (macOS/Linux)
```bash
./install.sh
```
This installs raylib and builds the emulator.

### Manual Build
```bash
make
```

### Run Demos
```bash
./bin/gravy8 demos/hello.rom
./bin/gravy8 demos/bouncing.rom
./bin/gravy8 demos/multicore.rom
./bin/gravy8 demos/counter.rom
```

Optional second argument sets FPS (default 60):
```bash
./bin/gravy8 demos/hello.rom 30
```

## Architecture

### Cores
- Core 1 & 2: Efficiency cores (simple FDE cycle, one instruction per cycle)
- Core 3 & 4: Performance cores (3-stage pipeline: fetch/decode/execute overlap)

### Memory Map
- **ROM**: 0x0000-0xFFFF (64KB)
  - 0x0000-0x0001: Reset vector (16-bit starting PC)
  - 0x0002+: Program code
- **RAM**: 0x0000-0xFFFF (64KB)
  - 0x0000-0x0FFF: Framebuffer (64x64 pixels, 1 byte per pixel)
  - 0x1000-0x10FF: Input buffer
  - 0x1100-0x11FF: Audio registers
  - 0x1200-0xFFFF: Free use (stack grows down from 0xFFFE)

### Registers (16 per core, 8-bit)
R0-R13: General purpose
R14: Stack pointer high byte
R15: Stack pointer low byte

### Instruction Set
Key instructions include:
- `MOV Rd, Rs` - Register to register move
- `MOVI Rd, imm` - Move immediate to register
- `LOAD Rd, addr` - Load from absolute address
- `STORE Rs, addr` - Store to absolute address
- `STORE_IND Rs, Rhigh, Rlow` - Store to address in register pair
- `ADD Rd, Ra, Rb` - Add with carry flag
- `SUB Rd, Ra, Rb` - Subtract with borrow flag
- `MUL Rd, Ra, Rb` - Multiply
- `JMP addr` - Unconditional jump
- `JZ addr` / `JNZ addr` - Jump if zero / not zero
- `JC addr` / `JNC addr` - Jump if carry / not carry
- `SET_C2 addr` / `SET_C3 addr` / `SET_C4 addr` - Set other core's PC
- `TOGGLE_C2` / `TOGGLE_C3` / `TOGGLE_C4` - Enable/disable cores
- `PUSH Rs` / `POP Rd` - Stack operations
- `CALL addr` / `RET` - Subroutine calls
- `HALT` - Stop core execution

### Assembly
Use the Python assembler to create ROMs:
```bash
python3 tools/assembler.py program.asm program.rom
```

Assembly syntax:
```
LABEL:
    MOVI R0, 0x42
    ADD R1, R0, R2
    JNZ LABEL
    HALT
```

Comments start with `;`. Labels end with `:`. Registers are R0-R15. Immediates can be hex (0xFF), decimal (255), or binary (0b1111).

## Project Structure
```
src/
  cpu.h/cpp       - CPU core implementation (4 cores, pipeline)
  memory.h/cpp    - RAM/ROM and ROM loading
  graphics.h/cpp  - Raylib-based 64x64 framebuffer display
  emulator.cpp    - Main entry point
tools/
  assembler.py    - Assembly to ROM compiler
demos/
  hello.asm       - Static pattern drawing
  bouncing.asm    - Animated bouncing ball
  multicore.asm   - All 4 cores drawing quadrants
  counter.asm     - Binary counter display
```