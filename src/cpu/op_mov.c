#include "cpu.h"
#include "modrm.h"
#include "opcodes.h"
#include "bus.h"


//MOV r/m8, r8 [0x88]
void op_mov_rm8_88(CPU_x86 *cpu, Bus *bus)
{

	uint8_t modrm_byte = cpu_fetch8(cpu,bus);
	ModRM m = decode_modrm_byte(modrm_byte);
	uint8_t val = *get_reg8_ptr(cpu,m.reg);
	modrm_write8(cpu,bus,&m,val);


}



//MOV r/m16, r16 [0x89]
void op_mov_rm16_89(CPU_x86 *cpu, Bus *bus)
{

	uint8_t modrm_byte = cpu_fetch8(cpu,bus);
	ModRM m = decode_modrm_byte(modrm_byte);
	uint16_t val = *get_reg16_ptr(cpu, m.reg);
	modrm_write16(cpu,bus,&m,val);


}




//MOV r8, r/m8 [0x8A]
void op_mov_r8_rm8_8a(CPU_x86 *cpu, Bus *bus)
{

	uint8_t modrm_byte = cpu_fetch8(cpu,bus);
	ModRM m = decode_modrm_byte(modrm_byte);
	uint8_t val = modrm_read8(cpu,bus,&m);
	*get_reg8_ptr(cpu, m.reg) = val;


}



//MOV r16, r/m16 [0x8B]
void op_mov_r16_rm16_8b(CPU_x86 *cpu, Bus *bus)
{


	uint8_t modrm_byte = cpu_fetch8(cpu,bus);
	ModRM m = decode_modrm_byte(modrm_byte);
	uint16_t val = modrm_read16(cpu,bus,&m);
	*get_reg16_ptr(cpu,m.reg) = val;


}



//MOV r/m16, Sreg [0x8C]
void op_mov_rm16_sreg_8c(CPU_x86 *cpu, Bus *bus)
{

         
	uint8_t modrm_byte = cpu_fetch8(cpu,bus);
	ModRM m = decode_modrm_byte(modrm_byte);
       
	uint16_t sreg_val = modrm_read16(cpu,bus,&m);
	modrm_write16(cpu,bus,&m,sreg_val);

}



//MOV Sreg, r/m16 [0x8E]
void op_mov_sreg_rm16_8e(CPU_x86 *cpu, Bus *bus)
{

	uint8_t modrm_byte = cpu_fetch8(cpu,bus);
	ModRM m = decode_modrm_byte(modrm_byte);

	uint16_t sreg_val = modrm_read16(cpu,bus,&m);
	*get_reg16_ptr(cpu,m.reg) = sreg_val;

}





//MOV reg8, imm8 [0xB0...0xB7]
void op_mov_reg8_imm8(CPU_x86 *cpu, Bus *bus)
{

      //get the opcode byte that was fetched
      uint32_t pc = ((uint32_t)cpu->cs << 4) + (cpu->ip-1);
      uint8_t opcode = bus_read8(bus,pc);


      //Extract the target 8-Bit register index from lowest 3 bits
      uint8_t reg_indx = opcode & 0x07;

      //Fetch the immediate (next byte)
      uint8_t imm = cpu_fetch8(cpu,bus);

      *get_reg8_ptr(cpu,reg_indx) = imm;


}



//MOV reg16, imm16 [0xB8 ... 0xBF]
void op_mov_reg16_imm16(CPU_x86 *cpu, Bus *bus)
{

      uint32_t pc = ((uint32_t)cpu->cs << 4) + (cpu->ip-1);
      uint8_t opcode = bus_read8(bus,pc);
      uint8_t reg_indx = opcode & 0x07;


      uint16_t imm = cpu_fetch16(cpu,bus);
      *get_reg16_ptr(cpu,reg_indx) = imm;


}



//MOV AL, msoffset8 [0xA0]
void op_mov_al_msoffset8(CPU_x86 *cpu, Bus *bus)
{

	uint16_t offset = cpu_fetch16(cpu,bus);
	uint32_t phyAddr = ((uint32_t)cpu->ds << 4) + offset;
	uint8_t val = bus_read8(bus,phyAddr);
	*get_reg8_ptr(cpu,0) = val; //AL


}


//MOV AX, msoffset16 [0xA1]
void op_mov_ax_msoffset16(CPU_x86 *cpu, Bus *bus)
{

      
        uint16_t offset = cpu_fetch16(cpu,bus);
	uint32_t phyAddr = ((uint32_t)cpu->ds << 4) + offset;
	cpu->ax.word = bus_read16(bus,phyAddr);


}


//MOV msoffset8, AL [0xA2]
void op_mov_msoffset8_al(CPU_x86 *cpu, Bus *bus)
{


       	uint16_t offset = cpu_fetch16(cpu,bus);
	uint32_t phyAddr = ((uint32_t)cpu->ds << 4) + offset;
	uint8_t AL_val = *get_reg8_ptr(cpu,0); 
	bus_write8(bus,phyAddr,AL_val);


}


//MOV msoffset16, AX [0xA3]
void op_mov_offset16_ax(CPU_x86 *cpu, Bus *bus)
{

        uint16_t offset = cpu_fetch16(cpu,bus);
	uint32_t phyAddr = ((uint32_t)cpu->ds << 4) + offset;
	bus_write16(bus,phyAddr,cpu->ax.word);


}



// MOV r/m8, imm8 [0xC6]
void op_mov_rm8_imm8(CPU_x86 *cpu, Bus *bus)
{

       uint8_t modrm_byte = cpu_fetch8(cpu,bus);
       ModRM m = decode_modrm_byte(modrm_byte);
       uint8_t imm = cpu_fetch8(cpu,bus);
       modrm_write8(cpu,bus,&m,imm);



}



//MOV r/m16, imm16 [0xC7]
void op_mov_rm16_imm16(CPU_x86 *cpu, Bus *bus)
{


       uint8_t modrm_byte = cpu_fetch8(cpu,bus);
       ModRM m = decode_modrm_byte(modrm_byte);
       uint16_t imm = cpu_fetch8(cpu,bus);
       modrm_write16(cpu,bus,&m,imm);




}



