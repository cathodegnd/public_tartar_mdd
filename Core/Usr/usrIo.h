/*
 * io.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_USRIO_H_
#define USR_USRIO_H_

#include "usrSystem.h"
typedef struct{
	GPIO_TypeDef* GPIOx;
	uint16_t GPIO_Pin;
}Gpio;
typedef struct{
	TIM_HandleTypeDef *htim;
	uint32_t Channel;
}PwmGpio;
typedef struct{
	TIM_HandleTypeDef *htim;
	uint32_t Channel;
	TIM_TypeDef *tim;
}EncGpio;
typedef struct{
	UART_HandleTypeDef *huart;
}Serial;
//////from main//////
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim5;
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim8;

extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;
/******serial******/
extern Serial RS_485;
extern Serial USR_SERIAL;
/******motor******/
extern PwmGpio M1_CW;
extern PwmGpio M1_CCW;
extern PwmGpio M2_CW;
extern PwmGpio M2_CCW;
extern PwmGpio M3_CW;
extern PwmGpio M3_CCW;
extern PwmGpio M4_CW;
extern PwmGpio M4_CCW;
////////////encoder///////////
extern EncGpio ENC1;
extern EncGpio ENC2;
extern EncGpio ENC3;
extern EncGpio ENC4;
///////////switch//////////
extern Gpio S1;
extern Gpio S2;
extern Gpio S3;
extern Gpio S4;
///////////LED////////////
extern Gpio LED1;
extern Gpio LED2;
extern Gpio LED3;
/******timeout******/
typedef struct{
	uint32_t timeout;
	uint32_t count;
}Timeout;
void setTimeout(Timeout *_pTimeout,const uint32_t timeout);
BoolEnum isTimeout(Timeout *_pTimeout);
#endif /* USR_USRIO_H_ */
