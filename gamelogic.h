/**
 * Header file for gamelogic.c
 * Author: Seerat Yasir 
 * Last updated: 2023-11-29
*/

#ifndef GAMELOGIC_H
#define GAMELOGIC_H
#include <stdint.h> 
#include <pic32mx.h>
#include "globalvars.h"

/* Change depending on difficulty?*/
#define RACKET_HEIGHT 10

/*Player 1*/
int racket1_X;
int racket1_Y;
/* Player 2 or AI*/
int racket2_X;
int racket2_Y;

void racket_init(void);
void racket1_up(void);
void racket1_down(void);
void multiplayerGame(void);
void singleplayerGame(void);
int moveRacket(int racket, int direction);
void init_game(void);
void updateScore(int player1score, int player2score);

#endif

