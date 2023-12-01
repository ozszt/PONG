/**
 * 
*/

#include "gamedisplay.h"

void paddle_init(void);
int paddle1_X;
int paddle1_Y;
int paddle2_X;
int paddle2_Y;

#define PADDLE_HEIGHT = 5

void paddle_init(void){
    // Paddle starting values
    paddle1_X = 1;
    paddle1_Y = 11;
    paddle2_X = 127;
    paddle2_Y = 11;

    display_vertical(paddle1_Y, paddle1_Y + PADDLE_HEIGHT, paddle1_X);

}

int paddle1_X_pos(void){
    return paddle1_X;
};

int paddle1_Y_pos(void){
    return paddle1_Y;
};

int paddle2_X_pos(void){
    return paddle2_X;
};

int paddle2_Y_pos(void){
    return paddle1_Y;
};