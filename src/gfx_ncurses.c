#include "gfx.h"
#include <string.h>
#include <ncurses.h>

#define LOGO_ROWS  3
#define LOGO_Y     34
#define FRAME_COLS 132

void gfx_draw_logo(){
	static const char *logo[LOGO_ROWS] = {
		" _         _      _     _          ",
		"/   |_| | |_) __ (_)   |_  |\\/| | |",
		"\\_  | | | |      (_)   |_  |  | |_|",
	};
	int x0 = (FRAME_COLS - (int)strlen(logo[0])) / 2;

	for(int y = 0; y < LOGO_ROWS; y++)
		mvaddstr(LOGO_Y + y, x0, logo[y]);
}

void gfx_draw_frame(){
	int i;
	chtype ch = ' ';
	ch |= A_REVERSE;

	//l-border and r-border
	for(i = 0; i < 32; i++){
		mvaddch(i+1, 0, ch);
		addch(ch);
		mvaddch(i+1, 65*2, ch);
		addch(ch);
	}

	//t-border and d-border
	for(i = 0; i < 64; i++){
		mvaddch(0, (i+1)*2, ch);
		addch(ch);
		mvaddch(33, (i+1)*2, ch);
		addch(ch);	
	}
}

void gfx_init(){
	initscr();
	cbreak();
	noecho();
	curs_set(0);
	nodelay(stdscr, TRUE);
	keypad(stdscr, TRUE);
	set_escdelay(25);
	gfx_draw_frame();
	gfx_draw_logo();
}


#define PERSIST_FRAMES 2
void gfx_render(const uint8_t fb[32][64]){
	static uint8_t glow[32][64];
	int x,y;
	for (y = 0; y < 32; y++) {
		for (x = 0; x < 64; x++) {
			if (fb[y][x])
				glow[y][x] = PERSIST_FRAMES + 1;
			else if (glow[y][x] > 0)
				glow[y][x]--;

			chtype ch = ' ';
			if (glow[y][x])
				ch |= A_REVERSE;

			mvaddch(y+1, (x+1) * 2, ch); //quirk for better graphic in ncurses
			addch(ch);
		}
	}
	refresh();
}

void gfx_sleep(const uint8_t ms){
	napms(ms);
}

/*
*	CHIP-8        Keyboar
*	1 2 3 C       1 2 3 4
*	4 5 6 D       Q W E R
*	7 8 9 E       A S D F
*	A 0 B F       Z X C V
*
*	Compact mapping: x123qweasdzc4rfv
*/

#define HOLD_FRAMES 7
#define KEY_ESC 	27
uint8_t gfx_keypress(uint8_t *keys){
	static const char keymap[] = "x123qweasdzc4rfv";
	static uint8_t hold[16];
	int ch, k;
	for(k = 0; k < 16; k++)
		if(hold[k] > 0) hold[k]--;

	while((ch = getch()) != ERR){
		if(ch == KEY_ESC) return 0;
		if(ch <= 0 || ch > 127) continue;
		const char *pos = strchr(keymap, ch);
		if(pos != NULL)
			hold[pos - keymap] = HOLD_FRAMES;
	}

	for(k = 0; k < 16; k++)
		keys[k] = hold[k] > 0;

	return 1;
}

void gfx_beep(uint8_t soundTimer){
	if(soundTimer > 0) beep();
}

void gfx_exit(){
	endwin();
}
