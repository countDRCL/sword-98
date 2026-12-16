#include "bus.h"
#include "cpu.h"
#include "modrm.h"
#include "opcodes.h"



//PUSH reg16 [0x51,0x52,0x53,.... ,0x57]
void op_pushReg16(CPU_x86 *cpu, Bus *bus)
{

	uint32_t phyAddr = bus_translate_addr(cpu->cs,cpu->ip-1);
        uint8_t opcode = bus_read8(bus,phyAddr);


        uint8_t reg_indx = opcode & 0x07;
		uint32_t Addr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
		uint16_t val =  *get_reg16_ptr(cpu,reg_indx);

        cpu->sp.word-=2;
 
        uint32_t stackAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
        bus_write16(bus,stackAddr,val);
 


}

//POP reg16 [0x58,0x59,0x5A.... ,0x5F]
void op_popReg16(CPU_x86 *cpu, Bus *bus)
{

   	uint32_t phyAddr = bus_translate_addr(cpu->cs,cpu->ip-1);
        uint8_t opcode = bus_read8(bus,phyAddr);


        uint8_t reg_indx = opcode & 0x07;
		uint32_t Addr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
		uint16_t val = bus_read16(bus,Addr);
		cpu->sp.word+=2;
		*get_reg16_ptr(cpu,reg_indx) = val;


}



//PUSHF [0x9C]
void op_pushf(CPU_x86 *cpu, Bus *bus)
{
    cpu->sp.word-=2;
	uint32_t phyAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
	bus_write16(bus,phyAddr,cpu->flags);

}



//POPF [0x9D]
void op_popf(CPU_x86 *cpu, Bus *bus)
{

	uint32_t phyAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
	cpu->flags = bus_read16(bus,phyAddr);
	cpu->sp.word+=2;


}



//PUSH r/m16 [0xFF]
void op_pushRM16(CPU_x86 *cpu, Bus *bus)
{

        uint8_t modrm_byte = cpu_fetch8(cpu,bus);
		ModRM m = decode_modrm_byte(modrm_byte);
		if(m.reg == 6) {
		uint16_t val = modrm_read16(cpu,bus,&m);
		cpu->sp.word-=2;

		uint32_t phyAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
		bus_write16(bus,phyAddr,val);
		} else 
		 return;
}






//POP r/m16 [0x8F]
void op_popRM16(CPU_x86 *cpu, Bus *bus)
{

	    uint8_t modrm_byte = cpu_fetch8(cpu,bus);
		ModRM m = decode_modrm_byte(modrm_byte);

		if(m.reg == 0) {

			uint32_t phyAddr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
			uint16_t val = bus_read16(bus,phyAddr);
			cpu->sp.word+=2;


			modrm_write16(cpu,bus,&m,val);
		}



}
//PUSH segment [0x06,0x0E,0x16,0x1E]
void op_pushSeg(CPU_x86 *cpu, Bus *bus)
{

		uint32_t phyAddr = bus_translate_addr(cpu->cs,cpu->ip-1);
                uint8_t opcode = bus_read8(bus,phyAddr);

                uint8_t sreg_indx = (opcode >> 3) & 0x03;
                uint16_t val = get_cpu_sreg(cpu,sreg_indx);
                cpu->sp.word-=2;
                uint32_t Addr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
                bus_write16(bus,Addr,val);

}


//POP segment [0x07,0x17,0x1F]
void op_popSeg(CPU_x86 *cpu, Bus *bus) 
{

		uint32_t phyAddr = bus_translate_addr(cpu->cs,cpu->ip-1);
                uint8_t opcode = bus_read8(bus,phyAddr);

                        uint8_t sreg_indx = (opcode >> 3) & 0x03;
			uint32_t Addr = ((uint32_t)cpu->ss << 4) + cpu->sp.word;
			uint16_t val = bus_read16(bus,Addr);
			cpu->sp.word+=2;
			set_cpu_sreg(cpu,sreg_indx,val);

}




