#include <stdint.h> 
#include <pic32mx.h>

/**
 * Should include initialization of buttons, clocks, timers etc....
 * Start up display....
*/

int main(void) {
    /* Following template from mipslabmain.c in lab 1 to set the peripheral 
      bus clock to the same frequency as the sysclock. That means 80 MHz, when the microcontroller
	is running at 80 MHz.
	*/
	SYSKEY = 0xAA996655;  /* Unlock OSCCON, step 1 */   // Oscillator Control Register, kontrollerar clock source switching och tillåter monitoring av clock sources.
	SYSKEY = 0x556699AA;  /* Unlock OSCCON, step 2 */
	while(OSCCON & (1 << 21)); /* Wait until PBDIV ready */
	OSCCONCLR = 0x180000; /* clear PBDIV bit <0,1> */
	while(OSCCON & (1 << 21));  /* Wait until PBDIV ready */
	SYSKEY = 0x0;  /* Lock OSCCON */
	
	/* Set up output pins */
	AD1PCFG = 0xFFFF;  // sets pins as analogue? 
	ODCE = 0x0;        
	TRISECLR = 0xFF;
	PORTE = 0x0;
	
	/* Output pins for display signals */
	PORTF = 0xFFFF;
	PORTG = (1 << 9);
	ODCF = 0x0;
	ODCG = 0x0;
	TRISFCLR = 0x70;
	TRISGCLR = 0x200;
	
	/* Set up input pins */
	TRISDSET = (1 << 8);
	TRISFSET = (1 << 1);

 /*
SW1: pause game, endast enabled under spel
SW4: Mute/play sound - Always available
Jobba med interrupts med dessa, alt ta deras värde och använd det

BTN1: select/ player2 up 
BTN2: next option / player2 down
BTN3: nav left / player1 down 
BTN4: nav right / player1 up
 */   

	/* Set up SPI as master */
	SPI2CON = 0;
	SPI2BRG = 4;
	/* SPI2STAT bit SPIROV = 0; */
	SPI2STATCLR = 0x40;
	/* SPI2CON bit CKP = 1; */
    SPI2CONSET = 0x40;
	/* SPI2CON bit MSTEN = 1; */
	SPI2CONSET = 0x20;
	/* SPI2CON bit ON = 1; */
	SPI2CONSET = 0x8000;
	
	display_init();
	display_string(0, "KTH/ICT lab");
	display_string(1, "in Computer");
	display_string(2, "Engineering");
	display_string(3, "Welcome!");
	display_update();
	
	display_image(96, icon);
	
	labinit(); /* Do any lab-specific initialization */

	while( 1 )
	{
	  labwork(); /* Do lab-specific things again and again */
	}
	return 0;
}
