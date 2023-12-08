/**
 *  gamelogic.
 *  Core logic of the ping pong game that is unrelated to the ChipKit UNO32 and other hardwares.
 *  Written by Seerat Yasir, Chloe Wabingga 
 *  Last updated: 2023-12-08
*/
#include "globalvars.h"
#include "gamelogic.h"

/* Start game based on settings. Called from menu.c */
void play_game(int gamemode, int difficulty) {
    if(difficulty == 0) {   // Easy
        speed = EASY_SPEED;
    } else if(difficulty == 1) {    // Medium
        speed = MEDIUM_SPEED;
    } else if(difficulty == 2) {    // Hard
        speed = HARD_SPEED;
    }

    if (gamemode == 0) {
        singleplayergame(speed);
    } else if (gamemode == 1) {
        multiplayergame(speed);
    }
}

/* Initialize game */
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

    // Ball starting values 
    ball_X = 64;
    ball_Y = 16;
    prev_Y = 16;
    speed_X = -1;  // Ball always goes to player 1 at the start
    speed_Y = 0; // Ball goes straight in the beginning

    display_vertical(racket1_Y, racket1_Y + RACKET_HEIGHT, racket1_X);
    display_vertical(racket2_Y, racket2_Y + RACKET_HEIGHT, racket2_X);
    display_ball(ball_X, ball_Y);

    update_scoreboard();
}

/* Countdown */
void count_down() {
    display_clear();
    display_string(62, 14, "3");
    delay(400);
    display_clear();
    display_string(62, 14, "2");
    delay(400);
    display_clear();
    display_string(62, 14, "1");
    delay(400);
    display_clear();
    display_string(58, 14, "GO!");
    delay(400);
    display_clear();
}

/* Function for multiplayer game. */
void multiplayergame(int speed) {
    init_game();
    int playerwinner = 0;

    /* Game loop until a winner has been declared */
    while(playerwinner == 0) {
        update_scoreboard();
        playerwinner = ball_move();    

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

    /* Get the highest score, will always be the winning player */
    int highestScore = max(player1.score, player2.score); 
    winner.score = highestScore;
    endgame_multiplayer(playerwinner, highestScore);
}   

/* Singleplayer game */
void singleplayergame(int speed) {
    init_game();
    int playerwinner = 0;

    /* Game loop until winner has been declared*/
    while(playerwinner == 0) {
        update_scoreboard();
        playerwinner = ball_move();   

        /* Player 1*/
        if (btn4() == 1) {
            move_racket(1, 1);
        }
        if (btn3() == 1) {
            move_racket(1, -1);
        }
        
        /* AI. Updates racket on a frequency based on the speed / difficulty */
        if (ball_X % speed == 0)
        {
            ai_move();
        }
        delay(speed);  
    }     
  
    int highestScore = max(player1.score, player2.score); 
    winner.score = highestScore;
    endgame_singleplayer(playerwinner, highestScore);
} 

/* 
 * AI movement. Is called less or more frequently depending on the difficulty of the game.
 * Moves up if the balls location is over the racket and down if the ball is lower.
 * Remains its position if the ball is on eye-level to the racket.   
 */
void ai_move(void) {
    if (ball_Y < racket2_Y ) {
        move_racket(2, 1);
    }
    
    if (ball_Y + 1> racket2_Y + RACKET_HEIGHT) { 
        move_racket(2, -1);
    } // else remain position
}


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

/**
 * Returns 0 if ball is in game, 1 if player 2 misses and 2 if player 1 misses ball.
 * Computes ball_Y reflection after hitting a wall of a racket
 * Increments player score.
*/
int ball_move(void) {
    clear_ball(ball_X, ball_Y);
    prev_Y = ball_Y;
    float angle;

    /* Ball hits left racket*/
    if (ball_X == 3) {   
        if (check_if_pixel_is_lit(1, ball_Y) == 1 || check_if_pixel_is_lit(1, ball_Y + 1) == 1) { 
            speed_X *= -1;
            speed_Y = speed_Y_update(1);
            player1.score++;
            update_scoreboard();
        } else { 
            /* player 1 misses ball and player 2 / AI wins */
            return 2; 
        } 
    } 
    /* Ball hits right racket */
    else if (ball_X == 125) { 
        if (check_if_pixel_is_lit(127, ball_Y) == 1 || check_if_pixel_is_lit(127, ball_Y + 1) == 1) {  
            speed_X *= -1;
            speed_Y = speed_Y_update(2);
            player2.score++;
            update_scoreboard();
        } else {    
            /* player 2 misses ball and player 1 wins */
            return 1; 
        }
    }

    /* Ball hits upper or lower wall - it will bounce/mirror movement */
    if (ball_Y <= 1 || ball_Y >= 30) { 
        speed_Y = -(speed_Y);
    }

    if (count > 0)
    {
        count--;
    }
    /* New ball coordinates */    
    ball_X += speed_X;

    /* Correct bounce angle */
    if ((count % 3) == 0)
    {
        if (prev_Y >= ball_Y)
        {
            ball_Y -= speed_Y;
        }
        else
        {
            ball_Y += speed_Y;
        }
        
    } 

    display_ball(ball_X, ball_Y);
    return 0;
}

/**
 *   Updates ball_Y pixel direction based on how far from the center of the paddle the ball hits.
 * */
float speed_Y_update(int racket) {
    count  = 128;
    int pixelUpdate = 0;

    float racketY;
    if (racket == 1)
    {
        racketY = racket1_Y;
    } else {
        racketY = racket2_Y;
    }
    
    /* Calculate how far from the center*/
    float centerOffset = (racketY + (float)(RACKET_HEIGHT/2)) - (float)ball_Y;
    /* Normalize */
    float normalizedOffset = centerOffset/(float)(RACKET_HEIGHT/2);
    /* Bounce angle*/
    float trajectoryAngle = normalizedOffset * (float)MAXTRAJECTORYANGLE;
    float angle = -sin(trajectoryAngle);

    /* Update by 0, 1, or 2 pixels on the y-axis based on angle */
    /* If ball hits the upper half of the racket*/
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

    /* If ball hits the lower half of the racket*/
    else if (angle < 0)
    {
        if (angle < -TWENTYTWODEG)
        {
            pixelUpdate = -1;
        }
        else if (angle > -TWENTYTWODEG)
        {
            pixelUpdate = -2;
        }
    }       
    
    return pixelUpdate;
}

/* Update the sccreboard by one */
void update_scoreboard() {
    clear_scoreboard();
    char scoreboard[3];
    sprintf(scoreboard, "%d:%d", player1.score, player2.score);
    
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