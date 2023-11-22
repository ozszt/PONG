/* Initialization of ports, buttons and timers */
/*
BTN1 --> RF1, Port F bit 1
BTN2 --> RD5
BTN3 --> RD6
BTN4 --> RD7
SW1 --> RD8
SW4 --> RD11

For Oneplayer BTN1 and BTN2 must be blocked/ not read.
*/

void labinit( void )
{
  volatile unsigned int* trise = (volatile unsigned int*) 0xbf886100; // For LEDS
  *trise &= 0xFF00; 
  
  PORTF &= 0b10; // BTN1 is common for both modes and uses Port F bit 1, bit starts at 0?
  // For now, we are initializing all buttons. To be changed later, see oneplayer init and multiplayer init
  PORTD &= 0b100111100000; // Set switches and BTN 2 here and then AND it in multiplayer mode?
  
  char btn1 = (PORTF >> 1) & 0b1;
  char btn2 = (PORTD >> 5) & 0b1;
  char btn3 = (PORTD >> 6) & 0b1;
  char btn4 = (PORTD >> 7) & 0b1;
  char sw1 = (PORTD >> 8) & 0b1;
  char sw4 = (PORTD >> 11) & 0b1; // Read bit 12 of PORTD

  // Pointers
  volatile char* btn1ptr = (volatile char*) &btn1;
  volatile char* btn2ptr = (volatile char*) &btn2;
  volatile char* btn3ptr = (volatile char*) &btn3;
  volatile char* btn4ptr = (volatile char*) &btn4;
  volatile char* sw1ptr = (volatile char*) &sw1;
  volatile char* sw4ptr = (volatile char*) &sw4;
    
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
