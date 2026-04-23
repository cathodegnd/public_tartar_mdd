/*
 * state.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_STATE_H_
#define USR_STATE_H_
#include "usrSystem.h"
typedef struct{
	void(*task)(void);
	void(*move)(void);
	void(*change)(void);
	void(*ui)(void);
}State;

extern State bord_state;

void initSystem(void);


#endif /* USR_STATE_H_ */
