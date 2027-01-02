/**
* A CPP program using the Simple DirectMedia Layer Library Version 3 which allows for CPP and C graphics programming. Much of the code is written in a C like manner as my original intent was to write it in C but due to
* limited tutorials on SDL3 in C I decided to stick more with the CPP side of things.
* 
* The aim of this program is primarily to familiarize myself with C and CPP programming as well as C graphics programming
* 
* Author: Violet French
*/

#include "GameController.h"

using namespace gamecont;

/**
* Driver code for the program
*/
int main(int argc, char* args[]) {
	// Initialize the scene
	if (initialize() < 0) return -1;

	start();

	return 0;
}