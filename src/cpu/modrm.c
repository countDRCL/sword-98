#include "modrm.h"
#include "bus.h"
#include "cpu.h"



uint16_t *get_reg16_ptr(CPU_x86 *cpu,uint8_t reg_indx) {


	switch(reg_indx & 0x07) {

		case 0: return &cpu->ax.word;
		case 1: return &cpu->cx.word;
		case 2: return &cpu->dx.word;
		case 3: return &cpu->bx.word;
		case 4: return &cpu->sp.word;
		case 5: return &cpu->bp.word;
		case 6: return &cpu->si.word;
		case 7: return &cpu->di.word;
		default: return 0;



	}


}


uint8_t *get_reg8_ptr(CPU_x86 *cpu,uint8_t  reg_indx) {



	switch(reg_indx & 0x07) {

		case 0: return &cpu->ax.byte.low;
		case 1: return &cpu->cx.byte.low;
		case 2: return &cpu->dx.byte.low;
		case 3: return &cpu->bx.byte.low;
		case 4: return &cpu->sp.byte.low;
		case 5: return &cpu->bp.byte.low;
		case 6: return &cpu->si.byte.low;
		case 7: return &cpu->di.byte.low;
		default: return 0;



	}



}


//Determine wheter to use Data segment (DS) or Stack Segment (SS)
static uint16_t get_default_segment(CPU_x86 *cpu, const ModRM *m) {


	if(m->mod == 0 && m->rm == 6)
		return cpu->ds;



	switch(m->rm) {

		case 2: // [bp + si]
	        case 3: // [bp + di]
		case 6: // [bp] or [bp + disp] 
		return cpu->ss;

		default:
		return cpu->ds;

	}

}



uint16_t get_modrm_ea(CPU_x86 *cpu, Bus *bus, const ModRM *m)
{

	if(m->mod == 3)
	 return 0;


	uint16_t offset = 0;

	switch(m->rm) {

		case 0: offset = cpu->bx.word + cpu->si.word; break;
		case 1: offset = cpu->bx.word + cpu->di.word; break;
		case 2: offset = cpu->bp.word + cpu->si.word; break;
		case 3: offset = cpu->bp.word + cpu->di.word; break;
		case 4: offset = cpu->si.word; break;
		case 5: offset = cpu->di.word ; break;

		case 6:
		if(m->mod == 0) {
		return cpu_fetch16(cpu,bus);
	        }
		break;

		case 7: offset = cpu->bx.word; break;

	}



	//add displacement based on modfield
	if(m->mod == 1) {

		int8_t disp8 = (int8_t)cpu_fetch8(cpu,bus);
		offset+= (int16_t)disp8;




	} else if(m->mod == 2) {

		uint16_t disp16 = cpu_fetch16(cpu,bus);
		offset+=disp16;


	}


	return offset;
	 



}

uint16_t modrm_read16(CPU_x86 *cpu, Bus *bus, const ModRM *m)
{


	if(m->mod == 3) {
	 return *get_reg16_ptr(cpu,m->rm);
	} else {


		uint16_t ea = get_modrm_ea(cpu,bus,m);
		uint16_t seg = get_default_segment(cpu,m);
		uint32_t phy_addr = ((uint32_t)seg >> 4) + ea;
		return bus_read16(bus,phy_addr);



	}




}




void modrm_write16(CPU_x86 *cpu, Bus *bus, const ModRM *m, uint16_t val) 
{


	if(m->mod == 3) {
	 *get_reg16_ptr(cpu, m->rm) = val;

	} else {

		uint16_t ea = get_modrm_ea(cpu,bus,m);
		uint16_t seg = get_default_segment(cpu,m);
		uint32_t phy_addr = ((uint32_t)seg >> 4) + ea;
		bus_write16(bus,phy_addr,val);

	}

}




uint8_t modrm_read8(CPU_x86 *cpu, Bus *bus, const ModRM *m)
{


	if(m->mod == 3) {
	 return *get_reg8_ptr(cpu,m->rm);
	} else {


		uint16_t ea = get_modrm_ea(cpu,bus,m);
		uint16_t seg = get_default_segment(cpu,m);
		uint32_t phy_addr = ((uint32_t)seg >> 4) + ea;
		return bus_read8(bus,phy_addr);



	}




}



void modrm_write8(CPU_x86 *cpu, Bus *bus, const ModRM *m, uint8_t val) 
{


	if(m->mod == 3) {
	 *get_reg8_ptr(cpu, m->rm) = val;

	} else {

		uint16_t ea = get_modrm_ea(cpu,bus,m);
		uint16_t seg = get_default_segment(cpu,m);
		uint32_t phy_addr = ((uint32_t)seg >> 4) + ea;
		bus_write8(bus,phy_addr,val);

	}

}



uint16_t get_cpu_sreg(const CPU_x86 *cpu, uint8_t indx) {

switch(indx & 0x03) {

case 0: return cpu->es; break;
case 1: return cpu->cs; break;
case 2: return cpu->ss; break;
case 3: return cpu->ds; break;
default: return 0;


}



}



void set_cpu_sreg(CPU_x86 *cpu, uint8_t indx, uint16_t val) {


switch(indx & 0x03) {

case 0: cpu->es = val; break;
case 1: cpu->cs = val; break;
case 2: cpu->ss = val; break;
case 3: cpu->ds = val; break;
default: return;


}


}










