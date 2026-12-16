#include "gdc.h"


#define GDC_STAT_IE (1 << 0) //Light Pen | Interrupt Flag
#define GDC_STAT_DR (1 << 1) // Drawing active (1 = drawing in progress)
#define GDC_STAT_DV (1 << 2) // Display Active (Vsync, Active Region)
#define GDC_STAT_LWR (1 << 3) // Light pen ready
#define GDC_STAT_QUEUE_EMPTY (1 << 4) // FIFO Empty
#define GDC_STAT_QUEUE_FULL (1 << 5) // FIFO Full
#define GDC_STAT_DATA_READY (1 << 6) //Data ready for CPU ready
				     

void gdc_queue_init(gdcQueue *q)
{
    q->head = 0;
    q->tail = 0;
    q->count = 0;

    for(int i = 0; i < MAX_QUEUE_SIZE; i++)
    q->buffer[i] = 0;

  
}

bool isQEmpty(const gdcQueue *q)
{
  return (q->count == 0);
}

bool isQFull(const gdcQueue *q)
{
  return (q->count >= MAX_QUEUE_SIZE)
}


bool gdc_enqueue(gdcQueue *q, uint16_t val)
{
    if(isQFull(q))
    return false;

  q->buffer[q->tail] = val;
  q->tail = (q->tail + 1) % MAX_QUEUE_SIZE;
  q->count++;
  return true;
  
  
}


uint16_t gdc_dequeue(gdcQueue *q)
{

if(isQEmpty(q))
return 0;

uint16_t val = q->buffer[q->tail];
q->head = (q->head + 1) % MAX_QUEUE_SIZE;

return val;

  
}


void gdc_init(UDP7220_GDC *gdc, uint16_t vram_buffer)
{

  gdc->vram_plane[ead] = vram_buffer;
  gdc->displayEnabled = false;


//Reset Queue
gdc->fifo.head = 0;
gdc->fifo.tail = 0;
gdc->fifo.count = 0;

  
}


//Update Internal Status Flags based on current queue and machine state
void gdc_update_status(UDP7220_GDC *gdc)
{
        //Reset Flags
	gdc->status_reg = 0;

	if(isQEmpty(&gdc->fifo) {
	  gdc->status_reg |= GDC_STAT_QUEUE_EMPTY;

	}

	if(isQFull(&gdc->fifo) {
	 gdc->status_reg |= GDC_STAT_QUEUE_FULL;
	 }

	 if(gdc->isDrawing) {
	 gdc->status_reg |= GDC_STAT_DR;

	 }

}


uint8_t gdc_get_param_count(uint8_t cmd)
{

     switch(cmd) {

     case 0x00:  //RESET (master/slave sync & timing)
     case 0x01:  //RESET Variant
     return 8;


     case 0x0C: //STOP
     case 0x0D: //START
     return 0;

     //Display Layout & parameters
     case 0x47: //PITCH
     return 1:

     case 0x49: //CSRW (cursor address / dot position)
     return 2;

     case 0x4B: //PRAM (parameter ram setup)
     return 8;

     case 0x4C: //VECTW, vector parameter
     return 11;

     case 0x20: //WDAT / Memory write trigger
     return 0;

     default:
     return 0;

     }

}

void gdc_execute_command(UDP7220_GDC *gdc)
{

	if(!gdc || !gdc->hasPendingCmd)
	 return;


	uint8_t cmd = gdc->current_cmd;
	uint8_t needed = gdc_get_param_count(cmd);


	//1. Hold off until all required parameters have been enqueued
	if(gdc->fifo.count < needed) {
	gdc_update_status(gdc);
	return;
	}


	//2. Pop only the exact number of parameters this command excepts

	uint16_t params[16] = {0};

	for(uint8_t i = 0; i < needed && i < 16; i++) {
		if(!isQEmpty(&gdc->fifo)) {
		params[i] = gdc_dequeue(&gdc->fifo);
		}
	}


	//3. Execute using the popped parameters
	
	switch(cmd) {

	case 0x00:
        case 0x01: //RESET
	
        }

uint8_t gdc_read_port(UDP7220_GDC *gdc)
{

	if(!gdc) {
	return 0xFF;
	}

	gdc_update_status(gdc);
	return gdc->status_reg;

}




void gdc_modify_pixel_rmw(UDP7220_GDC *gdc, uint32_t ead, int bit_index)
{

   if(!gdc || !gdc->vram_plane || bit_index < 0 || bit_index > 16)
	   return;


   uint32_t byte_addr = ead * 2u;

   uint16_t word = (uint16_t)gdc->vram_plane[byte_addr] | ((uint16_t)gdc->vram_plane[byte_addr+1u] << 8);




}



