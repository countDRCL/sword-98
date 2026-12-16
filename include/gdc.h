
#ifndef GDC_H
#define GDC_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_QUEUE_SIZE 16

typedef struct gdcQueue {

	uint16_t buffer[16];
	int head;
	int tail;
	int count;

} gdcQueue;



typedef struct UDP7220_GDC {


	gdcQueue fifo;
	uint8_t status_reg;
	uint8_t current_cmd;
	uint8_t param_buffer[16];
	uint8_t param_count;
	uint8_t param_index;


	uint32_t dad; //Display Address 18-bit
    uint32_t ead; //Drawing Address 18-bit
	uint8_t ref; //Refresh address 8-bit
	uint8_t zr; //Zoom coefficient
	uint8_t p;  //Pitch (Horizontal Total Words)
	uint8_t dir; //Drawing Direction (0-7) 
    uint8_t mod; //Dot modification mode (0=replace, 1=complement, 2=clear, 3= set)
	uint16_t ptn; //Pattern / Line register
	uint16_t ps; //Pointer
		     
	int16_t dc,d,d1,d2,dm;

	uint16_t vram_plane[256 * 1024]; //256KB 
	bool displayEnabled;


	

} UDP7220_GDC;



//Queue Operations
void gdc_queue_init(gdcQueue *q);
bool gdc_enqueue(gdcQueue *q, uint16_t val);
bool isQEmpty(const gdcQueue *q);
bool isQFull(const gdcQueue *q);
uint16_t gdc_dequeue(gdcQueue *q);

void gdc_update_status(UDP7220_GDC *gdc);
//Computes and updates the status flag bits ( checking if count == 0 for QUEUE EMPTY or count == 16 for QUEUE FULL)

void gdc_init(UDP7220_GDC *gdc, uint8_t vram_buffer);
//Resets all internal registers (DAD, EAD, MOD, PTN, P, etc.), clears the QUEUE, and attaches your VRAM buffer.

uint8_t gdc_read_port(UDP7220_GDC *gdc);  
//Handles reads from Base+2 (Status register flags like QUEUE FULL, QUEUE EMPTY, DATA READY, DRAWING) and Base+0 (Data pops from the QUEUE)

void gdc_write_port(UDP7220_GDC *gdc, uint16_t port_offset, uint8_t value);
//Handles writes to Base+0 (Parameters/Data) and Base+2 (Commands). Pushes data into the QUEUE or triggers command execution.

void gdc_execute_command(UDP7220_GDC *gdc);
//Parses the active command byte (0x00 through 0xFF) and routes it to the correct handler (e.g., SYNC, START, STOP, PITCH, CURS, VECTW, VECTE, WRITE).

uint8_t gdc_get_param_count(uint8_t cmd);
//Returns how many parameter bytes a given command expects before it can execute.

void gdc_modify_pixel_rmw(UDP7220_GDC *gdc, uint32_t ead, int bit_index);
//Executes the 4-clock R/M/W cycle: reads a 16-bit VRAM word, isolates the target bit via the dot address (DAD) and pattern register (PTN), applies the dot modification mode (REPLACE, COMPLEMENT, CLEAR, or SET), and writes the word back.


void gdc_execute_vector_draw(UDP7220_GDC *gdc);
//Implements the integer addition/subtraction error-term evaluation loop (Bresenham-style) to plot lines, rectangles, and arcs at hardware speed without floating-point math.



#endif
