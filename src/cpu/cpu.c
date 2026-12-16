#include "cpu.h"
#include "modrm.h"
#include "opcodes.h"
#include "system_bus.h"
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

// No Operation [0x90] 
void op_nop_0x90(CPU_x86 *cpu, Bus *bus) {

(void)cpu;
(void)bus;

} 


// HLT [0xF4]

void op_hlt_f4(CPU_x86 *cpu, Bus *bus)
{
 (void)bus;
  cpu->halted = true;


}
const OpcodeHandler opcode_table[256] = {


//Move Operations
[0xA0] =  op_mov_al_msoffset8,
[0xA1] =  op_mov_ax_msoffset16,
[0xA2] =  op_mov_msoffset8_al,
[0xA3] =  op_mov_offset16_ax,
[0xB0 ... 0xB7] = op_mov_reg8_imm8,
[0xB8 ...  0xBF] = op_mov_reg16_imm16,
[0xC6] =  op_mov_rm8_imm8,
[0xC7] =  op_mov_rm16_imm16,
[0x88] =  op_mov_rm8_88,
[0x89] =  op_mov_rm16_89,
[0x8A] =  op_mov_r8_rm8_8a,
[0x8B] =  op_mov_r16_rm16_8b,
[0x8C] =  op_mov_rm16_sreg_8c,
[0x8E] =  op_mov_sreg_rm16_8e,


//Stack Operations
[0x50 ... 0x57] = op_pushReg16,
[0x58 ... 0x5F] = op_popReg16,
[0x9C] = op_pushf,
[0x9D] = op_popf,
[0xFF] = op_pushRM16,
[0x8F] = op_popRM16,
[0x06] = op_pushSeg,
[0x0E] = op_pushSeg,
[0x16] = op_pushSeg,
[0x07] = op_popSeg,
[0x17] = op_popSeg,
[0x1F] = op_popSeg,



//Jump Operations
[0x70 ... 0x7F] = op_jmp_0x7X,
[0xE3] = op_jcxz,
[0xEB] = op_jmp_ebbie,
[0xE9] = op_jmp_rel16,
[0xEA] = op_jmp_ptr_ea,


//Subroutine Calls & Returns
[0xE8] = call_rel16_e8,
[0xC3] = op_ret_c3,
[0xCB] = op_retf_cb,

//Software Interrupt
[0xCD] = op_INT_imm8,

[0x90] = op_nop_0x90,
[0xF4] = op_hlt_f4,









};




void cpu_init(CPU_x86 *cpu) {

memset(cpu,0,sizeof(*cpu));


cpu->cs = 0xF000;
cpu->ip = 0xFFF0;


cpu->ss = 0x0000;
cpu->sp.word = 0xFFFE;

cpu->flags = 0x0002;
}



void cpu_step(CPU_x86 *cpu, Bus *bus) {

  if(cpu->halted)
    return;




  uint8_t opcode = cpu_fetch8(cpu,bus);

  OpcodeHandler opHandler = opcode_table[opcode];


  if(opHandler != NULL) {

   opHandler(cpu,bus);

  } else {

	  printf("[CPU ERROR]: Unimplemented opcode: 0x%02X at %04X:%04X\n",
		opcode,cpu->cs,(uint16_t)(cpu->ip-1));
		cpu->halted = true;


}

}
