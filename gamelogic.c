/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 *  Author: Seerat Yasir 
 *  Modified by: Chloe Wabingga 
 *  Last updated: 2023-12-01
*/
#include <stdlib.h>
#include "globalvars.h"
#include "gamelogic.h"

/* Difficulty and speed. May be changed */
#define EASY_SPEED 8
#define MEDIUM_SPEED 5
#define HARD_SPEED 2

// Should a player score each time they hit the ball, or each time their opponent misses?
// Should then the game be timed? Or max score? 

// Called from menu.c
void playGame(int gameMode, int difficulty) {
    if(difficulty == 0) {   // Easy
        speed = 10;
    } else if(difficulty == 1) {    // Medium
        speed = 6;
    } else if(difficulty == 0) {    // Hard
        speed = 3;
    }

    if (gameMode == 0) {
        singleplayergame(speed);
    } else if (gameMode == 1) {
        multiplayergame(speed);
    }

    
}

void init_game(){
    display_clear();
    // Players
    strcpy(&player1.name,"");
    player1.score = 0;
    strcpy(&player2.name,"");
    player2.score = 0;
    strcpy(&winner.name,"");
    winner.score = 0;
    
    // Racket starting values
    racket1_X = 1;
    racket1_Y = (32-RACKET_HEIGHT)/2;
    racket2_X = 127;
    racket2_Y = (32-RACKET_HEIGHT)/2;

    // Ball starting values - zero indexed
    ball_X = 64;
    ball_Y = 16;
    speed_X = 1;
    speed_Y = 0; // Ball goes straight in the beginning

    display_vertical(racket1_Y, racket1_Y + RACKET_HEIGHT, racket1_X);
    display_vertical(racket2_Y, racket2_Y + RACKET_HEIGHT, racket2_X);
    display_ball(ball_X, ball_Y);

    update_scoreboard();
}
/* 
 * Function to display a countdown 
 */
void count_down() {
    display_clear();
    display_string(62, 14, "3");
    delay(200);
    display_clear();
    display_string(62, 14, "2");
    delay(200);
    display_clear();
    display_string(62, 14, "1");
    delay(200);
    display_clear();
    display_string(58, 14, "GO!");
    delay(200);
    display_clear();
}

/*
Function for a multiplayer game. 
*/
void multiplayergame(int speed) {
    int playerwinner = 0;
    init_game();

    while(playerwinner == 0) {
        //update_scoreboard();
        playerwinner = ball_move();    // Returns 0 if ball is still in game
        /* Player 1*/
	    if (btn4() == 1) {
	        move_racket(1, 1);
        }
        if (btn3() == 1) {
            move_racket(1, -1);
        }
        /* Player 2*/
        if (btn2() == 1) {
            move_racket(2, 1);
        }
        if (btn1() == 1) {
            move_racket(2, -1);
        }
        delay(speed);
    }


    // Because each player gets 1 point each hit. May be changed if scoring is done in other ways.
    int highestScore = max(player1.score, player2.score); 
    winner.score = highestScore;
    endGameMultiplayer(playerwinner, highestScore);
}   

void singleplayergame(int speed) {
    int playerwinner = 0;
    init_game();
    // TODO: DECLARE PLAYER 2 AS AI

    while(playerwinner == 0) {
        update_scoreboard();
        playerwinner = ball_move();    // Returns 0 if ball is still in game
        /* Player 1*/
        if (btn4() == 1) {
            move_racket(1, 1);
        }
        if (btn3() == 1) {
            move_racket(1, -1);
        }
        
        if (ball_X % speed == 0) { // Moves in a specific frequence
            ai_move();
        }
      
        delay(speed);   // delay(speed); Där speed = 8 ger easy, speed = 5 medium och speed = 2 hard
    }     
  
    int highestScore = max(player1.score, player2.score); 
    winner.score = highestScore;
    //endGameSingleplayer(playerwinner, highestScore);
    
} 

/* 
 * AI movement. Is called less or more frequently depending on the difficulty of the game,
 * and moves up if the balls location is over the racket and down if the ball is lower.
 * Remains it's position if the ball is on eye-level to the racket.   
 */
void ai_move(void) {
    if (ball_Y < racket1_Y) {
        move_racket(2, 1);
    } else if (ball_Y + 1 > racket1_Y + RACKET_HEIGHT) { // bottom of the ball is lower than racket
        move_racket(2, -1);
    } // else remain position
}

/* Moves racket one pixel in desired direction */
void move_racket(int racket, int direction) {
    //delay(10);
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
            display_clear_pixel(x, full_racket);
            display_vertical(y - 1, full_racket - 1, x);
        }

        /* Right racket*/
        if (racket == 2 && racket2_Y > 1)
        {
            x = racket2_X;
            y = racket2_Y;
            full_racket = racket2_Y + RACKET_HEIGHT;
            racket2_Y--;
            display_clear_pixel(x, full_racket);
            display_vertical(y - 1, full_racket - 1, x);
        }
    }

    /* Move racket down by one pixel */
    if (direction == -1 )
    {
        if (racket == 1 && racket1_Y + RACKET_HEIGHT < 32)
        {
            x = racket1_X;
            y = racket1_Y;
            full_racket = racket1_Y + RACKET_HEIGHT;
            racket1_Y++;
            display_clear_pixel(x, y);
            display_vertical(y + 1, full_racket + 1, x);
        }
        /* Right racket*/
        if (racket == 2 && racket2_Y + RACKET_HEIGHT < 32)
        {
            x = racket2_X;
            y = racket2_Y;
            full_racket = racket2_Y + RACKET_HEIGHT;
            racket2_Y++;
            display_clear_pixel(x, y);
            display_vertical(y + 1, full_racket + 1, x);
        }
    }   
}

/* 
 * A heavy function which not only moves the ball, but also 
 * ends the game if the ball misses a paddle, as well as 
 * increments score if it hits.
 */
int ball_move(void) {
    /* If a paddle is hit, increment speed with 1,5 in positive or negative x-direction */  
    /* ball hits left racket */
    
    clear_ball(ball_X, ball_Y);
    float angle;

    if (ball_X == 3) {   
        if (check_if_pixel_is_lit(1, ball_Y) == 1 || check_if_pixel_is_lit(1, ball_Y + 1) == 1) { 
            angle = speedYUpdate(1);
            speed_X *= -1.5;
            speed_Y = ceil(angle) + 1;
            player1.score++;
            update_scoreboard();
        } else { 
            /* player 1 misses ball and player 2/ AI wins */
            return 2; 
        } 
    } 
    /* Ball hits right racket */
    else if (ball_X == 125) { 
        if (check_if_pixel_is_lit(127, ball_Y) == 1 || check_if_pixel_is_lit(127, ball_Y + 1) == 1) {  
            angle = speedYUpdate(2);
            speed_X *= -1.5;
            speed_Y = ceil(angle) + 1;
            player2.score++;
            update_scoreboard();
        } else {    
            /* player 2 misses ball and player 1 wins */
            return 1; 
        }
    }

    /* Ball hits upper or lower wall - it will bounce/mirror movement */
    if (ball_Y <= 1 || ball_Y >= 32) { 
        speed_Y = -(speed_Y);
        //speed_Y *= -1;
    }

    if (count > 0)
    {
        count--;
    }
    /* New ball coordinates */    
    ball_X += speed_X;

    if ((count % 3) == 0)
    {
        ball_Y += speed_Y;
    } 
    display_ball(ball_X, ball_Y);
    return 0;
}

/**
 *   Updates ball_Y speed/direction based on how far from the center of the paddle the ball hits.
 *   The further away, the the more extreme the angle */
float speedYUpdate(int racket) {
    count  = 128;
    float racketY;
    if (racket == 1)
    {
        racketY = racket1_Y;
    } else {
        racketY = racket2_Y;
    }
    
    /* Calculate how far from the center*/
    float centerOffset = (racketY + (float)(RACKET_HEIGHT/2)) - ball_Y;
    /* Normalize */
    float normalizedOffset = centerOffset/(float)(RACKET_HEIGHT/2);
    /* Bounce angle*/
    float trajectoryAngle = normalizedOffset * MAXTRAJECTORYANGLE;

    if (trajectoryAngle < 0)
    {
        return -trajectoryAngle;
    }
    
    return trajectoryAngle;
}


void update_scoreboard() {
    clear_scoreboard();
    char scoreboard[3];
    sprintf(scoreboard, "%d:%d", player1.score, player2.score);
    /* make sure that : is always in the middle of the screen */
    if(player1.score < 10) {
        display_string(62, 1, scoreboard);
    } else {
        display_string(58, 1, scoreboard);
    }
}

/* Math helper functions */
int max(int a, int b) {
    if(a >= b) {
        return a;
    } else if (a < b) {
        return b;
    }
}
