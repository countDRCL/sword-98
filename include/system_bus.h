#include <stdint.h>

#ifndef SYSTEM_BUS
#define SYSTEM_BUS


#define MAIN_MEMORY_SIZE (640 * 1024) //0x00000 - 0x9FFFF (640 KB)
#define TEXT_VRAM_SIZE (16 * 1024) //0x0A0000 - 0x0A3FFF (16 KB)
#define CG_WINDOW_SIZE (4 * 1024)  //0x0A4000 - 0x0A4FFF (4 KB)
#define EXT_ROM_SIZE (128 * 1024) //0x0C0000 - 0x0DFFFF (128 KB)
#define GVRAM_P012_SIZE (96 * 1024) //0x0A8000 - 0x0BFFFF (96 KB)
#define GVRAM_P3_SIZE (32 * 1024)   //0x0E0000 - 0x0E7FFF (32 KB)
#define SYSTEM_ROM_SIZE (96 * 1024) //0x0E8000 - 0x0FFFFF (96 KB)




typedef struct SystemBus {

    //Main Memory
    uint8_t ram[MAIN_MEMORY_SIZE];

    //Video RAM for text
    uint8_t text_vram[TEXT_VRAM_SIZE];

    //CG (Character Generator) Window
    uint8_t cg_window[CG_WINDOW_SIZE];

    //Reserved Area for User's ROM & System ROM
    uint8_t ext_rom[EXT_ROM_SIZE];


    //Video RAM for graphics (Plane 0,1,2)
    uint8_t gvram_p012[GVRAM_P012_SIZE];

    //Video RAM for graphics (Plane 3)
    uint8_t gvram_p3[GVRAM_P3_SIZE];

    //System ROM
    uint8_t system_rom[SYSTEM_ROM_SIZE];






} SystemBus;






uint16_t pc98_read16(SystemBus *Bus, uint32_t addr);



void pc98_write8(SystemBus *bus, uint32_t addr, uint8_t val);
void pc98_write16(SystemBus *bus, uint32_t addr, uint16_t val);
















#endif

