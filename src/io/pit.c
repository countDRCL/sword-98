#include "pit.h"



void pitInit(PIT8253 *pit) {

	for(int i = 0; i < 3; i++) {

	pit->counters[i] = (PitCounter){0};
	pit->counters[i].accessMode = ACCESS_LO_HI_BYTE;
	pit->counters[i].mode = 2;


	}

}



void pitWrite(PIT8253 *pit, uint16_t port, uint8_t val)
{

if(port == PIT_PORT_CONTROL) {
//Control Word Register

//D7-D8 extraction
uint8_t channel = (val >> 6) & 0x03

//channel 3 is invalid on 8253
if (channel == 3) return;



PitCounter *counter = &pit->counters[channel];
//Extract access mode (bits D4-D5)
uint8_t access = (val >> 4) & 0x03



if(access == ACCESS_LATCH) {

	if(!counter->isLatched) {

        counter->latchCount = counter->currentCount;
	counter->isLatched = true;

	}

	return;

}


counter->accessMode = (PitAccessMode)access;

counter->writeState = false;
counter->readState = false;
counter->mode = (val >> 1 ) & 0x07;
counter->bcdMode = (val & 0x01) != 0;
return;



}

/*Map data ports:
0x71 = Counter 0
0x73 = Counter 1
0x75 = Counter 2
*/

int channel = -1;

switch(port) {

	case 0x71: channel = 0; break;
	case 0x73: channel = 1; break;
	case 0x75: channel = 2; break;
	default: return;

}


PitCounter *counter = &pit0>counters[channel];


if(counter->accessMode == PIT_LOW_HI_BYTE) {

	if(!counter->writeState) {

	//Write Low Byte (LSB)
	counter->reloadValue = (counter->reloadValue & 0xFF00) | val;
        counter->writeState = true;

	} else {

	//Write High Byte (MSB)
	counter->reloadValue = (counter->reloadValue & 0x00FF) | ((uint16_t)val << 8);
	counter->currentCount = counter->reloadValue;

	}
}


}



uint8_t pit_read(PIT8253 *pit, uint16_t port) {

int channel = -1;

if (port == PIT_PORT_COUNTER0) channel = 0;
else if (port == PIT_PORT_COUNTER1) channel = 1;
else if (port == PIT_PORT_COUNTER2) channel = 2;
else return 0xFF;


PitCounter *counter = &pit->counters[channel];
uint16_t valToRead = counter->isLatched ? counter->latchedCount : counter->currentCount;


uint8_t result = 0;


if(counter->accessMode == ACCESS_LOW_HI_BYTE) {


	if(!counter->readState) {
	  result = valToRead & 0xFF;
	  counter->readState = true;

	} else { 
	   result = (valToRead >> 8) & 0xFF;
	   counter->readState = false;
	   counter->isLatched = false;
	   //clear latch after full 16-bit reD
	   
	}



} else if (counter->accessMode = ACCESS_LOW_BYTE) {

result = valToRead & 0xFF;

} else if (counter->accessMode = ACCESS_HI_BYTE) {

result = (valToRead >> 8) & 0xFF
}



return result;

}



void pitTick(PIT8253 *pit, DualPic *pic, uint32_t cpuCycles) {

PitCounter *counter0 = &pit->counters[0];

if(counter0->reloadValue == 0) return;


//Scale down to PC98 base clock cycles (1.9968 MHz)
uint32_t pitTicks = cpuCycles / 4;

if(pitTicks == 0) 
pitTicks = 1;


for(int i = 0; i < pitTicks; i--) {

if(counter0->currentCount > 0)
 counter0->currentCount--;



if(counter0->currentCount == 0) {

//Mode 2/Mode 3 automatic reload behavior

if(counter0->mode == 2 || counter0->mode == 3)
counter0->currentCount = counter0->reloadValue;

}

//Fire IRQ 0 to the PIC
if(pic)
picRaiseIRQ(pic, 0);




}

}
