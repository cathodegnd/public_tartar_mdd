/*
 * io.c
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */
#include "usrIo.h"
#include "main.h"
#define MDD_V03
//////////serial//////////
Serial RS_485 = {&huart3};
Serial USR_SERIAL = {&huart2};
#if defined (MDD_V01)
/////////motor////////////
PwmGpio M1_CW = {&htim1,TIM_CHANNEL_1};
PwmGpio M1_CCW = {&htim1,TIM_CHANNEL_2};
PwmGpio M2_CW = {&htim1,TIM_CHANNEL_3};
PwmGpio M2_CCW = {&htim1,TIM_CHANNEL_4};
PwmGpio M3_CW = {&htim8,TIM_CHANNEL_1};
PwmGpio M3_CCW = {&htim8,TIM_CHANNEL_2};
PwmGpio M4_CW = {&htim8,TIM_CHANNEL_3};
PwmGpio M4_CCW = {&htim8,TIM_CHANNEL_4};
////////////encoder///////////
EncGpio ENC1 = {&htim2,TIM_CHANNEL_ALL,TIM2};//テスト基板のピン配置と合わせている
EncGpio ENC2= {&htim3,TIM_CHANNEL_ALL,TIM3};
EncGpio ENC3 = {&htim4,TIM_CHANNEL_ALL,TIM4};
EncGpio ENC4 = {&htim5,TIM_CHANNEL_ALL,TIM5};
///////////switch////////////
Gpio S1 = {GPIOC,GPIO_PIN_1};
Gpio S2 = {GPIOC,GPIO_PIN_0};
Gpio S3 = {GPIOC,GPIO_PIN_3};
Gpio S4 = {GPIOC,GPIO_PIN_2};
///////////LED////////////
Gpio LED1 = {GPIOB,GPIO_PIN_13};
Gpio LED2 = {GPIOB,GPIO_PIN_1};
Gpio LED3 = {GPIOB,GPIO_PIN_2};
#elif defined (MDD_V02)
/////////motor////////////
PwmGpio M1_CW = {&htim1,TIM_CHANNEL_1};
PwmGpio M1_CCW = {&htim1,TIM_CHANNEL_2};
PwmGpio M2_CW = {&htim8,TIM_CHANNEL_1};
PwmGpio M2_CCW = {&htim8,TIM_CHANNEL_2};
PwmGpio M3_CW = {&htim8,TIM_CHANNEL_4};
PwmGpio M3_CCW = {&htim8,TIM_CHANNEL_3};
PwmGpio M4_CW = {&htim1,TIM_CHANNEL_4};
PwmGpio M4_CCW = {&htim1,TIM_CHANNEL_3};
////////////encoder///////////
EncGpio ENC1 = {&htim2,TIM_CHANNEL_ALL,TIM2};
EncGpio ENC2= {&htim3,TIM_CHANNEL_ALL,TIM3};
EncGpio ENC3 = {&htim5,TIM_CHANNEL_ALL,TIM5};
EncGpio ENC4 = {&htim4,TIM_CHANNEL_ALL,TIM4};//todo エンコーダの回転読み取り方向を揃える
///////////switch////////////
Gpio S1 = {GPIOC,GPIO_PIN_0};
Gpio S2 = {GPIOC,GPIO_PIN_1};
Gpio S3 = {GPIOC,GPIO_PIN_3};
Gpio S4 = {GPIOC,GPIO_PIN_2};
///////////LED////////////
Gpio LED1 = {GPIOB,GPIO_PIN_13};
Gpio LED2 = {GPIOB,GPIO_PIN_1};
Gpio LED3 = {GPIOB,GPIO_PIN_2};
#elif defined (MDD_V03)
/////////motor////////////
PwmGpio M1_CW = {&htim1,TIM_CHANNEL_1};
PwmGpio M1_CCW = {&htim1,TIM_CHANNEL_2};
PwmGpio M2_CW = {&htim8,TIM_CHANNEL_1};
PwmGpio M2_CCW = {&htim8,TIM_CHANNEL_2};
PwmGpio M3_CW = {&htim8,TIM_CHANNEL_4};
PwmGpio M3_CCW = {&htim8,TIM_CHANNEL_3};
PwmGpio M4_CW = {&htim1,TIM_CHANNEL_4};
PwmGpio M4_CCW = {&htim1,TIM_CHANNEL_3};
////////////encoder///////////
EncGpio ENC1 = {&htim2,TIM_CHANNEL_ALL,TIM2};
EncGpio ENC2= {&htim3,TIM_CHANNEL_ALL,TIM3};
EncGpio ENC3 = {&htim5,TIM_CHANNEL_ALL,TIM5};
EncGpio ENC4 = {&htim4,TIM_CHANNEL_ALL,TIM4};//todo エンコーダの回転読み取り方向を揃える
///////////switch////////////
Gpio S1 = {GPIOC,GPIO_PIN_3};
Gpio S2 = {GPIOC,GPIO_PIN_0};
Gpio S3 = {GPIOC,GPIO_PIN_2};
Gpio S4 = {GPIOC,GPIO_PIN_1};
///////////LED////////////
Gpio LED1 = {GPIOB,GPIO_PIN_13};
Gpio LED2 = {GPIOB,GPIO_PIN_1};
Gpio LED3 = {GPIOB,GPIO_PIN_2};
#endif

/******timeout******/
/*
 * Configure timeout value and record start time (HAL_GetTick).
 */
void setTimeout(Timeout *_pTimeout,const uint32_t timeout){
	_pTimeout->timeout = timeout;
	_pTimeout->count = HAL_GetTick();
}

/*
 * Check if timeout duration has elapsed since timeout was set.
 * Returns USR_TRUE if elapsed, USR_FALSE otherwise.
 */
BoolEnum isTimeout(Timeout *_pTimeout){
	if(HAL_GetTick()-_pTimeout->count > _pTimeout->timeout){
		return USR_TRUE;
	}
	return USR_FALSE;
}
