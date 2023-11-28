/**
 * display.c
 *  Functions related to displaying on the basic I/O shield.
 *  Includes original code by Fredrik Lundeval and Axel Isaksson, see file COPYING
*/
#include "display.h"
#include <math.h>

#define DISPLAY_CHANGE_TO_COMMAND_MODE (PORTFCLR = 0x10)
#define DISPLAY_CHANGE_TO_DATA_MODE (PORTFSET = 0x10)

/* 128 bytes x 4 pages */
static uint8_t screenArray[128][4];


/* Needs a function that receives and sends one byte of data over SPI to the i/o shield */
/* Follow the pseudocode from the ChipKIT Basic I/O Shield Reference Manual, which uses SPI2 */
/*void display_init(void) {


}*/

/* void displayStartScreen() {

    loop = 1;
    // Volatile pointer to player mode and difficulty. Following are defaults
    gameMode = twoPlayer; 
    difficulty = easy;

    while(loop = 1) { // ensures that the buttons have a specific usage
        // Display options play, mode, highscores and exit. 
        // Om tid: display eventual moving backround
        // If sound is on: music sign on the upper right. If not: cross over sound

        // Navigate to right option (BTN4 increments count with 1, BTN3 with 1, count mod 3 gives option as 1, 2, 3 or 4 and is counted when select (BTN1) is pushed.  

        // Inputs: SW4, all BTNs
        // Output: LEDs flashing

        if (option = 1) { 
            playGame(gameMode, difficulty);
        }
        if (option = 2) { 
            gameModes();
        }
        if (option = 3) { 
            highScores();
        }
        if (option = 4) {
            loop = 0;
        }   
    }
}

void displayMainscreen(){

}*/

/* Clear display to imitate a black offline screen */
/*void displayEndingScreen() {

}*/

/**
 * display_pixel
 * BUG: can only go up to y = 31, x = 127
*/
void display_pixel(int x1,int y1){
	/* Check if valid coordinates */
    if(x1 <= 0 || x1 >= 128 || y1 <= 0 || y1 >= 32)
        return;
	
	/* (1,1) is first row and first column, take 1 from x and y due to zero-indexing*/
	int x = x1 - 1;
	int y = y1 - 1;

	/* Setting the byte in the correct row page-wise is aided by the remainder of y % 8 */
	/* Example: y = 18 is the second row in page 3. (18 - 1) % 8 = 1. We need to shift the enable bit 1 spot to the left. */
	int bit_offset = y % 8;                 

	/* Get page number */
    int page  = y / 8; 

    /* Enable the correct bit in the array */
    screenArray[x][page] |= 0x1 << bit_offset;

}

void display_clear_pixel(int x1, int y1){
	/* Check if valid coordinates */
    if(x1 <= 0 || x1 >= 128 || y1 <= 0 || y1 >= 32)
        return;
	
	/* (1,1) is first row and first column, take 1 from x and y due to zero-indexing*/
	int x = x1 - 1;
	int y = y1 - 1;

	/* Setting the byte in the correct row page-wise is aided by the remainder of y % 8 */
	/* Example: y = 18 is the second row in page 3. (18 - 1) % 8 = 1. We need to shift the enable bit 1 spot to the left. */
	int bit_offset = y % 8;                 

	/* Get page number */
    int page  = y / 8; 

    /* Enable the correct bit in the array */
    screenArray[x][page] &= 0x0 << bit_offset;
}


/* quicksleep:  A simple function to create a small delay. Very inefficient use of computing resources,
   but very handy in some special cases.
   Written by Fredrik Lundvall & Axel Isaksson */
void quicksleep(int cyc) {
	int i;
	for(i = cyc; i > 0; i--);
}


/**
 * Initialize the display
 * Written by Fredrik Lundvall & Axel Isaksson
 * Comments by Chloe Wabingga
*/
void display_init(void) {
    DISPLAY_CHANGE_TO_COMMAND_MODE;
	quicksleep(10);
	DISPLAY_ACTIVATE_VDD;
	quicksleep(1000000);
	
	spi_send_recv(0xAE);
	DISPLAY_ACTIVATE_RESET;
	quicksleep(10);
	DISPLAY_DO_NOT_RESET;
	quicksleep(10);
	
	spi_send_recv(0x8D);
	spi_send_recv(0x14);
	
	spi_send_recv(0xD9);
	spi_send_recv(0xF1);
	
	DISPLAY_ACTIVATE_VBAT;
	quicksleep(10000000);
	
	spi_send_recv(0xA1);
	spi_send_recv(0xC8);
	
	spi_send_recv(0xDA);
	spi_send_recv(0x20);
	
	spi_send_recv(0xAF);
}

/**
 *  spi_send_recv
 *  Sending and receiving to SPI (?)
 * Written by Fredrik Lundeval & Axel Isaksson
*/
uint8_t spi_send_recv(uint8_t data)
{
    while(!(SPI2STAT & 0x08));
    SPI2BUF = data;
    while(!(SPI2STAT & 1));
    return SPI2BUF; // make void?
}

/**
 * Display a line of string *s, 
 * Original code by Fredrik Lundvall & Axel Isaksson
 * Modified by Chloe Wabingga
*/
void display_string(int x, int y, char *s) {
	/* x: beginning of string */
	int i, chara, col, c, row, pixel;

	/* Empty string */
	if(!s)
		return;
	
	/* Put strings to the textbuffer array*/
	for(i = 0; i < 16; i++)
		if(*s) {
			textbuffer[i] = *s;
			s++;
		} else
			textbuffer[i] = ' ';

	/* Put string in screen array. Up to 16 characters per line. */
	for (chara = 0; chara < 16; chara++)
	{
		/* Currect character to display */
		c = textbuffer[chara];
		
		/* Each character displayed by an 8x8 pixel */
		for(col = 0; col < 8; col++) {

			/* Get the pixel-data on the column */
			pixel = font[c * 8 + col];

			for (row = 0; row < 8; row++)
			{
				/* Check if any pixels are to be set */
				if ((pixel >> row) & 0x1)
				{
					display_pixel(x+8*chara+col,y+row);
				}
			}
		}	
	}
	
}
	


/**
 * 
 * Written by Fredrik Lundvall & Axel Isaksson
 * Comments by Chloe Wabingga
*/
/* void display_image(int x, const uint8_t *data) {
	int i, j;
	
	for(i = 0; i < 4; i++) {
		DISPLAY_CHANGE_TO_COMMAND_MODE;

		spi_send_recv(0x22);
		spi_send_recv(i);
		
		spi_send_recv(x & 0xF);
		spi_send_recv(0x10 | ((x >> 4) & 0xF));
		
		DISPLAY_CHANGE_TO_DATA_MODE;
		
		for(j = 0; j < 32; j++)
			spi_send_recv(~data[i*32 + j]);
	}
} */

/* Interrupt Service Routine */
void user_isr( void )
{
  return;
}

/**
 * Code by Chloe Wabingga
*/
void display_clear(void) {
	int page, column;
	
	for (page = 0; page < 4; page++)
	{
		for (column = 0; column < 128; column++) {
			screenArray[column][page] = 0;
		}
	}
}

/**
 * 1 if pixel, 2 if string
 * Original code by Fredrik Lundvall & Axel Isaksson
 * Modified by Chloe Wabingga
*/
void display_update(void) {
	int curPage, curColumn, k, j, c;
	int byte;

	/* Iterate over the pages, column by column. Based on the pseudocode from the reference manual */
	for(curPage = 0; curPage < 4; curPage++) {
		DISPLAY_CHANGE_TO_COMMAND_MODE;

		/* Set the page address*/
		spi_send_recv(0x22);
		spi_send_recv(curPage);
		
		/* Start at the left column*/
		spi_send_recv(0x0);
		spi_send_recv(0x10);
		
		DISPLAY_CHANGE_TO_DATA_MODE;
		
		
		/* Send byte to SPI */
		for(curColumn = 0; curColumn < 128; curColumn++) {
			byte = screenArray[curColumn][curPage];
			spi_send_recv(byte);
		} 	

	}	
}


/**
 * Converts a number to hexadecimal ASCII digits
 * Written by Fredrik Lundeval & Axel Isaksson
*/
void num32asc( char * s, int n ) 
{
  int i;
  for( i = 28; i >= 0; i -= 4 )
    *s++ = "0123456789ABCDEF"[ (n >> i) & 15 ];
}		