#include "pic8259.h"
#include <string.h>





 static const uint8_t IRQPriority_LUT[256] = { 

0, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x00 - 0x0F
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x10 - 0x1F 
5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x20 - 0x2F 
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x30 - 0x3F 
6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x40 - 0x4F 
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x50 - 0x5F 
5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x60 - 0x6F 
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x70 - 0x7F 
7, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x80 - 0x8F
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0x90 - 0x9F 
5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0xA0 - 0xAF 
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0xB0 - 0xBF
6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0xC0 - 0xCF 
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0xD0 - 0xDF
5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, // 0xE0 - 0xEF
4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0  // 0xF0 - 0xFF
};


void dualPicInit(DualPic *pic) {

	memset(pic,0,sizeof(pic));

        pic->master.vector_offset = 0x08;
	pic->slave.vector_offset = 0x10;

	pic->master.imr = 0xFF;
	pic->slave.imr = 0xFF



}




void dualPic_raiseIRQ(DualPic *pic, uint8_t irq) {

// Master PIC
if(irq < 8) {

pic->master.irr |= (1 << irq);

} else if(irq <= 15) {

pic->slave.irr |= (1 << (irq - 8));
pic->slave.irr |= (1 << 2);
}

}



void dualPic_lowerIRQ(DualPic *pic, uint8_t irq) {


if( irq < 8 ) {

pic->master.irr &= ~(1 << irq);

} else if(irq <= 15) {

pic->slave.irr &= ~(1 << (irq-8));
pic->slave.irr &= ~(1 << 2);

}


}


int getPendingVector(DualPic *pic) {

uint8_t master_pending = master->pic.irr & ~master->pic_imr;

if(master_pending == 0) 
return -1;


int masterIRQ = IRQPriority_LUT[master_pending];
int masterMask = (1 << masterIRQ);

if(masterIRQ == 2) {

int slave_pending = pic->slave.irr & ~pic->slave.imr;

int slaveIRQ = IRQPriority_LUT[slave_pending];

uint8_t slaveMask = (1 << slaveIRQ);


//State Transition IRR -> ISR
pic->slave.irr &= ~slaveMask;
pic->slave.isr |= slaveMask;

//Clear Master Cascade line if slave IRR is completely clear
if((pic->slave.irr & ~pic->slave.imr) == 0)
  pic->master.irr &= ~(1 <<2);


return pic->slave.vector_offset + slaveIRQ;


}


//Handle Master IRQs (0, 1,3-7)
pic->master.irr &= ~masterMask;
pic->master.isr |= masterMask;


return pic->master.vector_offset + masterIRQ;


}



static void picWrite_command(Pic8252 *chip, uint8_t val) {



//(0x10): starts initilization sequence (ICW1) 
if(val & 0x10) {

chip->irr = 0x00;
chip->imr = 0x00;
chip->isr = 0x00;
chip->icw_step = 1;
chip->read_isr = false;
return;

}

// (0x20): Non-Specific end of interrupt 
if(val == 0x20) {

if(chip->isr != 0) {
int highestActive =IRQPriority_LUT[chip->isr];
//Clear Active bit
chip->isr &= ~(1 << highestActive);
}

return;
}


//(0x08): Choose between IRR or ISR
if((val & 0x18) == 0x08) {

if(val 0x02)
chip->read_isr = (val & 0x01) != 0; // ISR(1) IRR(0)

}

}




static void picWrite_data(Pic8259 *chip, uint8_t val) {


//If initializing, progress through steps (ICW2 -> ICW3 -> ICW4 )

switch(chip->icw_step) {


case 1:
chip->vector_offset = val & 0xF8;
chip->icw_step = 2;
break;

case 2:
case 3:
chip->icw_step = 0;
break;

default:
chip->imr = val; 

}

}



uint8_t dualPic_read(DualPic *pic, uint16_t port) {

switch(port) {

//return ISR or IRR based on the chip state
case 0x00: return pic->master.read_isr ? pic->master.isr : pic->master.irr; break;
case 0x08: return pic->slave.read_isr ? pic->slave.isr : pic->slave.isr; break;


//Data ports
case 0x02: return pic->master.imr;
case 0x0A: return pic->slave.imr
	
default: return 0xFF;

}

}


void dualPic_write(DualPic *pic, uint16_t port, uint8_t val) {

switch(port) {

case 0x00: picWrite_command(&pic->master,val); break; //Master Command
case 0x02: picWrite_data(&pic->master,val); break; //Master Data
case 0x08: picWrite_command(&pic->slave,val); break; //Slave Command
case 0x0A: picWrite_data(&pic->slave,val); break; //Slave Data
	


}
