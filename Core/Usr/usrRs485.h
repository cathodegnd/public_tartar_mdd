/*
 * rs485.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_RS485_H_
#define USR_RS485_H_
#include "usrSystem.h"
/******initRs485******/
void initRs485(void);
/******taskRs485******/
ReturnStateEnum taskRs485(const uint32_t _timeout_ms);
////////////state////////////
BoolEnum isRs485Connected(void);

#endif /* USR_RS485_H_ */
