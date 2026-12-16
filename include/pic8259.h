#ifndef PIC8259_H
#define PIC8259_H

#include <stdint.h>
#include <stdbool.h>


//Intel 8259
typedef struct {

uint8_t imr; // Interrupt Mask Register (1 = masked/disabled)
uint8_t irr; // Interrupt Request Register (1 = Line is HIGH or pending)
uint8_t isr; // In-Service Register (1 = cpu is currently handling a interrupt)
uint8_t vector_offset; //Base Interrupt Vector (0x08 for master, 0x10 for slave)
uint8_t icw_step; //Tracks initialization commandds (icw1-icw4)
bool init_mode; //Active flag during initialization
bool read_isr;


} Pic8259;



typedef struct {

	Pic8259 master;
	Pic8259 slave;

} DualPic;


//Life cycle & Control
void dualPicInit(DualPic *pic);

//Peripheral IRQ Line Signals
void dualPic_raiseIRQ(DualPic *pic, uint8_t irq);
void dualPic_lowerIRQ(DualPic *pic, uint8_t irq);
int getPendingVector(DualPic *pic);


// I/O Hook calls
uint8_t dualPic_read(DualPic *pic, uint16_t port);
void dualPic_write(DualPic *pic, uint16_t port, uint8_t val);






#endif
