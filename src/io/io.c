#include "io.h"
#include <stdio.h>



static DualPic *gPic = NULL;


void io_init(DualPic *pic) {

	gPic = pic;

}


uint8_t io_read8(uint16_t port) {

switch(port) {

//Dual 8259 PIC Ports
	case 0x00: //Master Command (IRR/ISR)
	case 0x02: //Master Data    (IMR)
	case 0x08: //Slave Commnand (IRR/ISR)
	case 0x0A: //Slave Data     (IMR)
        if(g_pic) {
        return dualPic_read(gPic,port);
	}
	return 0xFF;

	default:
	return 0xFF; //Unmapped PC-98 open bus
}

}


void io_write8(uint16_t port,uint8_t val) {

switch(port) {

//Dual 8259 PIC Ports
	case 0x00: //Master Command (IRR/ISR)
	case 0x02: //Master Data    (IMR)
	case 0x08: //Slave Commnand (IRR/ISR)
	case 0x0A: //Slave Data     (IMR)
        if(g_pic) {
        return dualPic_write(gPic,port,val);
	}
	return 0xFF;

	default:
	return 0xFF; //Unmapped PC-98 open bus
}

}



uint16_t io_read16(uint16_t port) {


	uint8_t low = io_read8(port);
	uint8_t high = io_read8(port+1);

	return (uint16_t)low | ((uint16_t)high << 8);

}


void io_write16(uint16_t port, uint16_t val) {


io_write8(port, (uint8_t)(val & 0xFF));
io_write8(port+1,(uint8_t)((val >> 8) & 0xFF));


}





