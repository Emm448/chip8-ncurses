#include "chip8.h"

#include <stdio.h>
#include <string.h>

uint8_t chip8_stack_push(chip8_t *chip8, uint16_t addr){
	if(chip8->sp >= STACK_SIZE) return 0;
	chip8->stack[chip8->sp++] = addr;
	return 1;
}

uint16_t chip8_stack_pop(chip8_t *chip8){
	if(chip8->sp == 0) return 0x0;
	return chip8->stack[--chip8->sp];
}

void chip8_load_font(chip8_t *chip8){
	memcpy(&chip8->mem[FONT_ADDR], chip8_font, sizeof chip8_font);
}

uint8_t chip8_any_key_pressed(chip8_t *chip8){
    int i;
    for(i = 0; i < KEYS_NUM; i++){
        if(chip8->key[i]) return i;
    }
    return 17;
}

void chip8_init(chip8_t *chip8){
	memset(chip8, 0, sizeof *chip8);
	chip8_load_font(chip8);
	chip8->pc = ROM_ADDR;
}

/*
*	0 = OK
*	1 = Can't open file
*	2 = Empty file
*	3 = ROM is too big 
*/
uint8_t chip8_load(chip8_t *chip8, const char *path)
{
    const size_t max = sizeof chip8->mem - ROM_ADDR;	// 3584 byte

    FILE *f = fopen(path, "rb");
    if (!f)
        return 1;

    size_t n = fread(&chip8->mem[ROM_ADDR], 1, max, f);

    uint8_t err = 0;
    if (ferror(f) || n == 0)
        err = 2;
    else if (n == max && fgetc(f) != EOF)
        err = 3;

    fclose(f);
    return err;
}

/*
* Every instruction is 16bit (2byte)
*/
void chip8_step(chip8_t *chip8){
	//0xFFF is used to prevent reading memory beyond the limit
	uint16_t opcode = chip8->mem[chip8->pc & 0xFFF] << 8 | chip8->mem[(chip8->pc + 1) & 0xFFF];
	chip8->pc += 2;
	
	uint8_t x =		(opcode & 0x0F00) >> 8;
	uint8_t y =		(opcode & 0x00F0) >> 4;
	uint8_t n = 	 opcode & 0x000F;
	uint8_t nn = 	 opcode & 0x00FF;
	uint16_t nnn = 	 opcode & 0x0FFF;
	uint8_t flag; 
	
	switch(opcode & 0xF000){
	case 0x0000:
		switch(opcode){
		//Clear screen
		case 0x00E0:
			memset(chip8->fb, 0, sizeof chip8->fb);
		break;
		//Return from subroutine
		case 0x00EE:
			chip8->pc = chip8_stack_pop(chip8);
		break;
		}
	break;
	//1NNN JMP
	case 0x1000:
		chip8->pc = nnn;
	break;
	//2NNN JMP to subroutine 
	case 0x2000:
		chip8_stack_push(chip8, chip8->pc);
		chip8->pc = nnn;
	break;
	// 3XNN will skip one instruction if the value in VX is equal to NN, .
	case 0x3000:
		if (chip8->v[x] == nn) chip8->pc += 2;
	break;
	//4XNN will skip if they are not equal
	case 0x4000:
		if (chip8->v[x] != nn) chip8->pc += 2;
	break;
	//5XY0 skips if the values in VX and VY are equal
	case 0x5000:
		if (chip8->v[x] == chip8->v[y]) chip8->pc += 2;
	break;
	//6XNN sets the register VX to the value NN
	case 0x6000:
		chip8->v[x] = nn;
	break;
	//7XNN Add the value NN to VX
	case 0x7000:
		chip8->v[x] = chip8->v[x] + nn;
	break;
	case 0x8000:
		switch(n){
		//8XY0: Set VX is set to the value of VY.
		case 0x00:
			chip8->v[x] = chip8->v[y];
		break;
		//8XY1: Binary OR VX is set to the logical or of VX and VY, VY is not affected
		case 0x01:
			chip8->v[x] |= chip8->v[y];
		break;
		//8XY2: Binary AND VX is set to the logical AND of VX and VY, VY is not affected
		case 0x02:
			chip8->v[x] &= chip8->v[y];
		break;
		//8XY3: Binary XOR VX is set to the logical xor of VX and VY, VY is not affected
		case 0x03:
			chip8->v[x] ^= chip8->v[y];
		break;
		//8XY4: SUM, VX is set to the sum of VX and VY, VY is not affected
		case 0x04:{
			uint16_t sum = chip8->v[x] + chip8->v[y];
			chip8->v[x] = sum & 0xFF;
			chip8->v[0xF] = sum > 0xFF;
		break;
		}
		//8XY5: SUB, VX is set to the value of VX - VY, VY is not affected
		case 0x05:
			flag = chip8->v[x] >= chip8->v[y];
			chip8->v[x] -= chip8->v[y];
			chip8->v[0xF] =  flag ;
		break;
		//8XY6: 1bit R-SHIFT, VX is set to the value of VY and shifted to 1 bit to the right, the exiting bit is saved in VF
		case 0x06:
			flag = chip8->v[y] & 0x01;
			chip8->v[x] = chip8->v[y] >> 1;
			chip8->v[0xF] = flag;
		break;
		//8XY7: SUB, VX is set to the value of VY - VX, VY is not affected
		case 0x07:
			flag = chip8->v[y] >= chip8->v[x];
			chip8->v[x] = chip8->v[y] - chip8->v[x];
			chip8->v[0xF] = flag;
		break;
		//8XYE: 1bit L-SHIFT, VX is set to the value of VY and shifted to 1 bit to the left, the exiting bit is saved in VF
		case 0x0E:
			flag = (chip8->v[y] & 0x80) >> 7;
			chip8->v[x] = chip8->v[y] << 1;
			chip8->v[0xF] = flag ;
		break;
		}
	break;
	//9XY0 skips if the values in VX and VY are not equal
	case 0x9000:
		if (chip8->v[x] != chip8->v[y]) chip8->pc += 2;
	break;
	//ANNN: set index This sets the index register I to the value NNN
	case 0xA000:
		chip8->i = nnn;
	break;
	//BNNN: BNNN Jump with offset
	case 0xB000:
		chip8->pc = nnn + chip8->v[0];
	break;
	//CXNN: Random This instruction generates a random number, binary ANDs it with the value NN, and puts the result in VX.
	case 0xC000:
		chip8->v[x] = 0xABCD & nn;
	break;
	//DXYN: draw a sprite pointed by I of 8xN-rows at coords (VX, VY)
	case 0xD000: {
		uint8_t px = chip8->v[x] & (SCREEN_COL - 1);
		uint8_t py = chip8->v[y] & (SCREEN_ROW - 1);
		chip8->v[0xF] = 0;

		for (int row = 0; row < n && py + row < SCREEN_ROW; row++) {
			uint8_t line = chip8->mem[(chip8->i + row) & 0xFFF];

			for (int col = 0; col < 8 && px + col < SCREEN_COL; col++) {
				if (line & (0x80 >> col)) {
					uint8_t *pixel = &chip8->fb[py + row][px + col];
					if (*pixel) chip8->v[0xF] = 1;	//collision flag
					*pixel ^= 1;
				}
			}
		}
	break;
	}
    case 0xE000:
        switch(nn){
            //EX9E skips if the key corresponding to the value in VX is pressed 
            case 0x9E:
                if(chip8->key[chip8->v[x]]) chip8->pc += 2; 
            break;
            //EXA1 skips if the key corresponding to the value in VX is not pressed
            case 0xA1:
                if(!chip8->key[chip8->v[x]]) chip8->pc += 2;
            break;
        }
    break;
    case 0xF000:
        switch(nn){
            //FX07 sets VX to the current value of delay timer
            case 0x07:
                chip8->v[x] = chip8->delayTimer;
            break;
            //FX15 sets the delay timer to the value in VX
            case 0x15:
                chip8->delayTimer = chip8->v[x];
            break;
            //FX18 sets the sound timer to the value in VX
            case 0x18:
                chip8->soundTimer = chip8->v[x];
            break;
            //FX1E add the value in VX to I
            case 0x1E:
                chip8->i += chip8->v[x];
            break;
            //FX0A the instruction loops if no key is pressed, if any is pressed thehex valute of the key goes into VX
            case 0x0A:
                flag = chip8_any_key_pressed(chip8);     
                if(flag == 0x11)
                    chip8->pc -= 2;
                else
                    chip8->v[x] = flag; 
                
            break;
            //FX29 the index I is set to the address of the hexadeciaml character in VX (we use the last nible 0x0F)
            case 0x29:
                chip8->i = FONT_ADDR + (chip8->v[x] & 0x0F) * 5; //rows are large 5byte 
            break;
            //FX33 takes the number in VX and converts it to decimal digits, storing them in memory at address I
            //e.g. VX=156 then I[0] = 1 ; I[1] = 5 ; I[2] = 6
            case 0x33:
				chip8->mem[chip8->i] = chip8->v[x] / 100;
				chip8->mem[chip8->i + 1] = (chip8->v[x] / 10) % 10;
				chip8->mem[chip8->i + 2] = chip8->v[x] % 10;
            break;
			//FX55 stores V0..VX (VX included) in memory, starting at address I
			case 0x55:
				for (int r = 0; r <= x; r++)
					chip8->mem[(chip8->i + r) & 0xFFF] = chip8->v[r];
				chip8->i += x + 1;	//CHIP8 classic behavior
			break;
			//FX65 loads V0..VX (VX included) from memory, starting at address I
			case 0x65:
				for (int r = 0; r <= x; r++)
					chip8->v[r] = chip8->mem[(chip8->i + r) & 0xFFF];
				chip8->i += x + 1;	//CHIP8 classic behavior
			break;
        }
	}
}

void chip8_decrement_timers(chip8_t *chip8){
    if(chip8->delayTimer > 0) chip8->delayTimer--;
    if(chip8->soundTimer > 0) chip8->soundTimer--;
}

