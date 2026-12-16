

#ifndef OPCODES_H
#define OPCODES_H

typedef struct CPU_x86 CPU_x86;
typedef struct Bus Bus;
typedef struct SystemBus SystemBus;

typedef void (*OpcodeHandler)(CPU_x86 *cpu, Bus *bus);
extern const OpcodeHandler opcode_table[256];


//Move Operations
void op_mov_rm8_88(CPU_x86 *cpu, Bus *bus);
void op_mov_rm16_89(CPU_x86 *cpu, Bus *bus);
void op_mov_r8_rm8_8a(CPU_x86 *cpu, Bus *bus);
void op_mov_r16_rm16_8b(CPU_x86 *cpu, Bus *bus);
void op_mov_rm16_sreg_8c(CPU_x86 *cpu, Bus *bus);
void op_mov_sreg_rm16_8e(CPU_x86 *cpu, Bus *bus);
void op_mov_reg8_imm8(CPU_x86 *cpu, Bus *bus);
void op_mov_reg16_imm16(CPU_x86 *cpu, Bus *bus);
void op_mov_al_msoffset8(CPU_x86 *cpu, Bus *bus);
void op_mov_ax_msoffset16(CPU_x86 *cpu, Bus *bus);
void op_mov_msoffset8_al(CPU_x86 *cpu, Bus *bus);
void op_mov_offset16_ax(CPU_x86 *cpu, Bus *bus);
void op_mov_rm8_imm8(CPU_x86 *cpu, Bus *bus);
void op_mov_rm8_imm8(CPU_x86 *cpu, Bus *bus);
void op_mov_rm16_imm16(CPU_x86 *cpu, Bus *bus);



//Stack Operations 
void op_pushReg16(CPU_x86 *cpu, Bus *bus);
void op_popReg16(CPU_x86 *cpu, Bus *bus);
void op_pushf(CPU_x86 *cpu, Bus *bus);
void op_popf(CPU_x86 *cpu, Bus *bus);
void op_pushRM16(CPU_x86 *cpu, Bus *bus);
void op_popRM16(CPU_x86 *cpu, Bus *bus);
void op_pushSeg(CPU_x86 *cpu, Bus *bus);
void op_popSeg(CPU_x86 *cpu, Bus *bus);



//Jump Operations
void op_jmp_0x7X(CPU_x86 *cpu, Bus *bus);
void op_jcxz(CPU_x86 *cpu, Bus *bus);
void op_jmp_ebbie(CPU_x86 *cpu, Bus *bus);
void op_jmp_rel16(CPU_x86 *cpu, Bus *bus);
void op_jmp_ptr_ea(CPU_x86 *cpu, Bus *bus);





//Subroutine Calls & Returns
void call_rel16_e8(CPU_x86 *cpu, Bus *bus);
void op_ret_c3(CPU_x86 *cpu, Bus *bus);
void op_retf_cb(CPU_x86 *cpu, Bus *bus);



void op_INT_imm8(CPU_x86 *cpu, SystemBus *bus, uint8_t vector_num);










#endif
