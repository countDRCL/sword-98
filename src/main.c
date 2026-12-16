#include <stdio.h>
#include <string.h>
#include "cpu.h"
#include "bus.h"
#include "opcodes.h"
#include "system_bus.h"



int main(void) {

	CPU_x86 cpu;
	Bus bus;
    

	bus_init(&bus);
	cpu_init(&cpu);


	uint32_t code_start = ((uint32_t)cpu.cs << 4) + cpu.ip;



	bus_write8(&bus, code_start + 0, 0xB8); //MOV AX, 0x1234
	bus_write8(&bus, code_start + 1, 0x34);
	bus_write8(&bus, code_start + 2, 0x12);


    bus_write8(&bus, code_start + 3, 0xBB); // MOV BX, 0x5678
    bus_write8(&bus, code_start + 4, 0x78);
    bus_write8(&bus, code_start + 5, 0x56);

	bus_write8(&bus, code_start + 6, 0x50); //PUSH AX
    bus_write8(&bus, code_start + 7, 0x53); //PUSH BX    
	bus_write8(&bus, code_start + 8, 0x59); //POP CX
        
	bus_write8(&bus, code_start + 9, 0xEB); // JMP short
    bus_write8(&bus, code_start + 10, 0x02);



	bus_write8(&bus, code_start + 11, 0x90); //NOP
    bus_write8(&bus, code_start + 12, 0x90); //NOP
    bus_write8(&bus, code_start + 13, 0xF4); //HLT
  
						


	printf("================= STARTING CPU =============\n");
	printf("Initial State | CS:IP: %04X:%04X | SS:SP %04X:%04X\n\n",
		cpu.cs, cpu.ip, cpu.ss, cpu.sp.word );

	for(int i = 0; i <= 5; i++) {

		uint16_t last_ip = cpu.ip;

		cpu_step(&cpu,&bus);


		printf("Step %d [IP: 0x%04X - > 0x%04X]\n",i,last_ip,cpu.ip);
		printf(" AX: 0x%04X | BX: 0x%04X | CX: 0x%04X | SP: 0x%04X \n",cpu.ax.word,cpu.bx.word,cpu.cx.word,cpu.sp.word);
		printf("------------------------------------------------------------\n");




	}



	return 0;

}
