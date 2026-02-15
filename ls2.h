#ifndef LS2_H_INCLUDED
#define LS2_H_INCLUDED

#include "stack.h"

// function declarations, globals, constants here
#define TRUE 1
#define FALSE 0
#define INDENT "    "

void modeOne(char path[], int level);

int modeTwo(char path[], char exactMatch[], int level, stack_t *stack);

extern stack_t *s;  // pointer to the stack to hold the listings

#endif
