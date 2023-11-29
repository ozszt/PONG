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
#include "display.h" 

void multiplayerGame(void);
void singleplayerGame(void);
int moveRacket(int racket, int direction, int startingPixel);
void initGame(void);
void updateScore(int player1score, int player2score);

#endif

