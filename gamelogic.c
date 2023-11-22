/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 * 
*/

void playgame() {
  while(1)
  // Pointers
	 volatile char* btn1ptr = (volatile char*) &btn1;
 	 volatile char* btn2ptr = (volatile char*) &btn2;
 	 volatile char* btn3ptr = (volatile char*) &btn3;
 	 volatile char* btn4ptr = (volatile char*) &btn4;
 	 volatile char* sw1ptr = (volatile char*) &sw1;
	 volatile char* sw4ptr = (volatile char*) &sw4;
}
