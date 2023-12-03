/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 *  Author: Seerat Yasir 
 *  Modified by: Chloe Wabingga 
 *  Last updated: 2023-12-01
*/
#include "globalvars.h"
#include "gamelogic.h"


// Should a player score each time they hit the ball, or each time their opponent misses?
// Should then the game be timed? Or max score? 

/*
Function for a multiplayer game. 
*/
void multiplayergame(void) {
    init_game();
    int player1score = 0;
    int player2score = 0;
    int endGame = 0;

    while(endGame == 0) {
        
        /* Player 1*/
	    if (btn4() == 1) {
	        move_racket(1, 1);
            quicksleep(190000);
        }
        if (btn3() == 1) {
            move_racket(1, -1);
            quicksleep(190000);
        }

        /* Player 2*/
        if (btn2() == 1) {
            move_racket(2, 1);
            quicksleep(190000);
        }
        if (btn1() == 1) {
            move_racket(2, -1);
            quicksleep(190000); 
        }

        /* // Check if ball has hit a racket
        if(check_if_pixel_is_lit(ballxdirection, 127) == 1 && ballxdirection är inom 180 till 360 grader) {
            player2score++;
            updateScore(player1score, player2score);
        } else if(check_if_pixel_is_lit(ballxdirection, 1) == 1 && ballxdirection är inom 0 till 180 grader) {
            player1score++;
            updateScore(player1score, player2score);
        } else if(check_if_pixel_is_lit(ballxdirection, 127) == 0 && ballxdirection är inom 180 till 360 grader || 
        check_if_pixel_is_lit(ballxdirection, 1) == 0 && ballxdirection är inom 0 till 180 grader) {
            endGame = 1;    // end game if ball passes a racket
        }   */
    }
} 
 

void singleplayergame(void) {
    init_game();
    //int pixel = 12; // or 11 --> basically position
	while(1) {	   
	    if (btn4() == 1) {
	        move_racket(1,1);    // move racket an update pixel
            quicksleep(190000);
        }
        if (btn3() == 1) {
            move_racket(1, -1);
            quicksleep(190000);
        }
        
       // AIpredictNextMove();
    }
} 

// -----> x and up as y
// direction is 1 or -1 for up and down
void move_racket(int racket, int direction) {
    int x, y, full_racket;

    /* Move racket up by one pixel*/
    if (direction == 1)
    {
        /* Left racket */
        if (racket == 1 && racket1_Y > 1 )
        {
            x = racket1_X;
            y = racket1_Y;
            full_racket = racket1_Y + RACKET_HEIGHT;
            racket1_Y--;
        }

        /* Right racket*/
        else if (racket == 2 && racket2_Y > 1)
        {
            x = racket2_X;
            y = racket2_Y;
            full_racket = racket2_Y + RACKET_HEIGHT;
            racket2_Y--;
        }

        display_clear_pixel(x, full_racket);
        display_vertical(y - 1, full_racket - 1, x);
        display_update();
    }
    
    /* Move racket down by one pixel */
    if (direction == -1 )
    {
        if (racket == 1)
        {
            x = racket1_X;
            y = racket1_Y;
            full_racket = racket1_Y + RACKET_HEIGHT;
            racket1_Y++;
        }
        /* Right racket*/
        else if (racket == 2)
        {
            x = racket2_X;
            y = racket2_Y;
            full_racket = racket2_Y + RACKET_HEIGHT;
            racket2_Y++;
        }

        if (y + RACKET_HEIGHT < 32)
        {
            display_clear_pixel(x, y);
            display_vertical(y + 1, full_racket + 1, x);
            display_update();
        }   
    }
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

    //Too big on the screen
    //display_string(63, 30, "0:0");

    // Display a countdown to start before displaying ball?

    display_ball(64,16);
    ball_start();

    // ball starting speed

    display_update();
}

int ball_move(void) {
    int x, y, speed_x, speed_y;

    /* If a paddle is hit, increment speed with 1,5 in positive or negative x-direction */  

    /* ball hits left racket */
    if (x == 2) {   
        if (check_if_pixel_is_lit(1, y) == 1) { 
            speed_x *= 1.5;
            // Y direction is constant if the middle of the racket is hit?
            if (racket_pixel(1, y) == 3 || racket_pixel(1, y) == 4) {   // borde vara else
                speed_y = speed_y;
            }
        } else { 
            /* player 1 misses ball and player 2/ AI wins */
            return 2; 
        } 
    } 
    /* ball hits right racket */
    if (x == 126) { 
        if (check_if_pixel_is_lit(127, y) == 1) {
            speed_x *= -1.5;
        } else {    
            /* player 2 misses ball and player 1 wins */
            return 1; 
        }
    }

    /* Ball hits upper or lower wall */
    if (y == 1 || y == 31) { 
        speed_y *= -1;
    }

    /* New ball coordinates */    
    x += speed_x;
    y += speed_y;

    display_ball(x,y);
}

/* 
* Function to get what position of the racket a ball hits. 
* Returns the position as an int
* Note: Position is zero indexed, so the edges of the rackets are 
* 0 and 7 (if racket size is 8).
*/
int racket_pixel(int racket, int y_ball) {  
    if(racket == 1) {
        for(int pixel = racket1_Y; pixel <= racket1_Y + RACKET_HEIGHT; pixel++) {
            if (pixel == y_ball) {
                return pixel-racket1_Y; // Thus we get what pixel on the racket the ball hits
            }
        }
    } else if(racket == 2) {
        for(int pixel = racket2_Y; pixel <= racket2_Y + RACKET_HEIGHT; pixel++) {
            if (pixel == y_ball) {
                return pixel-racket2_Y; 
            }
        }
    } 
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

/* Helper methods, taken from */
