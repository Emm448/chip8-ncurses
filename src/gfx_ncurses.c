#include "gfx.h"
#include <ncurses.h>

void gfx_init(){
	initscr();
}

void gfx_render(const uint8_t fb[32][64]){
	for (int y = 0; y < 32; y++) {
		for (int x = 0; x < 64; x++) {
			chtype ch = ' ';
			if (fb[y][x])
				ch |= A_REVERSE;

			mvaddch(y, x * 2, ch); //quirk for better graphic in ncurses
			addch(ch);
		}
	}
	refresh();
}

void gfx_sleep(uint8_t ms){
    napms(ms);
}

void gfx_exit(){
	endwin();
}
