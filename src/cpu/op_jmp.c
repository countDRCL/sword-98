#include "bus.h"
#include "cpu.h"
#include "opcodes.h"
#include "modrm.h"
#include <stdio.h>



//Short Conditional Jumps [0x70 ... 0x7F]
void op_jmp_0x7X(CPU_x86 *cpu, Bus *bus)
{

uint8_t opcode = bus_read8(bus,bus_translate_addr(cpu->cs,cpu->ip-1));
int8_t offset = (int8_t)cpu_fetch8(cpu,bus);
bool take_jump = false;

switch(opcode) {

case 0x70: take_jump = cpu_getFlag(cpu,FLAG_OF); break;
case 0x71: take_jump = !cpu_getFlag(cpu,FLAG_OF); break;
case 0x72: take_jump = cpu_getFlag(cpu,FLAG_CF); break;
case 0x73: take_jump = !cpu_getFlag(cpu,FLAG_CF); break;
case 0x74: take_jump = cpu_getFlag(cpu,FLAG_ZF); break;
case 0x75: take_jump = !cpu_getFlag(cpu,FLAG_ZF); break;
case 0x76: take_jump = (cpu_getFlag(cpu,FLAG_CF) || cpu_getFlag(cpu,FLAG_ZF)); break;
case 0x77: take_jump = (!cpu_getFlag(cpu,FLAG_CF) && !cpu_getFlag(cpu,FLAG_ZF)); break;
case 0x78: take_jump = cpu_getFlag(cpu,FLAG_SF); break;
case 0x79: take_jump = !cpu_getFlag(cpu,FLAG_SF); break;
case 0x7A: take_jump = cpu_getFlag(cpu,FLAG_PF); break;
case 0x7B: take_jump = !cpu_getFlag(cpu,FLAG_PF); break;
case 0x7C: take_jump = (cpu_getFlag(cpu,FLAG_SF) != cpu_getFlag(cpu,FLAG_OF)); break;
case 0x7D: take_jump = (cpu_getFlag(cpu,FLAG_SF) == cpu_getFlag(cpu,FLAG_OF)); break;
case 0x7E: take_jump = (cpu_getFlag(cpu,FLAG_ZF) || (cpu_getFlag(cpu,FLAG_SF) != cpu_getFlag(cpu,FLAG_OF))); break;
case 0x7F: take_jump = (!cpu_getFlag(cpu,FLAG_ZF) && (cpu_getFlag(cpu,FLAG_SF) == cpu_getFlag(cpu,FLAG_OF))); break;

}


if(take_jump)
cpu->ip += offset;




}

//JCXZ rel8 [0xE3]
void op_jcxz(CPU_x86 *cpu, Bus *bus)
{
 
	int8_t offset = (int8_t)cpu_fetch8(cpu,bus);
	if(cpu->cx.word == 0)
	 cpu->ip+=offset;


}


// JMP rel8 [0xEB]
void op_jmp_ebbie(CPU_x86 *cpu, Bus *bus)
{

    int8_t offset = (int8_t)cpu_fetch8(cpu, bus);
    cpu->ip += offset;
}

//JMP rel16 [0xE9]
void op_jmp_rel16(CPU_x86 *cpu, Bus *bus) {

int16_t offset = (int16_t)cpu_fetch16(cpu,bus);
cpu->ip+=offset;

}


//JMP ptr16:16 [0xEA] (Far Direct)
void op_jmp_ptr_ea(CPU_x86 *cpu, Bus *bus) {

uint16_t new_ip = cpu_fetch16(cpu,bus);
uint16_t new_cs = cpu_fetch16(cpu,bus);


cpu->ip = new_ip;
cpu->cs = new_cs;

}



// ===============================
// ( Subroutines Calls & Returns )
// ===============================




//CALL rel16 [0xE8]
void call_rel16_e8(CPU_x86 *cpu, Bus *bus)
{

	int16_t offset = (int16_t)cpu_fetch16(cpu,bus);
	cpu->sp.word-=2;
	uint32_t phyAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
	bus_write16(bus,phyAddr,cpu->ip);
	cpu->ip+=offset;


}



//RET (Near Return) [0xC3]
void op_ret_c3(CPU_x86 *cpu, Bus *bus)
{

        uint32_t phyAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
	cpu->ip = bus_read16(bus,phyAddr);
	cpu->sp.word +=2;


}


//RETF (Far Return) [0xCB]
void op_retf_cb(CPU_x86 *cpu, Bus *bus)
{
        uint32_t phyAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;

	cpu->ip = bus_read16(bus,phyAddr);
	cpu->sp.word +=2;
	cpu->cs = bus_read16(bus,phyAddr);
	cpu->sp.word +=2;

}
