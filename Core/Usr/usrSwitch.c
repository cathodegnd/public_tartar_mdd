/*
 * usrSwitch.c
 *
 *  Created on: Mar 20, 2025
 *      Author: fryuk
 */

#include "usrSwitch.h"

/*
 * Initialize switch structure with GPIO pin and reset debounce state.
 */
void initSw(UsrSwitch *_pSw, const Gpio _gpio){
	_pSw->GPIO_Pin = _gpio.GPIO_Pin;
	_pSw->GPIOx = _gpio.GPIOx;
	_pSw->rise_flag = USR_FALSE;
	_pSw->rise_time = 0;
	_pSw->protect_time = 0;
}

/*
 * Set chattering protection delay (debounce time in milliseconds).
 */
void setChattaringProtect(UsrSwitch *_pSw, const uint32_t _protect_time_ms){
	_pSw->protect_time = _protect_time_ms;
}

/*
 * Update switch state: detect press (low), hold, and click events.
 * Should be called regularly to detect state changes.
 */
void taskSw(UsrSwitch *_pSw){
	uint32_t _now_time = HAL_GetTick();
	GPIO_PinState _push_switch = HAL_GPIO_ReadPin(_pSw->GPIOx, _pSw->GPIO_Pin);
	if(_push_switch == GPIO_PIN_RESET && _pSw->rise_flag == USR_FALSE
			&& _now_time - _pSw->rise_time > _pSw->protect_time){
		_pSw->rise_flag = USR_TRUE;
		_pSw->push_flag = USR_TRUE;
		_pSw->click_flag = USR_TRUE;
	}
	else if(_push_switch == GPIO_PIN_SET && _pSw->rise_flag == USR_TRUE){
		_pSw->rise_flag = USR_FALSE;
		_pSw->rise_time = _now_time;
		_pSw->push_flag = USR_FALSE;
		_pSw->click_flag = USR_FALSE;
	}
	else{
		_pSw->push_flag = _pSw->rise_flag;
		_pSw->click_flag = USR_FALSE;
	}
}

/*
 * Read switch held state (USR_TRUE while pressed).
 */
BoolEnum readSwPush(UsrSwitch *_pSw){
	return _pSw->push_flag;
}

/*
 * Read switch click event (USR_TRUE on falling edge only).
 */
BoolEnum readSwClick(UsrSwitch *_pSw){
	return _pSw->click_flag;
}
