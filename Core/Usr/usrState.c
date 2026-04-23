/*
 * state.c
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */
#include "usrState.h"
#include "usrRs485.h"
#include "usrStrage.h"
#include "usrControl.h"

State bord_state;
//////prototype//////
void uiNormal(void);
void uiError(void);
void taskNormal(void);
void taskError(void);
void moveNormal(void);
void moveError(void);
void changeNormal(void);
void changeError(void);

/*
 * Initialize the system: set up state machine, init control and storage,
 * delay, then start RS-485 reception.
 */
void initSystem(void){

	bord_state.task = taskNormal;
	bord_state.move = moveNormal;
	bord_state.change = changeNormal;
	bord_state.ui = uiNormal;
	initControl();
	initStrage();
	HAL_Delay(1000);
	initRs485();

}
/*
 * Error state UI: periodically print connection error message.
 */

void uiError(void){
	static uint32_t t = 0;
	if(HAL_GetTick() - t > 50){
		t = HAL_GetTick();
		printf("Try connecting to TarTarConnect\n");
	}
}

/*
 * Normal state UI: periodically print motor sensor data.
 */
void uiNormal(void){
	static uint32_t t = 0;
	if(HAL_GetTick() - t > 50){
		t = HAL_GetTick();
		printMotorData();
		printf("\n");
	}

}

/*
 * Normal state task: update sensors, RS-485 comm, motor control.
 */
void taskNormal(void){
	taskSensor();
	strage_setter.systemData(ID,getIdFromSwitch());
	taskRs485(1);
	taskMotor();
	testPoint();
}

/*
 * Error state task: update sensors and handle RS-485 (limited operations).
 */
void taskError(void){
	taskSensor();
	strage_setter.systemData(ID,getIdFromSwitch());
	taskRs485(1);
}

/*
 * Normal state movement: control LEDs and motors.
 */
void moveNormal(void){
	moveLed();
	moveMotor();
}

/*
 * Error state movement: blink LEDs and release motor brakes.
 */
void moveError(void){
	brinkLed();
	freeMotor();
}

/*
 * Normal state state machine: check RS-485 connection and switch to error on disconnect.
 */
void changeNormal(void){
	BoolEnum connect_flag = strage_state.isRs485Connected();
	if(connect_flag == USR_FALSE){
		bord_state.task = taskError;
		bord_state.move = moveError;
		bord_state.change = changeError;
		bord_state.ui = uiError;
	}
}

/*
 * Error state state machine: check RS-485 connection and switch to normal on reconnect.
 */
void changeError(void){
	BoolEnum connect_flag = strage_state.isRs485Connected();
	if(connect_flag == USR_TRUE){
		bord_state.task = taskNormal;
		bord_state.move = moveNormal;
		bord_state.change = changeNormal;
		bord_state.ui = uiNormal;
		initControl();
	}
}



