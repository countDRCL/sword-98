#ifndef BUS_H
#define BUS_H

#include <stdint.h>



typedef struct Bus {

	uint8_t ram[1024 * 1024];

} Bus;


static inline uint32_t bus_translate_addr(uint16_t segment, uint16_t offset)
{

      uint32_t address = (((uint32_t)segment << 4) + offset) & 0xFFFFF;
     return address;


} 




//initialize Bus / Clear RAM
void bus_init(Bus *bus);

//8-Bit Read/Write
uint8_t bus_read8(Bus *bus, uint32_t addr);
void bus_write8(Bus *bus, uint32_t addr, uint8_t val);

//16-bit Read/Write
uint16_t bus_read16(Bus *bus, uint32_t addr);
void bus_write16(Bus *bus, uint32_t addr, uint16_t val);







#endif
