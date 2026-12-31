#ifndef CHIP8_H
#define CHIP8_H
#define MEM_SIZE	4096
#define SCREEN_ROW	32
#define SCREEN_COL	64
#define STACK_SIZE	16
#define REG_NUMBER	16
#define FONT_ADDR 	0x0
#define ROM_ADDR	0x200
#define KEYS_NUM    16

#include <stdint.h>

struct chip8_t{
	uint8_t mem[MEM_SIZE];				//Memory
	uint8_t fb[SCREEN_ROW][SCREEN_COL];	//Screen framebuffer 34x62
	uint8_t v[REG_NUMBER];				//8 bit general purpose registers V0 to VF, VF is used as flag register
	uint8_t soundTimer;					//8 bit
	uint8_t delayTimer;					//8 bit
	uint8_t sp;							//8 bit stack pointer
	uint16_t stack[STACK_SIZE];			//Stack's entries are 16 bit
	uint16_t pc;						//Program counter -> points to current instruction in memory
	uint16_t i;							//16 bit Index register -> points location in memory
    uint8_t key[KEYS_NUM];              //boolean values to track keypress 0 - F
};

typedef struct chip8_t chip8_t;

void chip8_init(chip8_t *chip8);
void chip8_step(chip8_t *chip8);
void chip8_decrement_timers(chip8_t *chip8);
uint8_t chip8_load(chip8_t *chip8, const char* path);

//font is 5x4 pixel
static const uint8_t chip8_font[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0,  /* 0 */
    0x20, 0x60, 0x20, 0x20, 0x70,  /* 1 */
    0xF0, 0x10, 0xF0, 0x80, 0xF0,  /* 2 */
    0xF0, 0x10, 0xF0, 0x10, 0xF0,  /* 3 */
    0x90, 0x90, 0xF0, 0x10, 0x10,  /* 4 */
    0xF0, 0x80, 0xF0, 0x10, 0xF0,  /* 5 */
    0xF0, 0x80, 0xF0, 0x90, 0xF0,  /* 6 */
    0xF0, 0x10, 0x20, 0x40, 0x40,  /* 7 */
    0xF0, 0x90, 0xF0, 0x90, 0xF0,  /* 8 */
    0xF0, 0x90, 0xF0, 0x10, 0xF0,  /* 9 */
    0xF0, 0x90, 0xF0, 0x90, 0x90,  /* A */
    0xE0, 0x90, 0xE0, 0x90, 0xE0,  /* B */
    0xF0, 0x80, 0x80, 0x80, 0xF0,  /* C */
    0xE0, 0x90, 0x90, 0x90, 0xE0,  /* D */
    0xF0, 0x80, 0xF0, 0x80, 0xF0,  /* E */
    0xF0, 0x80, 0xF0, 0x80, 0x80   /* F */
};
#endif
