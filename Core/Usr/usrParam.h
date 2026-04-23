/*
 * param.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_PARAM_H_
#define USR_PARAM_H_


#define BORD_ID 0x01


/******usrrs485******/
#define RECEIVE_ERROR_MS 1000
#define LONG_PACKET_ID 0xFF
#define RS485_BUFF_LEN 300
#define RS485_RAM_LENGTH 37
#define RS485_ROM_LENGTH 74
#define ID_POS 0
#define FLAG_POS 1
#define ADDRESS_POS 2
#define LENGTH_POS 3
#define COUNT_POS 4
#define DATA_HEAD_POS 4
#define SERIAL_RECEIVE_LENGTH 200
#define SERIAL_SEND_LENGTH 200
/******system******/
#define SYSTEM_DATA_LENGTH 5
/******strage*************/
#define DEFAULT_ACTIVATE_BRAKE 0b0
#define DEFAULT_ROTATE_WITH_BRAKE 0b0
#define DEFAULT_ROTATE_DIRECTION 0b0
#define DEFAULT_ADJUST_PWR_L 0x00
#define DEFAULT_ADJUST_PWR_H 0x00
#define DEFAULT_LOWER_LIMIT_L 0x00
#define DEFAULT_LOWER_LIMIT_H 0x00
#define DEFAULT_ENC_P_L 0x00
#define DEFAULT_ENC_P_H 0x00
#define DEFAULT_ENC_I_L 0x00
#define DEFAULT_ENC_I_H 0x00
#define DEFAULT_ENC_D_L 0x00
#define DEFAULT_ENC_D_H 0x00
#define DEFAULT_CUR_P_L 0x00
#define DEFAULT_CUR_P_H 0x00
#define DEFAULT_CUR_I_L 0x00
#define DEFAULT_CUR_I_H 0x00
#define DEFAULT_CUR_D_L 0x00
#define DEFAULT_CUR_D_H 0x00
#define DEFAULT_LPF_K_L 0x00
#define DEFAULT_LPF_K_H 0x00
#define DEFAULT_LPF_T_L 0x00//lpf:Tは1.0,Kは0で設定
#define DEFAULT_LPF_T_H 0x3C
/******forall******/
#define INT_ERROR -1
#define SHELD_TYPE 0
#define VERSION 0
/******state******/
#define TIMEOUT 300
//////actuator//////
#define PWM_MAX_POWER 0xFFF
#define MOTOR_TURN_TO_PWM_MS 1000
#define PWM_NO_POWER 0
//////control//////
#define PID_UPDATE_MS 10
#define ENC_RESET_VAL 32768
#define ENC_ERROR_COUNT 100

#endif /* USR_PARAM_H_ */
