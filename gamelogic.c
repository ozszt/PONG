/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 * 
*/

void multiplayerGame() {
    while(1) {
        // Pointers
	    volatile char* btn1ptr = (volatile char*) &btn1;
 	    volatile char* btn2ptr = (volatile char*) &btn2;
 	    volatile char* btn3ptr = (volatile char*) &btn3;
 	    volatile char* btn4ptr = (volatile char*) &btn4;
 	    //volatile char* sw1ptr = (volatile char*) &sw1;
	    //volatile char* sw4ptr = (volatile char*) &sw4;
	
	if (btn4ptr = 1) {
	    moveRacket(1, up);
        }
        if (btn3ptr = 1) {
            moveRacket(1, down);
        }
        if (btn2ptr = 1) {
            moveRacket(2, down);
        }
        if (btn1ptr = 1) {
            moveRacket(3, up)
        }
    }
}

void singleplayerGame() {
	while(1) {	   
 	    volatile char* btn3ptr = (volatile char*) &btn3;
 	    volatile char* btn4ptr = (volatile char*) &btn4;
 	    //volatile char* sw1ptr = (volatile char*) &sw1;
	    //volatile char* sw4ptr = (volatile char*) &sw4;
	
	if (btn4ptr = 1) {
	    moveRacket(1, up);
        }
        if (btn3ptr = 1) {
            moveRacket(1, down);
        }
        
        AIpredictNextMove();
    }
}

moveRacket(int racket, char direction) {
    /*
    light up one pixel over/under racket and remove one on the opposite side.
    */
}
