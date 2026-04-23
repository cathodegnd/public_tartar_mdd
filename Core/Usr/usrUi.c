/*
 * usrUi.c
 *
 *  Created on: Mar 14, 2025
 *      Author: fryuk
 */
#include "usrUi.h"
#include "usrIo.h"

/*
 * HAL UART transmit callback; marks UART as ready after DMA transmission.
 */
void HAL_UART_TxCallback(UART_HandleTypeDef *_pHuart){
	USR_SERIAL.huart->gState = HAL_UART_STATE_READY;
}

/*
 * Hook for C library printf function; transmits via UART DMA.
 * File descriptor is ignored (always transmits to USR_SERIAL).
 */
int _write(int _file, char *_pBuf, int _len)
{
//	for(int i = 0; i < _len; i++){
//		uint8_t data = (uint8_t)_pBuf[i];
//		  HAL_UART_Transmit(USR_SERIAL.huart,&data,1,10);
//	}
	HAL_UART_Transmit_DMA(&huart2, (uint8_t *)_pBuf, _len);
  return _len;
}

