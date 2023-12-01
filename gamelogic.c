/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 *  Author: Seerat Yasir 
 *  Modified by: Chloe Wabingga 
 *  Last updated: 2023-11-27
*/
#include "globalvars.h"
#include "gamelogic.h"


// Should a player score each time they hit the ball, or each time their opponent misses?
// Should then the game be timed? Or max score? 

/*
Function for a multiplayer game. 
*/
/* void multiplayerGame(void) {
    initGame();
    int pixel1 = 12;
    int pixel2 = 12;
    int player1score = 0;
    int player2score = 0;
    int endGame = 0;

    while(endGame == 0) {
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

        // Check if ball has hit a racket
        if(check_if_pixel_is_lit(ballxdirection, 127) == 1 && ballxdirection är inom 180 till 360 grader) {
            player2score++;
            updateScore(player1score, player2score);
        } else if(check_if_pixel_is_lit(ballxdirection, 1) == 1 && ballxdirection är inom 0 till 180 grader) {
            player1score++;
            updateScore(player1score, player2score);
        } else if(check_if_pixel_is_lit(ballxdirection, 127) == 0 && ballxdirection är inom 180 till 360 grader || 
        check_if_pixel_is_lit(ballxdirection, 1) == 0 && ballxdirection är inom 0 till 180 grader) {
            endGame = 1;    // end game if ball passes a racket
        } 
    }
} */


void singleplayerGame(void) {
    init_game();
    //int pixel = 12; // or 11 --> basically position
	while(1) {	   
	    if (btn4() == 1) {
	        moveRacket(1, 1);    // move racket an update pixel
            quicksleep(190000);
        }
        /* if (btn3() == 1) {
            moveRacket(1, -1, pixel);
        } */
        
       // AIpredictNextMove();
    }
} 

// -----> x and up as y
// Remove a pixel instead of the whole screen.
// direction is 1 or -1 for up and down
int moveRacket(int racket, int direction) {
    int newStartingPixel =  direction;

    if(newStartingPixel == 25 || newStartingPixel == 0) {  // stops racket from going out of range
        return;
    }

    /* Player 1 */
    if(racket == 1) {
        /* Go up*/
        if(direction == 1) {
            racket1_up();
/* 
            display_pixel(1, newStartingPixel);
            display_clear_pixel(1, newStartingPixel-RACKET_HEIGHT);
            display_update(); */
        } 
        /* Go down */
        else if(direction == -1) {
            
           // display_clear_pixel(1, startingPixel);
            display_clear_pixel(1, newStartingPixel-RACKET_HEIGHT);
            display_update();
        }
    } 
    
    /* Player 2 */
    else if(racket == 2) {
        if(direction == 1) {
            display_pixel(127, newStartingPixel);
            display_clear_pixel(127, newStartingPixel-RACKET_HEIGHT);
            display_update();
        } else if(direction == -1) {
            //display_clear_pixel(127, startingPixel);
            display_pixel(127, newStartingPixel-RACKET_HEIGHT);
            display_update();
        }
    }
   return newStartingPixel;
} 

void racket1_up(void){
    display_clear_pixel(racket1_X, racket1_Y + RACKET_HEIGHT);
    racket1_Y--;
    display_vertical(racket1_Y, racket1_Y + RACKET_HEIGHT, racket1_X);
    display_update();
}

void init_game(void){
    display_clear();
    
    // Racket starting values
    racket1_X = 1;
    racket1_Y = 11;
    racket2_X = 127;
    racket2_Y = 11;

    display_vertical(racket1_Y, racket1_Y + RACKET_HEIGHT, racket1_X);
    display_vertical(racket2_Y, racket2_Y + RACKET_HEIGHT, racket2_X);

    // Too big on the screen
    //display_string(63, 30, "0:0");

    // add ball

    display_update();
}

/* void updateScore(int player1score, int player2score) {
    char scoreboard[3];
    sprintf(scoreboard, "%d:%d", player1score, player2score);
    
    // make sure that : is always in the middle of the screen
    if(player1score < 10) {
        display_string(63, 30, scoreboard);
    } else {
        display_string(62, 30, scoreboard);
    }
    
    display_update();
}

  */
