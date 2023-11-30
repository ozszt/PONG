/*
Define global variables. initialized in initializations.c
*/
#include <stdint.h> 
#include <pic32mx.h>

#include <stdint.h> 
#include <pic32mx.h>

#ifndef GLOBALVARS_H
#define GLOBALVARS_H

void portsinit(void);

int btn1(void);
int btn2(void);
int btn3(void);
int btn4(void);
int sw1(void);
int sw4(void);

//void interruptinit(void)

#endif  
