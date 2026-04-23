/*
 * usrUi.h
 *
 *  Created on: Mar 14, 2025
 *      Author: fryuk
 */

#ifndef USR_USRUI_H_
#define USR_USRUI_H_
#include "usrSystem.h"
void HAL_UART_TxCallback(UART_HandleTypeDef *_pHuart);
int _write(int _file, char *_pBuf, int _len);



#endif /* USR_USRUI_H_ */
