#include "chip8.h"
#include "gfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CPU_SPEED	600
#define RENDER_HZ	60

int main(int argc, char *argv[]){
	if(argc < 2){
		fprintf(stderr, "Usage: %s <rom>\n", argv[0]);
		return 1;
	}

	srand(time(NULL));

	chip8_t chip8;
	chip8_init(&chip8);

	uint8_t err = chip8_load(&chip8, argv[1]);
	if(err != 0){
		const char *msg[] = {"", "can't open file", "empty or unreadable file", "ROM is too big"};
		fprintf(stderr, "%s: %s\n", argv[1], msg[err]);
		return 1;
	}

	chip8_load(&chip8, argv[1]);  
	
	gfx_init();

	uint8_t run = 1;
	while(run){
		//Keypad
		run = gfx_keypress(chip8.key);

		//CPU ~10 instruction per second
		int i;
		for(i = 0; i < CPU_SPEED / RENDER_HZ; i++)
			chip8_step(&chip8);

		//Rendering (60 Hz)
		gfx_render(chip8.fb);

		//Sound
		gfx_beep(chip8.soundTimer);

		//Timers (60 Hz)
		chip8_decrement_timers(&chip8);
				
		//We need 60 frame per second 1/60 ~17ms
		gfx_sleep(17);
	}

	gfx_exit();

	return 0;
}
