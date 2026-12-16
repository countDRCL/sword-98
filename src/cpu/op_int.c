#include "system_bus.h"
#include "opcodes.h"
#include "cpu.h"
#include <stdint.h>


void cpu_push16(CPU_x86 *cpu, SystemBus *bus, uint16_t val) 
{

   cpu->sp.word -= 2;

   uint32_t phyaddr = (((uint32_t)cpu->ss * 16) + cpu->sp.word);

   pc98_write16(bus,phyaddr,val);


}


uint16_t cpu_pop16(CPU_x86 *cpu, SystemBus *bus)
{

	uint32_t phyaddr = (((uint32_t)cpu->ss * 16) * cpu->sp.word);

	uint16_t val = pc98_read16(bus, phyaddr);

	cpu->sp.word += 2;

	return val;


}



uint16_t construct_flags_word(CPU_x86 *cpu)
{

	//Bits 1,3,5 are 
	uint16_t flag_word = 0x0002;


	//Pack Carry Flag (Bit 0)
	if(cpu_getFlag(cpu,FLAG_CF))
	  flag_word = flag_word | FLAG_CF;


        //Pack Parity Flag (Bit 2)
	if(cpu_getFlag(cpu,FLAG_PF))
	  flag_word = flag_word | FLAG_PF;

	//Pack Auxiliary Carry Flag (Bit 4)
	if(cpu_getFlag(cpu,FLAG_AF))
	  flag_word = flag_word | FLAG_AF;

	//Pack Zero Flag (Bit 6)
	if(cpu_getFlag(cpu,FLAG_ZF))
	   flag_word = flag_word | FLAG_ZF;

	//Pack Sign Flag (Bit 6)
	if(cpu_getFlag(cpu,FLAG_SF))
	   flag_word = flag_word | FLAG_SF;

        //Pack Trap Flag (Bit 8)
	if(cpu_getFlag(cpu,FLAG_TF))
	   flag_word = flag_word | FLAG_TF;


	//Pack Interrupt Enable Flag (Bit 9)
	if(cpu_getFlag(cpu,FLAG_IF))
	   flag_word = flag_word | FLAG_IF;

	//Pack Direction Flag (Bit 10)
	if(cpu_getFlag(cpu,FLAG_DF))
	  flag_word = flag_word | FLAG_DF;


	//Pack Overflow Flag
	if(cpu_getFlag(cpu,FLAG_OF))
	  flag_word = flag_word | FLAG_OF;


	return flag_word;




}


//Generate a software interrupt indexed by a 8-bit vector (0-255)
// INT imm8 [0xCD]
void op_INT_imm8(CPU_x86 *cpu, SystemBus *bus, uint8_t vector_num) 
{

	uint16_t flag_word = construct_flags_word(cpu);

	cpu_push16(cpu,bus,flag_word);
	cpu_push16(cpu,bus,cpu->cs);


	cpu->ip +=2;
	cpu_push16(cpu,bus,cpu->ip);


	//Clear Trap and Interrupt Flags
	cpu_setFlag(cpu,FLAG_IF,false);
	cpu_setFlag(cpu,FLAG_TF,false);

	uint32_t ivt_base_address = vector_num * 4;

	cpu->ip = pc98_read16(bus,ivt_base_address);
	cpu->cs = pc98_read16(bus, ivt_base_address + 2);

}
