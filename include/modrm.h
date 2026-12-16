#ifndef MOD_H
#define MOD_H


#include <stdint.h>
#include <stdbool.h>
#include "cpu.h"
#include "bus.h"



typedef struct {

	uint8_t raw; //Raw ModR/M byte 
	uint8_t mod; // Top 2 bits Address Mode (00,01,10=memory,11=memory)
    uint8_t reg; //Middle 3 bits
	uint8_t rm;  //Bottom 3 bits

} ModRM;




static inline ModRM decode_modrm_byte(uint8_t byte)
{

	ModRM m;

	m.raw = byte;
	m.mod = (byte >> 6) & 0x03;
	m.reg = (byte >> 3) & 0x07;
	m.rm = byte & 0x07;

	return m;


}

//maps 0-7 to ax,cx,dx,bx,sp,bp,si
uint16_t *get_reg16_ptr(CPU_x86 *cpu,uint8_t  reg_indx);
//maps 0-7 to al,cl,dl,bl,ah,ch,dh,bh
uint8_t *get_reg8_ptr(CPU_x86 *cpu,uint8_t  reg_indx);


// Effective address calculation:
// Computes 16-bit offset memory address when mod != 3
uint16_t get_modrm_ea(CPU_x86 *cpu, Bus *bus, const ModRM *m);




// Read / Write Abstractions


//16-bit Operands
uint16_t modrm_read16(CPU_x86 *cpu, Bus *bus, const ModRM *m);
void modrm_write16(CPU_x86 *cpu, Bus *bus, const ModRM *m, uint16_t val);




//8-bit operands
uint8_t modrm_read8(CPU_x86 *cpu, Bus *bus, const ModRM *m);
void modrm_write8(CPU_x86 *cpu, Bus *bus, const ModRM *m, uint8_t val);


uint16_t get_cpu_sreg(const CPU_x86 *cpu, uint8_t indx);
void set_cpu_sreg(CPU_x86 *cpu, uint8_t indx, uint16_t val);


#endif
