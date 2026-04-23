/*
 * actuator.c
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */
#include "usrActuator.h"
/////////////////led//////////////////////
/*
 * Initialize an LED structure with GPIO pin configuration.
 */
void initLed(UsrLed *_pUsr_led,const Gpio _gpio){
	_pUsr_led->GPIO_Pin = _gpio.GPIO_Pin;
	_pUsr_led->GPIOx = _gpio.GPIOx;
}

/*
 * Set LED output state (USR_TRUE = ON, USR_FALSE = OFF).
 */
void emitLed(UsrLed *_pUsr_led,const BoolEnum _flag){
	if(_flag == USR_TRUE){
		HAL_GPIO_WritePin(_pUsr_led->GPIOx,_pUsr_led->GPIO_Pin, GPIO_PIN_SET);
	}else{
		HAL_GPIO_WritePin(_pUsr_led->GPIOx,_pUsr_led->GPIO_Pin, GPIO_PIN_RESET);
	}
}

////////////////motor////////////////////
/*
 * Initialize motor structure with PWM GPIO pins for CW and CCW rotation.
 */
void initMotor(UsrMotor *_pUsr_motor,const PwmGpio _gpio_cw,const PwmGpio _gpio_ccw){
	_pUsr_motor->soft_brake_time_ms = 0;
	_pUsr_motor->rotate_direction = USR_TRUE;
	_pUsr_motor->rotate_power = PWM_NO_POWER;
	_pUsr_motor->pre_rotate_direction = USR_TRUE;
	_pUsr_motor->pre_rotate_power = PWM_NO_POWER;
	_pUsr_motor->apply_brake = USR_FALSE;
	_pUsr_motor->apply_soft_brake = USR_FALSE;
	_pUsr_motor->soft_brake_power = 0;
	_pUsr_motor->pre_apply_brake = USR_FALSE;
	_pUsr_motor->pre_apply_soft_brake = USR_FALSE;
	_pUsr_motor->cw_htim = _gpio_cw.htim;
	_pUsr_motor->cw_Channel = _gpio_cw.Channel;
	_pUsr_motor->ccw_htim = _gpio_ccw.htim;
	_pUsr_motor->ccw_Channel = _gpio_ccw.Channel;
	HAL_TIM_PWM_Start(_gpio_ccw.htim,_gpio_ccw.Channel);
	HAL_TIM_PWM_Start(_gpio_cw.htim,_gpio_cw.Channel);
	__HAL_TIM_SET_COMPARE(_gpio_cw.htim, _gpio_cw.Channel, 0);
	__HAL_TIM_SET_COMPARE(_gpio_ccw.htim, _gpio_ccw.Channel, 0);
	setMotorParam(_pUsr_motor, 0, 0);
	setMotorLpf(_pUsr_motor, 0, 0);
}

/*
 * Set motor adjustment power and lower speed limit. Both must be >= 0.
 * Returns USR_OK on success, USR_ERROR if parameters are invalid.
 */
ReturnStateEnum setMotorParam(UsrMotor *_pUsr_motor,const float _adjust_power,const int _lower_limit){
	if(_adjust_power < 0 || _lower_limit < 0){
		_pUsr_motor->adjust_power = 0;
		_pUsr_motor->lower_limit = 0;
		return USR_ERROR;
	}
	_pUsr_motor->adjust_power = _adjust_power;
	_pUsr_motor->lower_limit = _lower_limit;
	return USR_OK;
}

/*
 * Set low-pass filter time constants Ti and Ts. Both must be >= 0.
 * Returns USR_OK on success, USR_ERROR if invalid.
 */
ReturnStateEnum setMotorLpf(UsrMotor *_pUsr_motor,const float _ti,const float _ts){
	if(_ti < 0 || _ts < 0){
		_pUsr_motor->ti = 0;
		_pUsr_motor->ts = 0;
		return USR_ERROR;
	}
	_pUsr_motor->ti = _ti;
	_pUsr_motor->ts = _ts;
	return USR_OK;
}

/*
 * Apply first-order low-pass filter; returns filtered output.
 * _pre_y: previous output, _Ti/_Ts: time constants, _input: new sample.
 */
float lowPassFilter(float _pre_y, float _Ti, float _Ts, float _input){
	float y = 0.0;
	y = ((_Ti * _pre_y) + (_Ts * _input)) / (_Ts + _Ti);
	return y;
}

/*
 * Rotate motor with low-pass filtering, soft brake, or hard brake support.
 * Updates PWM outputs based on duty cycle and brake states.
 */
void rotateMotorWithBrake(UsrMotor *_pUsr_motor){
	/********adjust motor rotate power*/
	float rotate_pwr_f = 0;
	int rotate_pwr = 0;
	rotate_pwr_f = _pUsr_motor->rotate_power;
	rotate_pwr_f = lowPassFilter(_pUsr_motor->pre_rotate_power, _pUsr_motor->ti, _pUsr_motor->ts, rotate_pwr_f);
	_pUsr_motor->pre_rotate_power = rotate_pwr_f;
	if(_pUsr_motor->rotate_power > 0){
		rotate_pwr = rotate_pwr_f * _pUsr_motor->adjust_power + (float)_pUsr_motor->lower_limit;
	}
	if(rotate_pwr < 0){
		rotate_pwr = 0;
	}else if(rotate_pwr > PWM_MAX_POWER){
		rotate_pwr = PWM_MAX_POWER;
	}
	//rotate_pwr = lowPassFilter(_pUsr_motor->pre_rotate_power, _pUsr_motor->ti, _pUsr_motor->ts, rotate_pwr);
	if(_pUsr_motor->apply_brake == USR_TRUE){
		__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_MAX_POWER);
		__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_MAX_POWER);
	}else if(_pUsr_motor->apply_soft_brake == USR_TRUE){
		__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,_pUsr_motor->soft_brake_power);
		__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,_pUsr_motor->soft_brake_power);
	}else if(rotate_pwr > 0){
		if(_pUsr_motor->rotate_direction == USR_TRUE){
			__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_MAX_POWER);
			__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_MAX_POWER - rotate_pwr);
		}
		else{
			__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_MAX_POWER - rotate_pwr);
			__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_MAX_POWER);
		}
	}else{
		__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_NO_POWER);
		__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_NO_POWER);
	}
	_pUsr_motor->pre_rotate_direction = _pUsr_motor->rotate_direction;
	_pUsr_motor->pre_apply_brake = _pUsr_motor->apply_brake;
	_pUsr_motor->pre_apply_soft_brake = _pUsr_motor->apply_soft_brake;
}

/*
 * Rotate motor without filtering; direct PWM drive based on duty and direction.
 */
void rotateMotorSimple(UsrMotor *_pUsr_motor){
	/********adjust motor rotate power*/
	int rotate_pwr = _pUsr_motor->rotate_power;
	if(rotate_pwr < 0){
		rotate_pwr = 0;
	}else if(rotate_pwr > PWM_MAX_POWER){
		rotate_pwr = PWM_MAX_POWER;
	}
	if(rotate_pwr > 0){
		if(_pUsr_motor->rotate_direction == USR_TRUE){
			__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,rotate_pwr);
			__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_NO_POWER);
		}
		else{
			__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_NO_POWER);
			__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,rotate_pwr);
		}
	}else{
		__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_NO_POWER);
		__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_NO_POWER);
	}
	_pUsr_motor->pre_rotate_direction = _pUsr_motor->rotate_direction;
	_pUsr_motor->pre_rotate_power = rotate_pwr;
}

/*
 * Rotate motor with low-pass filtering applied to duty cycle.
 * Applies adjustment power and lower speed limit via filter.
 */
void rotateMotor(UsrMotor *_pUsr_motor){
	/********adjust motor rotate power*/
	float rotate_pwr_f = 0;
	int rotate_pwr = 0;
	rotate_pwr_f = _pUsr_motor->rotate_power;
	rotate_pwr_f = lowPassFilter(_pUsr_motor->pre_rotate_power, _pUsr_motor->ti, _pUsr_motor->ts, rotate_pwr_f);
	_pUsr_motor->pre_rotate_power = rotate_pwr_f;
	if(_pUsr_motor->rotate_power > 0){
		rotate_pwr = rotate_pwr_f * _pUsr_motor->adjust_power + (float)_pUsr_motor->lower_limit;
	}
	if(rotate_pwr < 0){
		rotate_pwr = 0;
	}else if(rotate_pwr > PWM_MAX_POWER){
		rotate_pwr = PWM_MAX_POWER;
	}
	if(_pUsr_motor->apply_brake == USR_TRUE){
		__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_MAX_POWER);
		__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_MAX_POWER);
	}else if(_pUsr_motor->apply_soft_brake == USR_TRUE){
		__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,_pUsr_motor->soft_brake_power);
		__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,_pUsr_motor->soft_brake_power);
	}else if(_pUsr_motor->rotate_direction == USR_TRUE){
			__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,rotate_pwr);
			__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,PWM_NO_POWER);
		}
		else{
			__HAL_TIM_SET_COMPARE(_pUsr_motor->cw_htim,_pUsr_motor->cw_Channel,PWM_NO_POWER);
			__HAL_TIM_SET_COMPARE(_pUsr_motor->ccw_htim,_pUsr_motor->ccw_Channel,rotate_pwr);
		}
	_pUsr_motor->pre_rotate_direction = _pUsr_motor->rotate_direction;
	_pUsr_motor->pre_apply_brake = _pUsr_motor->apply_brake;
	_pUsr_motor->pre_apply_soft_brake = _pUsr_motor->apply_soft_brake;
}

/*
 * Set motor duty cycle (PWM power 0..PWM_MAX_POWER).
 * Returns USR_OK on success, USR_ERROR if duty is out of range.
 */
ReturnStateEnum setDuty(UsrMotor *_pUsr_motor,const int _duty){
	if(_duty > PWM_MAX_POWER || _duty < 0){
		_pUsr_motor->rotate_power = 0;
		return USR_ERROR;
	}
	_pUsr_motor->rotate_power = (float)_duty;
	return USR_OK;
}

/*
 * Set rotation direction: CW (clockwise) or CCW (counter-clockwise).
 */
void setRotateDirection(UsrMotor *_pUsr_motor,const RotateDirection _rotate_direction){
	if(_rotate_direction == CW){
		_pUsr_motor->rotate_direction = USR_TRUE;
	}else{
		_pUsr_motor->rotate_direction = USR_FALSE;
	}
}

/*
 * Engage hard brake (set both CW and CCW PWM to maximum).
 */
void addBrake(UsrMotor *_pUsr_motor){
	_pUsr_motor->apply_brake = USR_TRUE;
	_pUsr_motor->apply_soft_brake = USR_FALSE;
}

/*
 * Apply soft brake with specified power value (0..PWM_MAX_POWER).
 * Returns USR_OK on success, USR_ERROR if value is out of range.
 */
ReturnStateEnum addSoftBrake(UsrMotor *_pUsr_motor,const int _val){
	if(_val > PWM_MAX_POWER || _val < 0){
		_pUsr_motor->soft_brake_power = PWM_MAX_POWER;
		return USR_ERROR;
	}
	_pUsr_motor->apply_brake = USR_FALSE;
	_pUsr_motor->apply_soft_brake = USR_TRUE;
	_pUsr_motor->soft_brake_power = _val;
	return USR_OK;
}

/*
 * Disengage all brakes (hard and soft); motor can spin freely.
 */
void removeBrake(UsrMotor *_pUsr_motor){
	_pUsr_motor->apply_brake = USR_FALSE;
	_pUsr_motor->apply_soft_brake = USR_FALSE;
}
