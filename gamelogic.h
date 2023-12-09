/**
 * Header file for gamelogic.c
 * Author: Seerat Yasir 
 * Last updated: 2023-11-29
*/

#ifndef GAMELOGIC_H
#define GAMELOGIC_H
#include <stdint.h> 
#include <pic32mx.h>
#include <stdio.h>
#include "globalvars.h"

/* Change depending on difficulty?*/
#define RACKET_HEIGHT 10

/* Game speed*/
int speed;

/* Player 1 */
int racket1_X;
int racket1_Y;
/* Player 2 or AI*/
int racket2_X;
int racket2_Y;

/* Ball koordinates */
int ball_X;
float ball_Y;
/* Ball speed */
int speed_X;
float speed_Y;
//float prev_Y;

/* Scores */
int player1score;
int player2score;

void playGame(int gameMode, int difficulty);
void init_game(void);
void display_count_down(void);
void pause_game(void);
void multiplayergame(int difficulty);
void singleplayergame(int difficulty);
/* Direction 1 for up, -1 for down */
void move_racket(int racket, int direction);
/* Returns 0 if ball is in game, 1 if player 2 misses and 2 if player 1 misses ball */
int ball_move(void);
/* Helper method to figure out ball_Y movement after hitting the walls or a racket */
float speedYUpdate(int racket);
void updateScore(void);

int max(int a, int b);

/* Following functions are made with the help of ChatGPT */
float atan2(float y, float x);
float atan(float x);
int factorial(int n);
float power(float base, int exponent);
float sin(float x);

#endif

