/*
 * system.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_USRSYSTEM_H_
#define USR_USRSYSTEM_H_
#include "stm32f4xx_hal.h"
#include "main.h"
#include "usrParam.h"
#include "usrUi.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
typedef enum{
	USR_OK,
	USR_ERROR
}ReturnStateEnum;
typedef enum{
	USR_TRUE,
	USR_FALSE
}BoolEnum;

#endif /* USR_USRSYSTEM_H_ */
