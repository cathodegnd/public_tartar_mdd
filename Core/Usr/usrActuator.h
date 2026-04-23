/*
 * actuator.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_USRACTUATOR_H_
#define USR_USRACTUATOR_H_
#include "usrSystem.h"
#include "usrIo.h"
typedef struct{
	uint32_t soft_brake_time_ms;
	BoolEnum rotate_direction;
	float rotate_power;
	BoolEnum pre_rotate_direction;
	float pre_rotate_power;
	BoolEnum apply_brake;
	BoolEnum apply_soft_brake;
	int soft_brake_power;
	BoolEnum pre_apply_brake;
	BoolEnum pre_apply_soft_brake;
	TIM_HandleTypeDef *cw_htim;
	uint32_t cw_Channel;
	TIM_HandleTypeDef *ccw_htim;
	uint32_t ccw_Channel;
	float adjust_power;
	uint16_t lower_limit;
	float ti;
	float ts;
}UsrMotor;

typedef struct{
	GPIO_TypeDef* GPIOx;
	uint16_t GPIO_Pin;
}UsrLed;

typedef enum{
	CCW,
	CW
}RotateDirection;
///////////////led///////////////
void initLed(UsrLed *_pUsr_led,const Gpio _gpio);
void emitLed(UsrLed *_pUsr_led,const BoolEnum _flag);
///////////////motor/////////////
void initMotor(UsrMotor *_pUsr_motor,const PwmGpio _gpio_cw,const PwmGpio _gpio_ccw);
ReturnStateEnum setMotorParam(UsrMotor *_pUsr_motor,const float _adjust_power,const int _lower_limit);
ReturnStateEnum setMotorLpf(UsrMotor *_pUsr_motor,const float _ti,const float _ts);
void rotateMotorSimple(UsrMotor *_pUsr_motor);
void rotateMotor(UsrMotor *_pUsr_motor);
void rotateMotorWithBrake(UsrMotor *_pUsr_motor);
ReturnStateEnum setDuty(UsrMotor *_pUsr_motor,const int _duty);
void setRotateDirection(UsrMotor *_pUsr_motor,const RotateDirection _rotate_direction);
void addBrake(UsrMotor *_pUsr_motor);
ReturnStateEnum addSoftBrake(UsrMotor *_pUsr_motor,const int _val);
void removeBrake(UsrMotor *_pUsr_motor);
#endif /* USR_USRACTUATOR_H_ */
