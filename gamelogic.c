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

// Difficulty: 0 = easy, 1 = medium, 2 = hard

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
    racket1_Y = 11;
    racket2_X = 127;
    racket2_Y = 11;

    // Ball starting values - zero indexed
    ball_X = 64;
    ball_Y = 16;
    speed_X = 1;
    speed_Y = 0; // Ball goes straight in the beginning

    display_vertical(racket1_Y, racket1_Y + RACKET_HEIGHT, racket1_X);
    display_vertical(racket2_Y, racket2_Y + RACKET_HEIGHT, racket2_X);
    display_ball(ball_X, ball_Y);

    updateScore();

    // Countdown before starting?
}

/*
Function for a multiplayer game. 
*/
void multiplayergame(int speed) {
    int playerwinner = 0;
    init_game();

    while(playerwinner == 0) {
        playerwinner= ball_move();    // Returns 0 if ball is still in game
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
    display_clear();
    endGameMultiplayer(playerwinner, highestScore);
}   

void singleplayergame(int speed) {
    init_game();
    // TODO: DECLARE PLAYER 2 AS AI

	while(1) {	   
	    if (btn4() == 1) {
	        move_racket(1, 1);    // move racket and update pixel
        }
        if (btn3() == 1) {
            move_racket(1, -1);
        }
        
        
       // AIpredictNextMove();
    }

    // AI difficulty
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
    //delay(40);
    clear_ball(ball_X, ball_Y);
    if (ball_X == 3) {   
        if (check_if_pixel_is_lit(1, ball_Y) == 1) { 
            speed_X *= -1.5;
            speed_Y = speedYUpdate(1);
            player1.score++;
            updateScore();
        } else { 
            /* player 1 misses ball and player 2/ AI wins */
            return 2; 
        } 
    } 
    /* ball hits right racket */
    if (ball_X == 125) { 
        if (check_if_pixel_is_lit(127, ball_Y) == 1) {
            speed_X *= -1.5;
            speed_Y = speedYUpdate(2);
            player2.score++;
            updateScore();
        } else {    
            /* player 2 misses ball and player 1 wins */
            return 1; 
        }
    }

    /* Ball hits upper or lower wall - it will bounce/mirror movement */
    if (ball_Y <= 1 || ball_Y >= 32) { 
        speed_Y *= -1;
    }

    /* New ball coordinates */    
    ball_X += speed_X;
    ball_Y += speed_Y;

    display_ball(ball_X, ball_Y);
    return 0;
}

/* Updates ball_Y speed/ direction */
float speedYUpdate(int racket) {
    float hittingPosition; // Number 0 to 1 representing the hitting position of the ball on the racket
    /* if (racket == 1) {
        hittingPosition = ball_Y - racket1_Y / (float)(RACKET_HEIGHT - 1);
    } else if (racket == 2) {
        hittingPosition = ball_Y - racket2_Y / (float)(RACKET_HEIGHT - 1);
    }
     */
    float reflectionFactor = 1.0 + hittingPosition * 0.5;
    float trajectoryAngle = atan2(speed_Y, speed_X);
    float modifiedAngle = trajectoryAngle * reflectionFactor;

    // Update speed_Y based on the modified angle
    return (int) sin(modifiedAngle);
}

// Kolla om den funkar nu. Om inte kanske vi måste skapa en funktion som hanterar att displaya ints 
void updateScore(void) {
    clear_scoreboard();
    char scoreboard[3];
    sprintf(scoreboard, "%d:%d", player1.score, player2.score);
    /* make sure that : is always in the middle of the screen */
    if(player1score < 10) {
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

/* Created with chatgpt */
float atan2(float y, float x) {
    // Constants
    const float PI = 3.14159265358979323846;
    const float EPSILON = 1.0e-10;

    // Handle special cases
    if (x > 0) {
        return atan(y / x);
    } else if (x < 0) {
        if (y >= 0) {
            return atan(y / x) + PI;
        } else {
            return atan(y / x) - PI;
        }
    } else { // x == 0
        if (y > 0) {
            return PI / 2.0;
        } else if (y < 0) {
            return -PI / 2.0;
        } else { // x == 0 and y == 0
            // Undefined, return NaN or any suitable value for your application
            return 0.0 / 0.0;
        }
    }
}

/* Created with ChatGPT */
float atan(float x) {
    const int terms = 10; // Number of terms in the Taylor series
    float result = 0.0;
    int n;
    for (n = 0; n < terms; ++n) {
        float term = (n % 2 == 0 ? 1.0 : -1.0) * (1.0 / (2 * n + 1)) * power(x, 2 * n + 1);
        result += term;
    }

    return result;
}


/* Created with ChatGPT */
int factorial(int n) {
    if (n == 0 || n == 1) {
        return 1.0;
    } else {
        return n * factorial(n - 1);
    }
}

/* Created with ChatGPT */
float power(float base, int exponent) {
    float result = 1.0;
    int i;
    for (i = 0; i < exponent; ++i) {
        result *= base;
    }
    return result;
}

/* Created with ChatGPT */
float sin(float x) {
    const int terms = 10; // Number of terms in the Taylor series
    float result = 0.0;
    int n;
    for (n = 0; n < terms; ++n) {
        float term = power(-1, n) * power(x, 2 * n + 1) / factorial(2 * n + 1);
        result += term;
    }
    return result;
}
