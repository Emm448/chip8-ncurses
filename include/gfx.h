#ifndef CHIP8_GFX_PLAT
#define CHIP8_GFX_PLAT

#include <stdint.h>

void gfx_init();
void gfx_render(const uint8_t fb[32][64]);
void gfx_sleep(const uint8_t ms);
uint8_t gfx_keypress(uint8_t *keys);
void gfx_beep(uint8_t soundTimer);
void gfx_exit();

#endif
