/*
 * control.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_USRCONTROL_H_
#define USR_USRCONTROL_H_
#include "usrSystem.h"

void initControl(void);
void taskMotor(void);
void moveMotor(void);
void freeMotor(void);
void moveLed(void);
void brinkLed(void);
void printMotorData(void);
void taskSensor(void);
int getIdFromSwitch(void);
void testPoint(void);




#endif /* USR_USRCONTROL_H_ */
