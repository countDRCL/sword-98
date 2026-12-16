#ifndef IO_H
#define IO_H




#include <stdint.h>
#include "pic8259.h"


//Initialize the I/O Bus and bind device pointers
void io_init(DualPic *pic);

//Byte (8-Bit) I/O Access
uint8_t io_read8(uint16_t port);
void io_write8(uint16_t port, uint8_t val);


//Word (16-bit) I/O Access 
uint16_t io_read16(uint16_t port);
uint16_t io_write16(uint16_t port, uint16_t val);



#endif
