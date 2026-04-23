/*
 * usrEncoder.c
 *
 *  Created on: Mar 20, 2025
 *      Author: fryuk
 */
#include "usrEncoder.h"

/*
 * Initialize encoder with timer and set initial count to 0.
 */
void initEnc(UsrEncoder *_pEnc,const EncGpio gpio){
	_pEnc->tim = gpio.tim;
	_pEnc->tim->CNT = 0;
	HAL_TIM_Encoder_Start(gpio.htim, gpio.Channel);
}

/*
 * Reset encoder count to target value (relative offset).
 */
void resetEnc(UsrEncoder *_pEnc,const uint64_t target){
	_pEnc->target = target;
	_pEnc->tim->CNT = target;
}

/*
 * Read encoder displacement relative to its target offset.
 */
int64_t readEnc(UsrEncoder *_pEnc){
	return _pEnc->tim->CNT - _pEnc->target;
}

/*
 * Read absolute encoder count (raw timer counter value).
 */
uint64_t readEncCount(UsrEncoder *_pEnc){
	return _pEnc->tim->CNT;
}
