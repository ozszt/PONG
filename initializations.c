/* Initialization of ports, buttons and timers */

#include "globalvars.h"

char btn1, btn2, btn3, btn4, sw1, sw4;

 /*
SW1: pause game, endast enabled under spel. Uses RD8
SW4: Mute/play sound - Always available. Uses RD11
Jobba med interrupts med dessa, alt ta deras värde och använd det

BTN1: select/ player2 up. Uses RF1
BTN2: next option / player2 down. Uses RD5
BTN3: nav left / player1 down. Uses RD6
BTN4: nav right / player1 up. Uses RD7

For Oneplayer BTN1 and BTN2 must be blocked/ not read.
 */   

void portsinit( void )
{
  volatile unsigned int* trise = (volatile unsigned int*) 0xbf886100; // For LEDS
  *trise &= 0xFF00; 
  
  PORTF &= 0b10; // BTN1 is common for both modes and uses Port F bit 1, bit starts at 0?
  // For now, we are initializing all buttons. To be changed later, see oneplayer init and multiplayer init
  PORTD &= 0b100111100000; // Set switches and BTN 2 here and then AND it in multiplayer mode?
  
  btn1 = (PORTF >> 1) & 0b1;
  btn2 = (PORTD >> 5) & 0b1;
  btn3 = (PORTD >> 6) & 0b1;
  btn4 = (PORTD >> 7) & 0b1;
  sw1 = (PORTD >> 8) & 0b1;
  sw4 = (PORTD >> 11) & 0b1; // Read bit 12 of PORTD
  
  interuptinit(); // For pause game
}



/*
void oneplayerInit() {
  PORTD &= 0b100100100000
}
*/
 
/*
void multiplayerInit () {
  PORTD &= 0b100111100000;
}
*/
