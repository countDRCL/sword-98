#ifndef PIT_H
#define PIT_H

#include <stdbool.h>

struct DualPic;



//PC-98 8253 PIT I/O Ports
#define PIT_PORT_COUNTER0 0x71
#define PIT_PORT_COUNTER1 0x72
#define PIT_PORT_COUNTER2 0x75
#define PIT_PORT_CONTROL 0x77 




typedef enum {

	ACCESS_LATCH = 0x00;   // Latch Counter Command
	ACCESS_LOW_BYTE = 0x01 // Read/Write Low byte only
	ACCESS_HI_BYTE = 0x02  // Read/Write High Byte only
	ACCESS_LO_HI_BYTE = 0x03 //Read/Write Low then High byte

} PitAccessMode;


typedef struct {

uint16_t reloadValue;    //Programmed reload count
uint16_t currentCount;   //Active Countdown value
uint16_t latchedCount;   //latch count for CPU reading
uint8_t mode;            //Operatimg mode (0 through 5)
PitAccessMode accessMode; //Byte access mode
bool writeState;          //false = low byte next, true = high byte next
bool readState;           //false = low byte next, true = high byte next
bool isLatched;           //true if counter is frozen for a reason
bool bcdMode;             //false = 16-bit binary, true = 4-digit BCD


} PitCounter;

typedef struct {

	PitCounter counters[3];

} PIT8253;



void pitInit(PIT8253 *pit);

//I/O port writes (Ports 0x71,0x73,0x75,0x77)
void pitWrite(PIT8253 *pit, uint16_t port, uint8_t val);
//I/O port reads  (Ports 0x71,0x73,0x75,0x77)
uint8_t pitRead(PIT8253 *pit, uint16_t port;


void pitTick(PIT8253 *pit, DualPic *pic, uint32_t cpuCycles);
#endif
