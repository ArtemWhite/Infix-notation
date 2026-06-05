#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdint.h>

#define MAX_STACK_SIZE 500

extern char operator_stack[MAX_STACK_SIZE];
extern int operator_top;

extern int32_t number_stack[MAX_STACK_SIZE];
extern int number_top;

extern char forPar[300];
extern int forPar_top;

extern int rBracket;
extern int lBracket;

#endif
