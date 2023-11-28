/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 *  Modified by Seerat Yasir, Chloe Wabingga 2023-11-27
*/
#include globalvars.h
#define paddleHeight 8 

<<<<<<< Updated upstream
void multiplayerGame() {
    initGame();
    int pixel1 = 12;
    int pixel2 = 12;

=======
#include "gamelogic.h"

void multiplayerGame(void) {
>>>>>>> Stashed changes
    while(1) {
        // Pointers
	    volatile char* btn1ptr = (volatile char*) &btn1;
 	    volatile char* btn2ptr = (volatile char*) &btn2;
 	    volatile char* btn3ptr = (volatile char*) &btn3;
 	    volatile char* btn4ptr = (volatile char*) &btn4;
 	    //volatile char* sw1ptr = (volatile char*) &sw1;
	    //volatile char* sw4ptr = (volatile char*) &sw4;
	
	    if (btn4ptr = 1) {
	        pixel1 = moveRacket(1, 1, pixel1);
        }
        if (btn3ptr = 1) {
            pixel1 = moveRacket(1, -1, pixel1);
        }
        if (btn2ptr = 1) {
            pixel2 = moveRacket(2, -1, pixel2);
        }
        if (btn1ptr = 1) {
            pixel2 = moveRacket(2, 1, pixel2);
        }
    }
}

<<<<<<< Updated upstream
void singleplayerGame() {
    initGame();
    int pixel = 12; // or 11 --> basically position
=======
void singleplayerGame(void) {
>>>>>>> Stashed changes
	while(1) {	   
 	    volatile char* btn3ptr = (volatile char*) &btn3;
 	    volatile char* btn4ptr = (volatile char*) &btn4;
 	    //volatile char* sw1ptr = (volatile char*) &sw1;
	    //volatile char* sw4ptr = (volatile char*) &sw4;
	
	    if (btn4ptr = 1) {
	        pixel = moveRacket(1, 1, pixel);    // move racket an update pixel
        }
        if (btn3ptr = 1) {
            pixel = moveRacket(1, -1, pixel);
        }
        
        AIpredictNextMove();
    }
}

// -----> x and up as y
// Remove a pixel instead of the whole screen.
// direction is 1 or -1 for up and down
int moveRacket(int racket, int direction, int startingPixel) {
    int newStartingPixel = startingPixel + direction;

    if(newStartingPixel == 25 || newStartingPixel == 0) {  // stops paddle from going out of range
        return startingPixel;
    }

    if(racket == 1) {
        if(direction == 1) {
            display_pixel(1, newStartingPixel);
            remove_pixel(1, newStartingPixel-paddleHeight);
        } else if(direction == -1) {
            remove_pixel(1, startingPixel);
            display_pixel(1, newStartingPixel-paddleHeight);
        }
    } else if(racket == 2) {
        if(direction == 1) {
            display_pixel(128, newStartingPixel);
            remove_pixel(128, newStartingPixel-paddleHeight);
        } else if(direction == -1) {
            remove_pixel(128, startingPixel);
            display_pixel(128, newStartingPixel-paddleHeight);
        }
    }
   return newStartingPixel;
}

void initGame(){
    for (int y = 12; y <= paddleHeight; y++) {  // create paddles
        display_pixel(1, y);
        display_pixel(128, y);
    }

    // add score

    // add ball
}
