#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <cstdint>
#include "raylib.h"
#include "memory.h"

void init_graphics(int framerate);
void render();
void shutdown_graphics();

#endif