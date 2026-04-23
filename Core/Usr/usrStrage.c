/*
 * strage.c
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */
#include "usrStrage.h"
#include "usrRs485.h"


int rs485_ram[RS485_RAM_LENGTH] = {0};
int rs485_rom[RS485_ROM_LENGTH] = {0};
int system_data[SYSTEM_DATA_LENGTH] = {0};
uint32_t system_flag = 0;
StrageState strage_state;
StrageInitializer strage_initializer;
StrageGetter strage_getter;
StrageSetter strage_setter;

typedef union{
	uint32_t n;
	float f;
}FloatInt;

//////prototype//////
ReturnStateEnum setBit(uint32_t *_pTarget1,const int target2,const int source);
int get32Bit(const uint32_t target1,const int target2);
int getData(int *_pS,const int length,const int target);
ReturnStateEnum setData(int *_pS,const int length,const int target,const int source);
ReturnStateEnum setLongData(int *_pS,const int target1,const int target2,const int source);
void initStrage(void);
/////////////ram///////////
void initRs485Ram(void);
int getRs485Ram(const Rs485RamEnum target);
ReturnStateEnum setRs485Ram(const Rs485RamEnum target,const int source);
BoolEnum getMotorEtcFlag(const Rs485RamEtcEnum source);
BoolEnum getMotorUiFlag(const Rs485RamUiEnum source);
/////////////rom////////////TODO:フラッシュメモリへの保存機能未実装
void initRs485Rom(void);
int getRs485Rom(const Rs485RomEnum target);
ReturnStateEnum setRs485Rom(const Rs485RomEnum target,const int source);
////////////return packet/////////////
ReturnStateEnum setRs485ReturnFlag(const Rs485ReturnFlagEnum,BoolEnum);//TODO:未実装
////////////other////////////
BoolEnum getSensorActivateFlag(const Rs485RomSetSensorEnum source);
BoolEnum getSensorDirectionFlag(const Rs485RomSensorDirectionEnum source);
ReturnStateEnum setSystemFlag(const SystemFlagEnum target,const int source);
BoolEnum getSystemFlag(const SystemFlagEnum target);
ReturnStateEnum setSystemData(const SystemDataEnum target,const int source);
int getSystemData(const SystemDataEnum target);

/*
 * Convert 2-byte half-precision to 32-bit float.
 */
float convertTwoByteToFloat(const int _source){
	if(_source == 0){
		return 0;
	}
	FloatInt val;
	uint32_t sign = (_source & 0x8000) << 16;
	uint32_t exponent = ((((_source >> 10) & 0x1F) - 15 + 127) & 0xFF) << 23;
	uint32_t fraction = (_source & 0x3FF) << (23 - 10);
	val.n = sign | exponent | fraction;
	return val.f;
}

/*
 * Set a single bit at target2 in a 32-bit value (0=clear, 1=set).
 * Returns USR_OK on success, USR_ERROR if bit index > 31 or source invalid.
 */
ReturnStateEnum setBit(uint32_t *_pTarget1,const int target2,const int source){
	if(target2 > 31 || source > 1 || source < 0){
		return USR_ERROR;
	}
	if(source == 0){
		*_pTarget1 &= ~(0b1 << target2);
	}else{
		*_pTarget1 |= 0b1 << target2;
	}
	return USR_OK;
}

/*
 * Read a single bit at target2 from a 32-bit value.
 * Returns 0 or 1.
 */
int get32Bit(const uint32_t target1,const int target2){
	return (target1 >> target2) & 0b1;
}

int getData(int *_pS,const int length,const int target){
	if(target >= length || target < 0){
		return INT_ERROR;
	}
	return _pS[target];
}

/*
 * Write a single byte to array with bounds and range checking.
 * Returns USR_OK on success, USR_ERROR if invalid.
 */
ReturnStateEnum setData(int *_pS,const int length,const int target,const int source){
	if(target >= length || target < 0){
		return USR_ERROR;
	}
	if(source > 255 || 0 > source){
		_pS[target] = 0;
		return USR_ERROR;
	}
	_pS[target] = source;
	return USR_OK;
}

/*
 * Fill array range [target1..target2] with a value.
 * Returns USR_OK on success, USR_ERROR if range is invalid.
 */
ReturnStateEnum setLongData(int *_pS,const int target1,const int target2,const int source){
	if(target1 > target2 || target1 < 0 || target2 < 0){
		return USR_ERROR;
	}
	for(int i = target1; i <= target2; i++){
		_pS[i] = source;
	}
	return USR_OK;
}

/*
 * Initialize storage: RAM, ROM, state callbacks, getter/setter functions.
 */
void initStrage(void){
	initRs485Ram();
	initRs485Rom();
	////////////state////////////
	strage_state.isRs485Connected = isRs485Connected;
	////////////initalizer///////////
	strage_initializer.rs485Ram = initRs485Ram;
	strage_initializer.rs485Rom = initRs485Rom;
	////////////getter////////////
	strage_getter.rs485Ram = getRs485Ram;
	strage_getter.rs485Rom = getRs485Rom;
	strage_getter.systemFlag = getSystemFlag;
	strage_getter.systemData = getSystemData;
	strage_getter.sensorDirectionFlag = getSensorDirectionFlag;
	strage_getter.sensorActivateFlag = getSensorActivateFlag;
	strage_getter.motorEtcFlag = getMotorEtcFlag;
	strage_getter.motorUiFlag = getMotorUiFlag;
	////////////setter////////////
	strage_setter.rs485Ram = setRs485Ram;
	strage_setter.rs485Rom = setRs485Rom;
	strage_setter.systemFlag = setSystemFlag;
	strage_setter.systemData = setSystemData;
}

/*
 * Initialize RS-485 RAM with default brake power and motor config values.
 */
void initRs485Ram(void){
	setLongData(rs485_ram, 0, RS485_RAM_LENGTH - 1, 0);
	setRs485Ram(M1_BRAKE_PWR_L, 0xFF);
	setRs485Ram(M1_BRAKE_PWR_H, 0xFF);
	setRs485Ram(M1_ETC, 0x02);
	setRs485Ram(M2_BRAKE_PWR_L, 0xFF);
	setRs485Ram(M2_BRAKE_PWR_H, 0xFF);
	setRs485Ram(M2_ETC, 0x02);
	setRs485Ram(M3_BRAKE_PWR_L, 0xFF);
	setRs485Ram(M3_BRAKE_PWR_H, 0xFF);
	setRs485Ram(M3_ETC, 0x02);
	setRs485Ram(M4_BRAKE_PWR_L, 0xFF);
	setRs485Ram(M4_BRAKE_PWR_H, 0xFF);
	setRs485Ram(M4_ETC, 0x02);
}

/*
 * Get RS-485 RAM value by index with bounds checking.
 */
int getRs485Ram(const Rs485RamEnum target){
	return getData(rs485_ram, RS485_RAM_LENGTH, (int)target);
}

/*
 * Set RS-485 RAM value by index with bounds checking.
 */
ReturnStateEnum setRs485Ram(const Rs485RamEnum target,const int source){
	return setData(rs485_ram, RS485_RAM_LENGTH, (int)target, source);
}

/*
 * Get motor ETC flag (brake, direction, etc.) from RAM bit fields.
 */
BoolEnum getMotorEtcFlag(const Rs485RamEtcEnum source){
	int bit_count = (int)source;
	switch(bit_count / 8){
	case 0:
		if(((getRs485Ram(M1_ETC) >> bit_count) & 0b1) == 1){
			return USR_TRUE;
		}
		return USR_FALSE;
		break;
	case 1:
		if(((getRs485Ram(M2_ETC) >> (bit_count - 8)) & 0b1) == 1){
			return USR_TRUE;
		}
		return USR_FALSE;
		break;
	case 2:
		if(((getRs485Ram(M3_ETC) >> (bit_count - 16)) & 0b1) == 1){
			return USR_TRUE;
		}
		return USR_FALSE;
		break;
	case 3:
		if(((getRs485Ram(M4_ETC) >> (bit_count - 24)) & 0b1) == 1){
			return USR_TRUE;
		}

		return USR_FALSE;
		break;
	default:
		break;
	}
	return USR_FALSE;
}

/*
 * Get motor UI flag (LED, print, etc.) from RAM bit fields.
 */
BoolEnum getMotorUiFlag(const Rs485RamUiEnum source){//todo データ構造の読み出しにunion使えん?
	int int_source = (int)source;
	if(int_source < 3){
		if(((getRs485Ram(UI) >> int_source) & 0b1) == 0b1){
			return USR_TRUE;
		}
		return USR_FALSE;
	}
	if(((getRs485Ram(UI) >> 3) & 0b111) == int_source - 3){
		return USR_TRUE;
	}
	return USR_FALSE;

}

/*
 * Initialize RS-485 ROM with shield number, firmware version, and PID gains.
 */
void initRs485Rom(void){
	setLongData(rs485_rom, 0, RS485_ROM_LENGTH - 1, 0);
	setRs485Rom(SHIELD_NUMBER, SHELD_TYPE);
	setRs485Rom(FIRMWARE_VERSION, VERSION);

	setRs485Rom(M1_ADJUST_PWR_L, DEFAULT_ADJUST_PWR_L);
	setRs485Rom(M1_ADJUST_PWR_H, DEFAULT_ADJUST_PWR_H);
	setRs485Rom(M1_LOWER_LIMIT_L, DEFAULT_LOWER_LIMIT_L);
	setRs485Rom(M1_LOWER_LIMIT_H, DEFAULT_LOWER_LIMIT_H);
	setRs485Rom(M1_ENC_P_L, DEFAULT_ENC_P_L);
	setRs485Rom(M1_ENC_P_H, DEFAULT_ENC_P_H);
	setRs485Rom(M1_ENC_I_L, DEFAULT_ENC_I_L);
	setRs485Rom(M1_ENC_I_H, DEFAULT_ENC_I_H);
	setRs485Rom(M1_ENC_D_L, DEFAULT_ENC_D_L);
	setRs485Rom(M1_ENC_D_H, DEFAULT_ENC_D_H);
	setRs485Rom(M1_CUR_P_L, DEFAULT_CUR_P_L);
	setRs485Rom(M1_CUR_P_H, DEFAULT_CUR_P_H);
	setRs485Rom(M1_CUR_I_L, DEFAULT_CUR_I_L);
	setRs485Rom(M1_CUR_I_H, DEFAULT_CUR_I_H);
	setRs485Rom(M1_CUR_D_L, DEFAULT_CUR_D_L);
	setRs485Rom(M1_CUR_D_H, DEFAULT_CUR_D_H);

	setRs485Rom(M2_ADJUST_PWR_L, DEFAULT_ADJUST_PWR_L);
	setRs485Rom(M2_ADJUST_PWR_H, DEFAULT_ADJUST_PWR_H);
	setRs485Rom(M2_LOWER_LIMIT_L, DEFAULT_LOWER_LIMIT_L);
	setRs485Rom(M2_LOWER_LIMIT_H, DEFAULT_LOWER_LIMIT_H);
	setRs485Rom(M2_ENC_P_L, DEFAULT_ENC_P_L);
	setRs485Rom(M2_ENC_P_H, DEFAULT_ENC_P_H);
	setRs485Rom(M2_ENC_I_L, DEFAULT_ENC_I_L);
	setRs485Rom(M2_ENC_I_H, DEFAULT_ENC_I_H);
	setRs485Rom(M2_ENC_D_L, DEFAULT_ENC_D_L);
	setRs485Rom(M2_ENC_D_H, DEFAULT_ENC_D_H);
	setRs485Rom(M2_CUR_P_L, DEFAULT_CUR_P_L);
	setRs485Rom(M2_CUR_P_H, DEFAULT_CUR_P_H);
	setRs485Rom(M2_CUR_I_L, DEFAULT_CUR_I_L);
	setRs485Rom(M2_CUR_I_H, DEFAULT_CUR_I_H);
	setRs485Rom(M2_CUR_D_L, DEFAULT_CUR_D_L);
	setRs485Rom(M2_CUR_D_H, DEFAULT_CUR_D_H);

	setRs485Rom(M3_ADJUST_PWR_L, DEFAULT_ADJUST_PWR_L);
	setRs485Rom(M3_ADJUST_PWR_H, DEFAULT_ADJUST_PWR_H);
	setRs485Rom(M3_LOWER_LIMIT_L, DEFAULT_LOWER_LIMIT_L);
	setRs485Rom(M3_LOWER_LIMIT_H, DEFAULT_LOWER_LIMIT_H);
	setRs485Rom(M3_ENC_P_L, DEFAULT_ENC_P_L);
	setRs485Rom(M3_ENC_P_H, DEFAULT_ENC_P_H);
	setRs485Rom(M3_ENC_I_L, DEFAULT_ENC_I_L);
	setRs485Rom(M3_ENC_I_H, DEFAULT_ENC_I_H);
	setRs485Rom(M3_ENC_D_L, DEFAULT_ENC_D_L);
	setRs485Rom(M3_ENC_D_H, DEFAULT_ENC_D_H);
	setRs485Rom(M3_CUR_P_L, DEFAULT_CUR_P_L);
	setRs485Rom(M3_CUR_P_H, DEFAULT_CUR_P_H);
	setRs485Rom(M3_CUR_I_L, DEFAULT_CUR_I_L);
	setRs485Rom(M3_CUR_I_H, DEFAULT_CUR_I_H);
	setRs485Rom(M3_CUR_D_L, DEFAULT_CUR_D_L);
	setRs485Rom(M3_CUR_D_H, DEFAULT_CUR_D_H);

	setRs485Rom(M4_ADJUST_PWR_L, DEFAULT_ADJUST_PWR_L);
	setRs485Rom(M4_ADJUST_PWR_H, DEFAULT_ADJUST_PWR_H);
	setRs485Rom(M4_LOWER_LIMIT_L, DEFAULT_LOWER_LIMIT_L);
	setRs485Rom(M4_LOWER_LIMIT_H, DEFAULT_LOWER_LIMIT_H);
	setRs485Rom(M4_ENC_P_L, DEFAULT_ENC_P_L);
	setRs485Rom(M4_ENC_P_H, DEFAULT_ENC_P_H);
	setRs485Rom(M4_ENC_I_L, DEFAULT_ENC_I_L);
	setRs485Rom(M4_ENC_I_H, DEFAULT_ENC_I_H);
	setRs485Rom(M4_ENC_D_L, DEFAULT_ENC_D_L);
	setRs485Rom(M4_ENC_D_H, DEFAULT_ENC_D_H);
	setRs485Rom(M4_CUR_P_L, DEFAULT_CUR_P_L);
	setRs485Rom(M4_CUR_P_H, DEFAULT_CUR_P_H);
	setRs485Rom(M4_CUR_I_L, DEFAULT_CUR_I_L);
	setRs485Rom(M4_CUR_I_H, DEFAULT_CUR_I_H);
	setRs485Rom(M4_CUR_D_L, DEFAULT_CUR_D_L);
	setRs485Rom(M4_CUR_D_H, DEFAULT_CUR_D_H);
}

/*
 * Get RS-485 ROM value by index with bounds checking.
 */
int getRs485Rom(const Rs485RomEnum target){
	return getData(rs485_rom, RS485_ROM_LENGTH, (int)target);
}

/*
 * Set RS-485 ROM value by index; prevents modification of first 3 reserved bytes.
 */
ReturnStateEnum setRs485Rom(const Rs485RomEnum target,const int source){
	if((int)target < 3){
		return USR_ERROR;
	}
	return setData(rs485_rom, RS485_ROM_LENGTH, (int)target, source);
}

/*
 * Get sensor activation flag from ROM bit field.
 */
BoolEnum getSensorActivateFlag(const Rs485RomSetSensorEnum source){
	if(((getRs485Rom(SET_SENSOR) >> (int)source) & 0b1) == 1){
		return USR_TRUE;
	}
	return USR_FALSE;
}

/*
 * Get sensor direction flag from ROM bit field.
 */
BoolEnum getSensorDirectionFlag(const Rs485RomSensorDirectionEnum source){
	if(((getRs485Rom(SENSOR_DIRECTION) >> (int)source) & 0b1) == 1){
		return USR_TRUE;
	}
	return USR_FALSE;
}

/*
 * Set a system flag bit.
 */
ReturnStateEnum setSystemFlag(const SystemFlagEnum target,const int source){
	return setBit(&system_flag, (int)target, source);
}

/*
 * Get a system flag bit.
 */
BoolEnum getSystemFlag(const SystemFlagEnum target){
	if(get32Bit(system_flag, (int)target) == 1){
		return USR_TRUE;
	}
	return USR_FALSE;
}

/*
 * Set system data value by index with bounds checking.
 */
ReturnStateEnum setSystemData(const SystemDataEnum target,const int source){
	return setData(system_data, SYSTEM_DATA_LENGTH, (int)target, source);
}

/*
 * Get system data value by index with bounds checking.
 */
int getSystemData(const SystemDataEnum target){
	return getData(system_data, SYSTEM_DATA_LENGTH, (int)target);
}

/*
 * Set RS-485 return flag (function not yet implemented).
 */
ReturnStateEnum setRs485ReturnFlag(const Rs485ReturnFlagEnum,BoolEnum){
	return USR_OK;
}
