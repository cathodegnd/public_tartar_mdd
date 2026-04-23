/*
 * usrMain.c
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */
#include "usrMain.h"
#include "usrState.h"

/*
 * Main system entry point: initializes peripherals and runs main control loop.
 */
int usrMain(void){
	initSystem();
	while(1){
		bord_state.task();
		bord_state.move();
		bord_state.ui();
		bord_state.change();
	}
	return 0;
}




