/*
 * usrSwitch.h
 *
 *  Created on: Mar 20, 2025
 *      Author: fryuk
 */

#ifndef USR_USRSWITCH_H_
#define USR_USRSWITCH_H_
#include "usrSystem.h"
#include "usrIo.h"
typedef struct{
	BoolEnum rise_flag;
	uint32_t rise_time;
	GPIO_TypeDef* GPIOx;
	uint16_t GPIO_Pin;
	uint32_t protect_time;
	BoolEnum push_flag;
	BoolEnum click_flag;
}UsrSwitch;

////////////initSw////////////
void initSw(UsrSwitch *_pSw, const Gpio _gpio);
////////////taskSw////////////
void taskSw(UsrSwitch *_pSw);
////////////other////////////
BoolEnum readSwPush(UsrSwitch *_pSw);
BoolEnum readSwClick(UsrSwitch *_pSw);
void setChattaringProtect(UsrSwitch *_pSw, const uint32_t _protect_time_ms);

#endif /* USR_USRSWITCH_H_ */
