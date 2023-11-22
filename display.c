/**
 * display.c
 *  Functions related to displaying on the basic I/O shield
 *  display_string from labben 
*/
#include "display.h"

#define DISPLAY_CHANGE_TO_COMMAND_MODE (PORTFCLR = 0x10)
#define DISPLAY_CHANGE_TO_DATA_MODE (PORTFSET = 0x10)


/* Needs a function that receives and sends one byte of data over SPI to the i/o shield */
/* Follow the pseudocode from the ChipKIT Basic I/O Shield Reference Manual, which uses SPI2 */
void display_init(void) {


}

void displayStartScreen() {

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

}

/* Clear display to imitate a black offline screen */
void displayEndingScreen() {

}

/* quicksleep:  A simple function to create a small delay. Very inefficient use of computing resources,
   but very handy in some special cases.
   Written by Fredrik Lundvall & Axel Isaksson */
void quicksleep(int cyc) {
	int i;
	for(i = cyc; i > 0; i--);
}

uint8_t spi_send_recv(uint8_t data)
{
    while(!(SPI2STAT & 0x08));
    SPI2BUF = data;
    while(!(SPI2STAT & 1));
    return SPI2BUF;
}

/**
 * 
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
 * 
 * Written by Fredrik Lundvall & Axel Isaksson
 * Comments by Chloe Wabingga
*/
void display_string(int line, char *s) {
	int i;
	if(line < 0 || line >= 4)
		return;
	if(!s)
		return;
	
	for(i = 0; i < 16; i++)
		if(*s) {
			textbuffer[line][i] = *s;
			s++;
		} else
			textbuffer[line][i] = ' ';
}

void display_image(int x, const uint8_t *data) {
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
}