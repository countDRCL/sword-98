#include "system_bus.h"


uint8_t pc98_read8(SystemBus *bus, uint32_t addr) {

//Enforce 24-bits because PC98 C-bus uses it
addr &= 0xFFFFFF;

//Main Memory
if(addr < MAIN_MEMORY_SIZE)
 return bus->ram[addr];

//Video RAM for text
if(addr >= 0x0A0000 && addr <= 0x0A3FFF)
return bus->text_vram[addr];

//CG window (Read-Only Font ROM mapping)
if(addr >= 0x0A4000 && addr <= 0x0A4FFF)
return bus->cg_window[addr];

//Extension ROM (Read-Only)
if(addr >= 0x0C0000 && addr <= 0x0DFFFF)
return bus->ext_rom[addr];

//Graphics VRAM Plane 0,1,2
if(addr >= 0xA8000 && addr <= 0x0BFFFF)
return bus->gvram_p012[addr];

//Graphics VRAM Plane 3
if(addr >= 0x0E0000 && addr <= 0x0E7FFF)
return bus->gvram_p3[addr];

//System BIOS & ITF ROM (Read-Only)
if(addr >= 0x0E8000 && addr <= 0x0FFFFF)
return bus->system_rom[addr];


return 0xFF;

}



void pc98_write8(SystemBus *bus, uint32_t addr, uint8_t val)
{


	addr &= 0xFFFFFF;

	if(addr < MAIN_MEMORY_SIZE) {
	bus->ram[addr] = val;
	return;
	}


        if(addr >= 0x0A0000 && addr <= 0x0A3FFF) {
        bus->text_vram[addr - 0x0A0000] = val;
	return;
	}

	 
        //READ-ONLY
	if(addr >= 0x0A4000 && addr <= 0x0A4FFF) {
	return;
	}
	

	if(addr >= 0x0C0000 && addr <= 0x0DFFFF) {
	return;
	}

	if(addr >= 0x0A8000 && addr <= 0x0BFFFF) {
	bus->gvram_p012[addr - 0xA8000] = val;
	return;
	}


	if(addr >= 0x0E0000 && addr <= 0x0E7FFF) {
        bus->gvram_p3[addr-0x0E0000] = val;
	return;
        }


	if(addr >= 0x0E8000 && addr <= 0x0FFFFF) {
	return;
	}




}


uint16_t pc98_read16(SystemBus *bus, uint32_t addr)
{
            uint8_t low = pc98_read8(bus,addr);
	    uint8_t high = pc98_read8(bus,addr+1);


	    return (uint16_t)low | ((uint16_t)high << 8);

}


void pc98_write16(SystemBus *bus, uint32_t addr, uint16_t val) {

         pc98_write8(bus,addr,(uint8_t)(val & 0xFF));  //Low byte first
         pc98_write8(bus,addr+1,(uint8_t)((val >> 8) & 0xFF)); //High byte second

}
