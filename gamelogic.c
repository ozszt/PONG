/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 *  Author: Seerat Yasir 
 *  Modified by: Chloe Wabingga 
 *  Last updated: 2023-11-27
*/
#include globalvars.h
#include gamelogic.h
#define paddleHeight 8 

// Should a player score each time they hit the ball, or each time their opponent misses?
// Should then the game be timed? Or max score? 

/*
Function for a multiplayer game. 
*/
void multiplayerGame(void) {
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
}

void singleplayerGame(void) {
    initGame();
    int pixel = 12; // or 11 --> basically position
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
            display_clear_pixel(1, newStartingPixel-paddleHeight);
        } else if(direction == -1) {
            remove_pixel(1, startingPixel);
            display_clear_pixel(1, newStartingPixel-paddleHeight);
        }
    } else if(racket == 2) {
        if(direction == 1) {
            display_pixel(127, newStartingPixel);
            remove_pixel(127, newStartingPixel-paddleHeight);
        } else if(direction == -1) {
            remove_pixel(127, startingPixel);
            display_pixel(127, newStartingPixel-paddleHeight);
        }
    }
   return newStartingPixel;
}

void initGame(void){

    // create paddles
    display_line(12, 20, 1);
    display_line(12, 20, 127);

    // add score
    display_string(63, 30, "0:0");

    // add ball
}

void updateScore(int player1score, int player2score) {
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


