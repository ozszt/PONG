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
#define EASY_SPEED 5
#define MEDIUM_SPEED 4
#define HARD_SPEED 3

// Should a player score each time they hit the ball, or each time their opponent misses?
// Should then the game be timed? Or max score? 

// Called from menu.c
void playGame(int gameMode, int difficulty, int ai_mode) {
    if(difficulty == 0) {   // Easy
        speed = EASY_SPEED;
    } else if(difficulty == 1) {    // Medium
        speed = MEDIUM_SPEED;
    } else if(difficulty == 2) {    // Hard
        speed = HARD_SPEED;
    }

    if (gameMode == 0) {
        singleplayergame(speed, ai_mode);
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
    //prev_Y = 16;
    speed_X = -1;
    speed_Y = 0; // Ball goes straight in the beginning

    display_vertical(racket1_Y, racket1_Y + RACKET_HEIGHT, racket1_X);
    display_vertical(racket2_Y, racket2_Y + RACKET_HEIGHT, racket2_X);

    display_count_down();
    display_ball(ball_X, ball_Y);
    update_scoreboard();
}

/* 
 * Function to display a countdown 
 */
void display_count_down() {
    clear_section(60, 12, 8, 7);
    display_string(60, 12, "3");
    delay(200);
    clear_section(60, 12, 8, 7);
    display_string(60, 12, "2");
    delay(200);
    clear_section(60, 12, 8, 7);
    display_string(60, 12, "1");
    delay(200);
    clear_section(60, 12, 8, 7);
    display_string(52, 12, "GO!");
    delay(200);
    clear_section(52, 12, 8, 7);
}

/*
Function for a multiplayer game. 
*/
void multiplayergame(int speed) {
    int playerwinner = 0;
    init_game();

    while(playerwinner == 0) {
        if(sw1() == 1) {
            pause_game();
        } 
        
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

void singleplayergame(int speed, int mode) {
    int playerwinner = 0;
    init_game();

    while(playerwinner == 0) {        
        if(sw1() == 1) {
            pause_game();
        } 

        playerwinner = ball_move();    // Returns 0 if ball is still in game

        /* Player 1*/
        if (btn4() == 1) {
            move_racket(1, 1);
        }
        if (btn3() == 1) {
            move_racket(1, -1);
        }
        
        /* Let AI only move when the ball is in its half of the court.
        Note, om det påverkar hur bra ain spelar för mycket, ta bort. */
        if (ball_Y >= 164 && speed_X == 1) {
            ai_move_mode(speed, mode);
        }

        delay(speed); 
    }     
  
    int highestScore = max(player1.score, player2.score); 
    winner.score = highestScore;
    endGameSingleplayer(playerwinner, highestScore);
} 

void ai_move_mode(int speed, int mode) {
    if (mode == 0) {    // beatable ai
        if (ball_X % speed == 0) { // alt ändra mod eft speeds är för nära för satt ai ska bli smartare
            ai_move(mode);
        }
    } else if(mode == 1) {  // unbeatable ai
        ai_move(mode); 
    }   
}

/* 
 * AI movement. Is called less or more frequently depending on the difficulty of the game,
 * and moves up if the balls location is over the racket and down if the ball is lower.
 * Remains it's position if the ball is on eye-level to the racket.   
 */
void ai_move(int mode) {
    int ball_Y_position;
    if (mode == 0) {
        ball_Y_position = ball_Y;
    } else {
        ball_Y_position = (int)(ball_Y + speed_Y);   // predict ball's next move
    }

    if (ball_Y_position < racket2_Y ) {
        move_racket(2, 1);
    }
    
    if (ball_Y_position + 1 > racket2_Y + RACKET_HEIGHT) { 
        move_racket(2, -1);
    } // else remain position
}

/* void ai_move(void) {
    if (ball_Y < racket1_Y) {
        move_racket(2, 1);
    } else if (ball_Y + 1 > racket1_Y + RACKET_HEIGHT) { // bottom of the ball is lower than racket
        move_racket(2, -1);
    } // else remain position
} */

/* Moves racket one pixel in desired direction */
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

/* A function that pauses the game until switch 1 is flicked back. */
void pause_game(void) {
    int y = 12;
    int x = 20;

    clear_section(x, y, 88, 7);
    display_string(y, x, "Game Paused"); // takes up 88x7 pixels?
    
    while(sw1() == 1) {
        // do nothing but endlessly loop
    }

    clear_section(x, y, 88, 7);
    display_count_down();
}

/* 
 * A heavy function which not only moves the ball, but also 
 * ends the game if the ball misses a paddle, as well as 
 * increments score if it hits.
 * BUG: May sometimes reflect from the same angle
 */
int ball_move(void) {
    float angle;

    clear_ball(ball_X, ball_Y);
    /* If ball hits the scoreboard, part of the scoreboard is cleared with the ball. Thus, we need to update it. */
    if (ball_Y <= 7 && ball_X >= 43 && ball_X <= 84) {
        update_scoreboard();
    }

    /* Ball hits left racket */
    if (ball_X == 2 || ball_X == 1) {   
        if (check_if_pixel_is_lit(1, ball_Y) == 1 || check_if_pixel_is_lit(1, ball_Y + 1) == 1) { // because ball is 2 pixel wide 
            speed_X *= -1;
            speed_Y = speedYUpdate(1);
            player1.score++;
            update_scoreboard();
        } else { 
            /* player 1 misses ball and player 2 / AI wins */
            return 2; 
        } 
    } 
    /* Ball hits right racket or it's edge from y direction */
    else if (ball_X == 125 || ball_X == 126) { 
        if (check_if_pixel_is_lit(127, ball_Y) == 1 || check_if_pixel_is_lit(127, ball_Y + 1) == 1) {  
            speed_X *= -1;
            speed_Y = speedYUpdate(2);
            player2.score++;
            update_scoreboard();
        } else {    
            /* player 2 misses ball and player 1 wins */
            return 1; 
        }
    } 

    /* Ball hits upper or lower wall - it will bounce/mirror movement */
    if (ball_Y <= 1 || ball_Y >= 32) { // Var >= 30
        speed_Y = -(speed_Y);
    }

    /* if (count > 0)
    {
        count--;
    } */

    /* New ball coordinates */    
    ball_X += speed_X;
    ball_Y += speed_Y;

    /* Correct bounce angle */
    /* if ((count % 3) == 0)
    {
        if (prev_Y >= ball_Y)
        {
            ball_Y -= speed_Y;
        }
        else
        {
            ball_Y += speed_Y;
        }
        
    } */ 

    display_ball((int)ball_X, (int)ball_Y);
    return 0;
}

/**
 *   Returns a float of y's new movement per pixel movement in x-axis. 
 *   Value/direction is based on how far from the center of the paddle the ball hits.
 *   The further away, the more extreme the angle 
 */
float speedYUpdate(int racket) {
    //count = 128;

    float racketY;
    if (racket == 1)
    {
        racketY = racket1_Y;
    } else {
        racketY = racket2_Y;
    }
    
    /* Calculate how far from the center*/
    float centerOffset = (racketY + (float)(RACKET_HEIGHT/2)) - ball_Y;
    /* Normalize, range [-1, 1] where -1 is the bottom of the racket, 0 the center, and 1 the top. */
    float normalizedOffset = centerOffset/(float)(RACKET_HEIGHT/2);
    /* Bounce angle. Think of enhetscirkeln */
    float bounceAngle = normalizedOffset * (float)MAXTRAJECTORYANGLE; // Maxtraj är -90 till 90 grader
    
    /* Motsvarande y and x coordinates from the bounce when hypothenusa = 1 */
    float y_prem = -sin(bounceAngle); 
    float x_prem = cos(bounceAngle);

    /* Calculate movement in y when x moves 1 pixel */
    float x_rest = 1/x_prem; // x förlängningsfaktor för att få x = 1
    float y_correct = y_prem*x_rest; // because of sides being divisible

    /* Lägger till den här. Ifall bollen inte ändrar vinkeln extrem med koden vi har, testa att köra detta.
    Från uppg.beskrivning: The ball can hit the paddle from the Y direction as well (resulting in a heavily modified angle of reflection).

    float y_answer;
    if (ball_X == 1 || ball_X == 126) {
        y_answer = y-prem;
    } else {
        y_answer = y_correct;
    }

    return y_answer;
    */

    return y_correct;

    /* int pixelUpdate = 0;

    // Update by 0, 1, or 2 pixels on the y-axis based on angle
    if (angle > 0)
    {
        if (angle < TWENTYTWODEG)
        {
            pixelUpdate = 1;
        }
        else if (angle > TWENTYTWODEG)
        {
            pixelUpdate = 2;
        }   
    }

    else if (angle < 0)
    {
        if (angle < -TWENTYTWODEG)
        {
            pixelUpdate = 1;
        }
        else if (angle > -TWENTYTWODEG)
        {
            pixelUpdate = 2;
        }
    }       
    return pixelUpdate;
    */
}


void update_scoreboard() {
    char scoreboard[3];
    sprintf(scoreboard, "%d:%d", player1.score, player2.score); 
    /* make sure that : is always in the middle of the screen */
    if(player1.score < 10) {
        clear_section(52, 1, 24, 7);
        display_string(52, 1, scoreboard);
    } else {
        clear_section(44, 1, 40, 7);
        display_string(44, 1, scoreboard);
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
