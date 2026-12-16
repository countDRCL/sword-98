#ifndef CPU_H
#define CPU_H


#include <stdint.h>
#include <stdbool.h>
#include "bus.h"



//16 Bit Register Representation
//allows access to full 16-bit word (ax.word) or individual bytes (low/high)
typedef union {

	uint16_t word;

	struct { 
	 uint8_t low;
	 uint8_t high;

	} byte;

} Reg16;


//X86 Flag Register Bitmasks
#define FLAG_CF (1 << 0) //carry flag (0x0001)
#define FLAG_ALWAYS1 (1 << 1) // Always 1 on x86 Hardware (0x0002)
#define FLAG_PF (1 << 2) // Parity Flag (0x0004)
#define FLAG_AF (1 << 4) //Auxiliary Carry Flag (0x0010)
#define FLAG_ZF (1 << 6) // Zero Flag (0x0040)
#define FLAG_SF (1 << 7) //Sign Flag (0x0080)
#define FLAG_TF (1 << 8) //Trap Flag (0x0100)
#define FLAG_IF (1 << 9) //Interrupt Enable Flag (0x0200)
#define FLAG_DF (1 << 10) //Direction Flag (0x0400)
#define FLAG_OF (1 << 11) //Overflow Flag (0x0800)





typedef struct CPU_x86 {


	//General Purpose Registers:
	
	Reg16 ax; // Accumulator
	Reg16 cx; // Counter
	Reg16 dx; // Data
	Reg16 bx; // Base


	//Pointer & Index Registers:
	Reg16 sp; //Stack Pointer
    Reg16 bp; //Base pointer;
	Reg16 si; //Source Index;
    Reg16 di; //Destination Index;
		  


	//Segments Register:
	    uint16_t cs; //Code Segment
        uint16_t ds; //Data Segment
        uint16_t ss; //Stack Segment
        uint16_t es; //Extra Segment



	//Instruction Pointer & Status
	uint16_t ip; //Instruction Pointer
    uint16_t flags; //Status Register


	//CPU Control State
	bool halted;

} CPU_x86;



void cpu_init(CPU_x86 *cpu);
void cpu_step(CPU_x86 *cpu, Bus *bus);



static inline void cpu_setFlag(CPU_x86 *cpu, uint16_t flagMask, bool condition)
{

	if(condition) {
	//use OR to set the bit to 1
	cpu->flags |= flagMask;
      }  else {
        //use AND-NOT to clear the bit to 0
        cpu->flags &= ~flagMask;

}


}


static inline bool cpu_getFlag(const CPU_x86 *cpu, uint16_t flagMask)
{
   return (cpu->flags & flagMask) != 0;
}


static inline uint8_t cpu_fetch8(CPU_x86 *cpu, Bus *bus)
{

uint32_t phy_addr = bus_translate_addr(cpu->cs,cpu->ip);
cpu->ip++;
return bus_read8(bus,phy_addr);

}


static inline uint16_t cpu_fetch16(CPU_x86 *cpu, Bus *bus)
{

uint8_t low = cpu_fetch8(cpu,bus);
uint8_t high = cpu_fetch8(cpu,bus);

return (uint16_t)((high << 8) | low);

}




#endif
