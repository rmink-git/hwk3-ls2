#include <stdlib.h>
#include <stdio.h>
#include "stack.h"
#include "ls2.h"

/**
 * Main function
 * Usage: ls2 <path> [exact-match-pattern]
 */
int main(int argc, char* argv[]) {
	if (argc == 2){
		modeOne(argv[1], 0);
	}
	else if (argc == 3){
		stack_t *stack = initstack();

		modeTwo(argv[1], argv[2], 0, stack);

		printstack(stack);
		freestack(stack);
	}
	else{
		printf("Usage: ./ls2 <path> [exact-match-pattern]\n");
	}
}
