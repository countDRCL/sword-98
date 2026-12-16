#include "bus.h"
#include <string.h>
#include <stdio.h>




void bus_init(Bus *bus)
{
	memset(bus->ram,0,sizeof(bus->ram));
}



//8-Bit Read/Write implementation:
uint8_t bus_read8(Bus *bus, uint32_t addr)
{

	//Enforce 20 bits to the address wraparound
	uint32_t PhyAddress = addr & 0xFFFFF;
	return bus->ram[PhyAddress];

}


void bus_write8(Bus *bus, uint32_t addr, uint8_t val) 
{

    uint32_t PhyAddress = addr & 0xFFFFF;
    bus->ram[PhyAddress] = val;
     

}



//16-Bit Read/Write implementation:
uint16_t bus_read16(Bus *bus, uint32_t addr)
{

	// bits 0-7
	uint8_t low = bus_read8(bus,addr);
	// bits 8-15
	uint8_t high = bus_read8(bus,addr+1);


	return (uint16_t)((high << 8) | low);

}



void bus_write16(Bus *bus, uint32_t addr, uint16_t val)
{

	//0-7
	uint8_t low = (uint8_t) val & 0xFF;
	//8-15
	uint8_t high = (uint8_t) ((val >> 8) & 0xFF);


	bus_write8(bus,addr,low);
	bus_write8(bus,addr+1,high);



}
