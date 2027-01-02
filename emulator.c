#include "chip8.h"
#include "gfx.h"

#define CPU_SPEED	600
#define RENDER_HZ	60

#include <stdio.h>
int main(int argc, char *argv[]){
	chip8_t chip8;
	chip8_init(&chip8);
	chip8_load(&chip8, argv[1]);  
	
	gfx_init();

	while(1){
		//Keypad
		gfx_keypress(chip8.key);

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
	
	return 0;
}
