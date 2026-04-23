/*
 * usrEncoder.h
 *
 *  Created on: Mar 20, 2025
 *      Author: fryuk
 */

#ifndef USR_USRENCODER_H_
#define USR_USRENCODER_H_
#include "usrSystem.h"
#include "usrIo.h"

typedef struct{
	uint64_t target;
	TIM_TypeDef *tim;
}UsrEncoder;
////////////initEnc////////////
void initEnc(UsrEncoder *_pEnc,const EncGpio gpio);
////////////teskEnc////////////
////////////other////////////
void resetEnc(UsrEncoder *_pEnc,const uint64_t target);
int64_t readEnc(UsrEncoder *_pEnc);
uint64_t readEncCount(UsrEncoder *_pEnc);
#endif /* USR_USRENCODER_H_ */
