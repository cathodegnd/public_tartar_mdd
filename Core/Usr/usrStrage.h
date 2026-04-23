/*
 * strage.h
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#ifndef USR_STRAGE_H_
#define USR_STRAGE_H_
#include "usrSystem.h"

typedef enum{
	SHIELD_NUMBER,
	FIRMWARE_VERSION,
	SENSOR_DIRECTION = 4,
	SET_SENSOR,
	M1_ADJUST_PWR_L,
	M1_ADJUST_PWR_H,
	M1_LOWER_LIMIT_L,
	M1_LOWER_LIMIT_H,
	M2_ADJUST_PWR_L,
	M2_ADJUST_PWR_H,
	M2_LOWER_LIMIT_L,
	M2_LOWER_LIMIT_H,
	M3_ADJUST_PWR_L,
	M3_ADJUST_PWR_H,
	M3_LOWER_LIMIT_L,
	M3_LOWER_LIMIT_H,
	M4_ADJUST_PWR_L,
	M4_ADJUST_PWR_H,
	M4_LOWER_LIMIT_L,
	M4_LOWER_LIMIT_H,
	M1_ENC_P_L,
	M1_ENC_P_H,
	M1_ENC_I_L,
	M1_ENC_I_H,
	M1_ENC_D_L,
	M1_ENC_D_H,
	M2_ENC_P_L,
	M2_ENC_P_H,
	M2_ENC_I_L,
	M2_ENC_I_H,
	M2_ENC_D_L,
	M2_ENC_D_H,
	M3_ENC_P_L,
	M3_ENC_P_H,
	M3_ENC_I_L,
	M3_ENC_I_H,
	M3_ENC_D_L,
	M3_ENC_D_H,
	M4_ENC_P_L,
	M4_ENC_P_H,
	M4_ENC_I_L,
	M4_ENC_I_H,
	M4_ENC_D_L,
	M4_ENC_D_H,
	M1_CUR_P_L,
	M1_CUR_P_H,
	M1_CUR_I_L,
	M1_CUR_I_H,
	M1_CUR_D_L,
	M1_CUR_D_H,
	M2_CUR_P_L,
	M2_CUR_P_H,
	M2_CUR_I_L,
	M2_CUR_I_H,
	M2_CUR_D_L,
	M2_CUR_D_H,
	M3_CUR_P_L,
	M3_CUR_P_H,
	M3_CUR_I_L,
	M3_CUR_I_H,
	M3_CUR_D_L,
	M3_CUR_D_H,
	M4_CUR_P_L,
	M4_CUR_P_H,
	M4_CUR_I_L,
	M4_CUR_I_H,
	M4_CUR_D_L,
	M4_CUR_D_H,
	LIB_LPF_K_L,
	LIB_LPF_K_H,
	LIB_LPF_T_L,
	LIB_LPF_T_H
}Rs485RomEnum;

typedef enum{
	M1_ROTATE_SPEED_L,
	M1_ROTATE_SPEED_H,
	M1_ROTATE_PWR,
	M1_BRAKE_PWR_L,
	M1_BRAKE_PWR_H,
	M1_ETC,
	M2_ROTATE_SPEED_L,
	M2_ROTATE_SPEED_H,
	M2_ROTATE_PWR,
	M2_BRAKE_PWR_L,
	M2_BRAKE_PWR_H,
	M2_ETC,
	M3_ROTATE_SPEED_L,
	M3_ROTATE_SPEED_H,
	M3_ROTATE_PWR,
	M3_BRAKE_PWR_L,
	M3_BRAKE_PWR_H,
	M3_ETC,
	M4_ROTATE_SPEED_L,
	M4_ROTATE_SPEED_H,
	M4_ROTATE_PWR,
	M4_BRAKE_PWR_L,
	M4_BRAKE_PWR_H,
	M4_ETC,
	UI,
	M1_NOW_SPEED_L,
	M1_NOW_SPEED_H,
	M1_NOW_POWER,
	M2_NOW_SPEED_L,
	M2_NOW_SPEED_H,
	M2_NOW_POWER,
	M3_NOW_SPEED_L,
	M3_NOW_SPEED_H,
	M3_NOW_POWER,
	M4_NOW_SPEED_L,
	M4_NOW_SPEED_H,
	M4_NOW_POWER
}Rs485RamEnum;

typedef enum{
	DAMMY
}SystemFlagEnum;

typedef enum{
	ID
}SystemDataEnum;

typedef enum{
	ACTIVATE_LED1,
	ACTIVATE_LED2,
	ACTIVATE_LED3,
	PRINT_M1_SENSOR,
	PRINT_M2_SENSOR,
	PRINT_M3_SENSOR,
	PRINT_M4_SENSOR,
	PRINT_MOVE,
}Rs485RamUiEnum;

typedef enum{
	M1_ACTIVATE_BRAKE,
	M1_ROTATE_WITH_BRAKE,
	M1_ROTATE_DIRECTION,
	M2_ACTIVATE_BRAKE = 8,
	M2_ROTATE_WITH_BRAKE,
	M2_ROTATE_DIRECTION,
	M3_ACTIVATE_BRAKE = 16,
	M3_ROTATE_WITH_BRAKE,
	M3_ROTATE_DIRECTION,
	M4_ACTIVATE_BRAKE = 24,
	M4_ROTATE_WITH_BRAKE,
	M4_ROTATE_DIRECTION,
}Rs485RamEtcEnum;

typedef enum{
	ACTIVATE_M1_ENC,
	ACTIVATE_M1_CUR,
	ACTIVATE_M2_ENC,
	ACTIVATE_M2_CUR,
	ACTIVATE_M3_ENC,
	ACTIVATE_M3_CUR,
	ACTIVATE_M4_ENC,
	ACTIVATE_M4_CUR,
}Rs485RomSetSensorEnum;

typedef enum{
	M1_ENC_DIRECTION,
	M1_CUR_DIRECTION,
	M2_ENC_DIRECTION,
	M2_CUR_DIRECTION,
	M3_ENC_DIRECTION,
	M3_CUR_DIRECTION,
	M4_ENC_DIRECTION,
	M4_CUR_DIRECTION,
}Rs485RomSensorDirectionEnum;



typedef enum{
	M1_ERROR,
	M2_ERROR,
	M3_ERROR,
	M4_ERROR,
	CUR_ERROR,
	ENC_ERROR,
	PACKET_ERROR,
}Rs485ReturnFlagEnum;//////TODO:rs485.h内に移動よてい

typedef struct{
	void (*rs485Ram)(void);
	void (*rs485Rom)(void);
}StrageInitializer;

typedef struct{
	BoolEnum (*isRs485Connected)(void);
}StrageState;

typedef struct{
	int (*rs485Ram)(Rs485RamEnum);
	int (*rs485Rom)(Rs485RomEnum);
	BoolEnum (*systemFlag)(const SystemFlagEnum);
	int (*systemData)(const SystemDataEnum);
	BoolEnum (*sensorActivateFlag)(const Rs485RomSetSensorEnum);
	BoolEnum (*sensorDirectionFlag)(const Rs485RomSensorDirectionEnum);
	BoolEnum (*motorEtcFlag)(const Rs485RamEtcEnum);
	BoolEnum (*motorUiFlag)(const Rs485RamUiEnum);
}StrageGetter;

typedef struct{
	ReturnStateEnum (*rs485Ram)(Rs485RamEnum,const int);
	ReturnStateEnum (*rs485Rom)(Rs485RomEnum,const int);
	ReturnStateEnum (*systemFlag)(const SystemFlagEnum,const int);
	ReturnStateEnum (*systemData)(const SystemDataEnum,const int);
	ReturnStateEnum (*rs485ReturnFlag)(const Rs485ReturnFlagEnum,BoolEnum);//TODO:まだ実装してないてか、リターンパケット自体未実装
}StrageSetter;

extern StrageState strage_state;
extern StrageInitializer strage_initializer;
extern StrageGetter strage_getter;
extern StrageSetter strage_setter;

void initStrage(void);
float convertTwoByteToFloat(const int byte);
#endif /* USR_STRAGE_H_ */
