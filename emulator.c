#include "chip8.h"
#include "gfx.h"

int main(int argc, char *argv[]){
	chip8_t chip8;
	chip8_init(&chip8);
	chip8_load(&chip8, argv[1]);  
	
	gfx_init();
	while(1){
		chip8_step(&chip8);
		gfx_render(chip8.fb);
	}
	gfx_exit();
	return 0;
}