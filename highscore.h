#ifndef HIGHSCORE_H_INCLUDED
#define HIGHSCORE_H_INCLUDED
#include <stdint.h> 
#include <pic32mx.h>

void display_highscore_menu();
void set_initials();

/* First chars = initials, fourth char is the highscore*/
char highscorename[4][1];


#endif