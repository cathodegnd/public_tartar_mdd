/*
 * control.c
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */
#include "usrControl.h"
#include "usrStrage.h"
#include "usrActuator.h"
#include "usrEncoder.h"
#include "usrSwitch.h"

typedef struct{
	uint32_t pre_cnt;
	int pre_speed;
	int speed;
	int64_t count;
	int duty;
	int64_t error;
	int64_t deff;
	int64_t i2;
	uint32_t time;
}EncData;

typedef struct{
	UsrMotor *motor;
	BoolEnum activate_brake;
	int brake_pwr;
	int duty;
	int rotate_direction;
}MotorMoveData;

UsrSwitch s1;
UsrSwitch s2;
UsrSwitch s3;
UsrSwitch s4;

MotorMoveData m1_data;
MotorMoveData m2_data;
MotorMoveData m3_data;
MotorMoveData m4_data;

UsrMotor m1;
UsrMotor m2;
UsrMotor m3;
UsrMotor m4;

UsrLed led1;
UsrLed led2;
UsrLed led3;

UsrEncoder enc1;
UsrEncoder enc2;
UsrEncoder enc3;
UsrEncoder enc4;

EncData enc1_data;
EncData enc2_data;
EncData enc3_data;
EncData enc4_data;

//////prototype//////
void moveLed(void);
void testPoint(void);
void updateMotor(void);
void setMotor(MotorMoveData *_pMotor);
ReturnStateEnum setMotorEncoderFeedBack(MotorMoveData *_pMotor,UsrEncoder *_pEnc,const float _p
		,const float _i,const float _d,BoolEnum _enc_direction,EncData *_pData);

ReturnStateEnum setMotorEncoderFeedBackWithZero(MotorMoveData *_pMotor,UsrEncoder *_pEnc,const float _p
		,const float _i,const float _d,BoolEnum _enc_direction,EncData *_pData);

ReturnStateEnum setMotorEncoderFeedBackI_PD(MotorMoveData *_pMotor,UsrEncoder *_pEnc,const float _p
		,const float _i,const float _d,BoolEnum _enc_direction,EncData *_pData);
//////////////////

void testPoint(void){
}

void initEncData(EncData *_pEnc_data){
	_pEnc_data->pre_speed = 0;
	_pEnc_data->error = 0;
	_pEnc_data->pre_cnt = 0;
	_pEnc_data->speed = 0;
	_pEnc_data->count = 0;
	_pEnc_data->deff = 0;
	_pEnc_data->duty = 0;
	_pEnc_data->i2 = 0;
	_pEnc_data->time = 0;
}

void initEncInterrupt(void){
	HAL_TIM_Base_Start_IT(&htim6);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim == &htim6){
		if(strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC) == USR_TRUE){
			static BoolEnum is_m1_enc_activate = USR_FALSE;
			setMotorEncoderFeedBackI_PD(&m1_data, &enc1
				,convertTwoByteToFloat((strage_getter.rs485Rom(M1_ENC_P_H)<<8) | strage_getter.rs485Rom(M1_ENC_P_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M1_ENC_I_H)<<8) | strage_getter.rs485Rom(M1_ENC_I_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M1_ENC_D_H)<<8) | strage_getter.rs485Rom(M1_ENC_D_L))
				,strage_getter.sensorDirectionFlag(M1_ENC_DIRECTION), &enc1_data);

			if(is_m1_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC)){
				initEncData(&enc1_data);
			}

			is_m1_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC);
		}
		if(strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC) == USR_TRUE){
			static BoolEnum is_m2_enc_activate = USR_FALSE;
			setMotorEncoderFeedBackI_PD(&m2_data, &enc2
				,convertTwoByteToFloat((strage_getter.rs485Rom(M2_ENC_P_H)<<8) | strage_getter.rs485Rom(M2_ENC_P_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M2_ENC_I_H)<<8) | strage_getter.rs485Rom(M2_ENC_I_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M2_ENC_D_H)<<8) | strage_getter.rs485Rom(M2_ENC_D_L))
				,strage_getter.sensorDirectionFlag(M2_ENC_DIRECTION), &enc2_data);

			if(is_m2_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC)){
				initEncData(&enc2_data);
			}

			is_m2_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC);
		}
		if(strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC) == USR_TRUE){
			static BoolEnum is_m3_enc_activate = USR_FALSE;
			setMotorEncoderFeedBackI_PD(&m3_data, &enc3
				,convertTwoByteToFloat((strage_getter.rs485Rom(M3_ENC_P_H)<<8) | strage_getter.rs485Rom(M3_ENC_P_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M3_ENC_I_H)<<8) | strage_getter.rs485Rom(M3_ENC_I_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M3_ENC_D_H)<<8) | strage_getter.rs485Rom(M3_ENC_D_L))
				,strage_getter.sensorDirectionFlag(M3_ENC_DIRECTION), &enc3_data);

			if(is_m3_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC)){
				initEncData(&enc3_data);
			}

			is_m3_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC);
		}
		if(strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC) == USR_TRUE){
			static BoolEnum is_m4_enc_activate = USR_FALSE;
			setMotorEncoderFeedBackI_PD(&m4_data, &enc4
				,convertTwoByteToFloat((strage_getter.rs485Rom(M4_ENC_P_H)<<8) | strage_getter.rs485Rom(M4_ENC_P_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M4_ENC_I_H)<<8) | strage_getter.rs485Rom(M4_ENC_I_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(M4_ENC_D_H)<<8) | strage_getter.rs485Rom(M4_ENC_D_L))
				,strage_getter.sensorDirectionFlag(M4_ENC_DIRECTION), &enc4_data);

			if(is_m4_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC)){
				initEncData(&enc4_data);
			}

			is_m4_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC);
		}





	}
}

/*
 * Initialize control system: switches, LEDs, motors, encoders.
 */
void initControl(void){
	////////////switch////////////
	initSw(&s1, S1);
	initSw(&s2, S2);
	initSw(&s3, S3);
	initSw(&s4, S4);
	//////////////initLed//////////////
	initLed(&led1, LED1);
	initLed(&led2, LED2);
	initLed(&led3, LED3);
	//////////////initMotor////////////
	initMotor(&m1, M1_CW, M1_CCW);
	initMotor(&m2, M2_CW, M2_CCW);
	initMotor(&m3, M3_CW, M3_CCW);
	initMotor(&m4, M4_CW, M4_CCW);
	//////////////initEncoder////////////
	initEncInterrupt();
	initEnc(&enc1, ENC1);
	initEnc(&enc2, ENC2);
	initEnc(&enc3, ENC3);
	initEnc(&enc4, ENC4);
	initEncData(&enc1_data);
	initEncData(&enc2_data);
	initEncData(&enc3_data);
	initEncData(&enc4_data);
}

/*
 * Main motor control task: manage encoder feedback and motor settings for all 4 motors.
 */
void taskMotor(void){
	updateMotor();
//	ReturnStateEnum enc1_flag = USR_OK;
//	ReturnStateEnum cur1_flag = USR_OK;
//	ReturnStateEnum enc2_flag = USR_OK;
//	ReturnStateEnum cur2_flag = USR_OK;
//	ReturnStateEnum enc3_flag = USR_OK;
//	ReturnStateEnum cur3_flag = USR_OK;
//	ReturnStateEnum enc4_flag = USR_OK;
//	ReturnStateEnum cur4_flag = USR_OK;



	if(strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC) == USR_FALSE){
		setMotor(&m1_data);
	}
	if(strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC) == USR_FALSE){
		setMotor(&m2_data);
	}
	if(strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC) == USR_FALSE){
		setMotor(&m3_data);
	}
	if(strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC) == USR_FALSE){
		setMotor(&m4_data);
	}


//
//	////////////motor1///////////
//	static BoolEnum is_m1_enc_activate = USR_FALSE;
//
//	if(strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC) == USR_TRUE && strage_getter.sensorActivateFlag(ACTIVATE_M1_CUR) == USR_TRUE){
//	}else if(strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC) == USR_TRUE){
//		setMotorEncoderFeedBackWithZero(&m1_data, &enc1
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M1_ENC_P_H)<<8) | strage_getter.rs485Rom(M1_ENC_P_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M1_ENC_I_H)<<8) | strage_getter.rs485Rom(M1_ENC_I_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M1_ENC_D_H)<<8) | strage_getter.rs485Rom(M1_ENC_D_L))
//				,strage_getter.sensorDirectionFlag(M1_ENC_DIRECTION), &enc1_data);
//	//}else if(strage_getter.sensorActivateFlag(ACTIVATE_M1_CUR) == USR_TRUE){
//	}else{
//		setMotor(&m1_data);
//	}
//
//	if(is_m1_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC)){
//		initEncData(&enc1_data);
//	}
//
//	is_m1_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M1_ENC);
//
//	////////////motor2///////////
//	static BoolEnum is_m2_enc_activate = USR_FALSE;
//	if(strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC) == USR_TRUE && strage_getter.sensorActivateFlag(ACTIVATE_M2_CUR) == USR_TRUE){
//
//	}else if(strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC) == USR_TRUE){
//		setMotorEncoderFeedBackWithZero(&m2_data, &enc2
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M2_ENC_P_H)<<8) | strage_getter.rs485Rom(M2_ENC_P_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M2_ENC_I_H)<<8) | strage_getter.rs485Rom(M2_ENC_I_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M2_ENC_D_H)<<8) | strage_getter.rs485Rom(M2_ENC_D_L))
//				,strage_getter.sensorDirectionFlag(M2_ENC_DIRECTION), &enc2_data);
//	//}else if(strage_getter.sensorActivateFlag(ACTIVATE_M2_CUR) == USR_TRUE){
//
//	}else{
//		setMotor(&m2_data);
//	}
//
//	if(is_m2_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC)){
//		initEncData(&enc2_data);
//	}
//
//	is_m2_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M2_ENC);
//
//	////////////motor3///////////
//	static BoolEnum is_m3_enc_activate = USR_FALSE;
//
//	if(strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC) == USR_TRUE && strage_getter.sensorActivateFlag(ACTIVATE_M3_CUR) == USR_TRUE){
//
//	}else if(strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC) == USR_TRUE){
//		setMotorEncoderFeedBackWithZero(&m3_data, &enc3
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M3_ENC_P_H)<<8) | strage_getter.rs485Rom(M3_ENC_P_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M3_ENC_I_H)<<8) | strage_getter.rs485Rom(M3_ENC_I_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M3_ENC_D_H)<<8) | strage_getter.rs485Rom(M3_ENC_D_L))
//				,strage_getter.sensorDirectionFlag(M3_ENC_DIRECTION), &enc3_data);
//	//}else if(strage_getter.sensorActivateFlag(ACTIVATE_M3_CUR) == USR_TRUE){
//
//	}else{
//		setMotor(&m3_data);
//	}
//
//	if(is_m3_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC)){
//		initEncData(&enc3_data);
//	}
//
//	is_m3_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M3_ENC);
//
//	////////////motor4///////////
//	static BoolEnum is_m4_enc_activate = USR_FALSE;
//
//	if(strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC) == USR_TRUE && strage_getter.sensorActivateFlag(ACTIVATE_M4_CUR) == USR_TRUE){
//
//	}else if(strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC) == USR_TRUE){
//		setMotorEncoderFeedBackWithZero(&m4_data, &enc4
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M4_ENC_P_H)<<8) | strage_getter.rs485Rom(M4_ENC_P_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M4_ENC_I_H)<<8) | strage_getter.rs485Rom(M4_ENC_I_L))
//				,convertTwoByteToFloat((strage_getter.rs485Rom(M4_ENC_D_H)<<8) | strage_getter.rs485Rom(M4_ENC_D_L))
//				,strage_getter.sensorDirectionFlag(M4_ENC_DIRECTION), &enc4_data);
//	//}else if(strage_getter.sensorActivateFlag(ACTIVATE_M4_CUR) == USR_TRUE){
//
//	}else{
//		setMotor(&m4_data);
//	}
//
//	if(is_m4_enc_activate != strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC)){
//		initEncData(&enc4_data);
//	}
//
//	is_m4_enc_activate = strage_getter.sensorActivateFlag(ACTIVATE_M4_ENC);

	////////////set return flag////////////

	/*
	if(enc1_flag == USR_ERROR || cur1_flag == USR_ERROR){
		strage_setter.rs485ReturnFlag(M1_ERROR,USR_TRUE);
	}else{
		strage_setter.rs485ReturnFlag(M1_ERROR,USR_FALSE);
	}

	*/
}

void brinkLed(void){
	static uint32_t t = 0;
	static BoolEnum led_flag = USR_FALSE;
	if(HAL_GetTick() - t > 500){
		if(led_flag == USR_FALSE){
			led_flag = USR_TRUE;
		}else{
			led_flag = USR_FALSE;
		}
		emitLed(&led1,led_flag);
		emitLed(&led2,led_flag);
		emitLed(&led3,led_flag);
		t = HAL_GetTick();
	}
}

/*
 * Control LED states based on storage flags (on/off for LED 1, 2, 3).
 */
void moveLed(void){
	///////////led1////////////
	if(strage_getter.motorUiFlag(ACTIVATE_LED1) == USR_TRUE){

		emitLed(&led1,USR_TRUE);
	}else{
		emitLed(&led1,USR_FALSE);
	}
	///////////led2////////////
	if(strage_getter.motorUiFlag(ACTIVATE_LED2) == USR_TRUE){
		emitLed(&led2,USR_TRUE);
	}else{
		emitLed(&led2,USR_FALSE);
	}
	///////////led3////////////
	if(strage_getter.motorUiFlag(ACTIVATE_LED3) == USR_TRUE){
		emitLed(&led3,USR_TRUE);
	}else{
		emitLed(&led3,USR_FALSE);
	}

}

/*
 * Release all motor brakes and set duty to zero.
 */
void freeMotor(void){
	setDuty(&m1, 0);
	removeBrake(&m1);
	rotateMotor(&m1);

	setDuty(&m2, 0);
	removeBrake(&m2);
	rotateMotor(&m2);

	setDuty(&m3, 0);
	removeBrake(&m3);
	rotateMotor(&m3);

	setDuty(&m4, 0);
	removeBrake(&m4);
	rotateMotor(&m4);
}

/*
 * Apply motor commands: execute rotation control at 10ms intervals.
 */
void moveMotor(void){
	static uint32_t t = 0;
	if(HAL_GetTick() - t > 10){
	////////////motor1///////////

	if(strage_getter.motorEtcFlag(M1_ROTATE_WITH_BRAKE) == USR_TRUE){
		rotateMotorWithBrake(&m1);
	}else{
		rotateMotor(&m1);
	}

	////////////motor2///////////
	if(strage_getter.motorEtcFlag(M1_ROTATE_WITH_BRAKE) == USR_TRUE){
		rotateMotorWithBrake(&m2);
	}else{
		rotateMotor(&m2);
	}

	////////////motor3///////////

	if(strage_getter.motorEtcFlag(M1_ROTATE_WITH_BRAKE) == USR_TRUE){
		rotateMotorWithBrake(&m3);
	}else{
		rotateMotor(&m3);
	}

	////////////motor4///////////

	if(strage_getter.motorEtcFlag(M1_ROTATE_WITH_BRAKE) == USR_TRUE){
		rotateMotorWithBrake(&m4);
	}else{
		rotateMotor(&m4);
	}
	t = HAL_GetTick();
	}


}

void printMotorData(void){

	if(strage_getter.motorUiFlag(PRINT_M1_SENSOR) == USR_TRUE){
		int target = (strage_getter.rs485Ram(M1_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M1_ROTATE_SPEED_L);
		if(strage_getter.motorEtcFlag(M1_ROTATE_DIRECTION) == USR_FALSE){
			target *= -1;
		}
		printf("M1 tar:%d cnt:%d ",target,(int)(enc1_data.speed));
	}
	if(strage_getter.motorUiFlag(PRINT_M2_SENSOR) == USR_TRUE){
		int target = (strage_getter.rs485Ram(M2_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M2_ROTATE_SPEED_L);
		if(strage_getter.motorEtcFlag(M2_ROTATE_DIRECTION) == USR_FALSE){
			target *= -1;
		}
		printf("M2 tar:%d cnt:%d ",target,(int)(enc2_data.speed));
	}
	if(strage_getter.motorUiFlag(PRINT_M3_SENSOR) == USR_TRUE){
		int target = (strage_getter.rs485Ram(M3_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M3_ROTATE_SPEED_L);
		if(strage_getter.motorEtcFlag(M3_ROTATE_DIRECTION) == USR_FALSE){
			target *= -1;
		}
		printf("M3 tar:%d cnt:%d ",target,(int)(enc3_data.speed));
	}
	if(strage_getter.motorUiFlag(PRINT_M4_SENSOR) == USR_TRUE){
		int target = (strage_getter.rs485Ram(M4_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M4_ROTATE_SPEED_L);
		if(strage_getter.motorEtcFlag(M4_ROTATE_DIRECTION) == USR_FALSE){
			target *= -1;
		}
		printf("M4 tar:%d cnt:%d ",target,(int)(enc4_data.speed));
	}
	if(strage_getter.motorUiFlag(PRINT_MOVE) == USR_TRUE){
		printf("M1 duty:%d dir:%d ",m1_data.duty,m1_data.rotate_direction);
		printf("M2 duty:%d dir:%d ",m2_data.duty,m2_data.rotate_direction);
		printf("M3 duty:%d dir:%d ",m3_data.duty,m3_data.rotate_direction);
		printf("M4 duty:%d dir:%d",m4_data.duty,m4_data.rotate_direction);
		printf("LPF:K:%f T:%f",convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_K_H)<<8) | strage_getter.rs485Rom(LIB_LPF_K_L))
				,convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_T_H)<<8) | strage_getter.rs485Rom(LIB_LPF_T_L)));
		printf("id: %d",getIdFromSwitch());
	}
	//printf("led1:%d",strage_getter.motorUiFlag(ACTIVATE_LED1));


}

void taskSensor(void){
	taskSw(&s1);
	taskSw(&s2);
	taskSw(&s3);
	taskSw(&s4);
}

/*
 * Read switch states and combine into a 4-bit ID (S1..S4 = bits 0..3).
 */
int getIdFromSwitch(void){
	int id = 0;
	if(readSwPush(&s1) == USR_TRUE){
		id |= 0b1;
	}
	if(readSwPush(&s2) == USR_TRUE){
		id |= 0b10;
	}
	if(readSwPush(&s3) == USR_TRUE){
		id |= 0b100;
	}
	if(readSwPush(&s4) == USR_TRUE){
		id |= 0b1000;
	}
	return id;
}

/*
 * Update motor data structures with current parameters from storage (speed, brake, direction).
 */
void updateMotor(void){

	////////////motor1///////////
	m1_data.motor = &m1;
	m1_data.activate_brake = strage_getter.motorEtcFlag(M1_ACTIVATE_BRAKE);
	m1_data.brake_pwr = (strage_getter.rs485Ram(M1_BRAKE_PWR_H) << 8) | strage_getter.rs485Ram(M1_BRAKE_PWR_L);
	m1_data.duty = (strage_getter.rs485Ram(M1_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M1_ROTATE_SPEED_L);
	m1_data.rotate_direction = strage_getter.motorEtcFlag(M1_ROTATE_DIRECTION);

	setMotorParam(&m1, convertTwoByteToFloat((strage_getter.rs485Rom(M1_ADJUST_PWR_H) << 8) | strage_getter.rs485Rom(M1_ADJUST_PWR_L))
			,(strage_getter.rs485Rom(M1_LOWER_LIMIT_H)<<8) | strage_getter.rs485Rom(M1_LOWER_LIMIT_L));


	setMotorLpf(&m1, convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_K_H)<<8) | strage_getter.rs485Rom(LIB_LPF_K_L))
			,convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_T_H)<<8) | strage_getter.rs485Rom(LIB_LPF_T_L)));

	////////////motor2///////////
	m2_data.motor = &m2;
	m2_data.activate_brake = strage_getter.motorEtcFlag(M2_ACTIVATE_BRAKE);
	m2_data.brake_pwr = (strage_getter.rs485Ram(M2_BRAKE_PWR_H) << 8) | strage_getter.rs485Ram(M2_BRAKE_PWR_L);
	m2_data.duty = (strage_getter.rs485Ram(M2_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M2_ROTATE_SPEED_L);
	m2_data.rotate_direction = strage_getter.motorEtcFlag(M2_ROTATE_DIRECTION);

	setMotorParam(&m2, convertTwoByteToFloat((strage_getter.rs485Rom(M2_ADJUST_PWR_H) << 8) | strage_getter.rs485Rom(M2_ADJUST_PWR_L))
			,(strage_getter.rs485Rom(M2_LOWER_LIMIT_H)<<8) | strage_getter.rs485Rom(M2_LOWER_LIMIT_L));

	setMotorLpf(&m2, convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_K_H)<<8) | strage_getter.rs485Rom(LIB_LPF_K_L))
			,convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_T_H)<<8) | strage_getter.rs485Rom(LIB_LPF_T_L)));

	////////////motor3///////////
	m3_data.motor = &m3;
	m3_data.activate_brake = strage_getter.motorEtcFlag(M3_ACTIVATE_BRAKE);
	m3_data.brake_pwr = (strage_getter.rs485Ram(M3_BRAKE_PWR_H) << 8) | strage_getter.rs485Ram(M3_BRAKE_PWR_L);
	m3_data.duty = (strage_getter.rs485Ram(M3_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M3_ROTATE_SPEED_L);
	m3_data.rotate_direction = strage_getter.motorEtcFlag(M3_ROTATE_DIRECTION);

	setMotorParam(&m3, convertTwoByteToFloat((strage_getter.rs485Rom(M2_ADJUST_PWR_H) << 8) | strage_getter.rs485Rom(M2_ADJUST_PWR_L))
			,(strage_getter.rs485Rom(M2_LOWER_LIMIT_H)<<8) | strage_getter.rs485Rom(M2_LOWER_LIMIT_L));

	setMotorLpf(&m3, convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_K_H)<<8) | strage_getter.rs485Rom(LIB_LPF_K_L))
			,convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_T_H)<<8) | strage_getter.rs485Rom(LIB_LPF_T_L)));

	////////////motor4///////////
	m4_data.motor = &m4;
	m4_data.activate_brake = strage_getter.motorEtcFlag(M4_ACTIVATE_BRAKE);
	m4_data.brake_pwr = (strage_getter.rs485Ram(M4_BRAKE_PWR_H) << 8) | strage_getter.rs485Ram(M4_BRAKE_PWR_L);
	m4_data.duty = (strage_getter.rs485Ram(M4_ROTATE_SPEED_H) << 8) | strage_getter.rs485Ram(M4_ROTATE_SPEED_L);
	m4_data.rotate_direction = strage_getter.motorEtcFlag(M4_ROTATE_DIRECTION);

	setMotorParam(&m4, convertTwoByteToFloat((strage_getter.rs485Rom(M2_ADJUST_PWR_H) << 8) | strage_getter.rs485Rom(M2_ADJUST_PWR_L))
			,(strage_getter.rs485Rom(M2_LOWER_LIMIT_H)<<8) | strage_getter.rs485Rom(M2_LOWER_LIMIT_L));

	setMotorLpf(&m4, convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_K_H)<<8) | strage_getter.rs485Rom(LIB_LPF_K_L))
			,convertTwoByteToFloat((strage_getter.rs485Rom(LIB_LPF_T_H)<<8) | strage_getter.rs485Rom(LIB_LPF_T_L)));
}

/*
 * Apply motor settings: brake, duty cycle, and rotation direction.
 */
void setMotor(MotorMoveData *_pMotor){
	if(_pMotor->activate_brake == USR_TRUE){
		addSoftBrake(_pMotor->motor, _pMotor->brake_pwr);
	}else{
		removeBrake(_pMotor->motor);
	}
	setDuty(_pMotor->motor, _pMotor->duty);
	if(_pMotor->rotate_direction == USR_TRUE){
		setRotateDirection(_pMotor->motor, CW);
	}else{
		setRotateDirection(_pMotor->motor, CCW);
	}
}


/*
 * Motor encoder feedback control with zero-position reset (PID: P, I, D gains).
 * Returns USR_OK on success, USR_ERROR on range violations.
 * 
 */
#define INTEGRAL_DEADBAND      5
#define INTEGRAL_CLAMP_RATE    0.8

ReturnStateEnum setMotorEncoderFeedBackWithZero(MotorMoveData *_pMotor, UsrEncoder *_pEnc,
                                                const float _p, const float _i, const float _d,
                                                BoolEnum _enc_direction, EncData *_pData) {

    int rotate_count = 0;
    int64_t deff = 0;
    float d2 = 0;
    uint32_t now_time = HAL_GetTick();

    if (now_time - _pData->time > 1) {
        if (_pMotor->rotate_direction == USR_TRUE) {
            rotate_count = _pMotor->duty;
        } else {
            rotate_count = _pMotor->duty * -1;
        }

        _pData->count = readEnc(_pEnc);

        if (_enc_direction == USR_FALSE) {
            _pData->count *= -1;
        }

        deff = rotate_count - _pData->count;
        d2 = deff - _pData->deff;
        _pData->deff = deff;

        if ((rotate_count > 0 && deff < 0) || (rotate_count < 0 && deff > 0)) {
            _pData->i2 *= INTEGRAL_CLAMP_RATE;
        }
        else if (abs(deff) > INTEGRAL_DEADBAND) {
            _pData->i2 += (float)deff * _i;
        }
        else if (abs(_pData->i2) > 0.1f) {
            _pData->i2 *= INTEGRAL_CLAMP_RATE;
        }
        if (_pData->i2 > PWM_MAX_POWER) {
            _pData->i2 = PWM_MAX_POWER;
        } else if (_pData->i2 < -PWM_MAX_POWER) {
            _pData->i2 = -PWM_MAX_POWER;
        }
        if (rotate_count == 0) {
            _pData->i2 = 0;
            deff = 0;
            d2 = 0;
        }
        _pData->duty = (float)deff * _p + (float)_pData->i2 + d2 * _d;

        if (_pData->duty > PWM_MAX_POWER) {
            _pData->duty = PWM_MAX_POWER;
        } else if (_pData->duty < -PWM_MAX_POWER) {
            _pData->duty = -PWM_MAX_POWER;
        }

        if (_pData->duty > 0) {
            _pMotor->duty = _pData->duty;
            _pMotor->rotate_direction = CCW;
        } else {
            _pMotor->duty = _pData->duty * -1;
            _pMotor->rotate_direction = CW;
        }

        setMotor(_pMotor);
        resetEnc(_pEnc, ENC_RESET_VAL);
        _pData->time = HAL_GetTick();
        // TODO: エンコーダー切断時の動作追加
    }
    return USR_OK;
}


#define DT 1.0f

ReturnStateEnum setMotorEncoderFeedBackI_PD(MotorMoveData *_pMotor,UsrEncoder *_pEnc,const float _p
		,const float _i,const float _d,BoolEnum _enc_direction,EncData *_pData){

    int target_speed = 0;
    int64_t error = 0;
    float d2 = 0;

        if (_pMotor->rotate_direction == USR_TRUE) {
            target_speed = _pMotor->duty;
        } else {
            target_speed = _pMotor->duty * -1;
        }

		uint32_t enc_cnt = readEncCount(_pEnc);
		_pData->speed = (int16_t)(enc_cnt - _pData->pre_cnt);
        if (_enc_direction == USR_FALSE) {
            _pData->speed *= -1;
        }
		_pData->pre_cnt = enc_cnt;
		_pData->speed = (int)((float)_pData->speed * 0.8 + (float)_pData->pre_speed * 0.2);
        error = (target_speed - _pData->speed);
        d2 = (_pData->speed - _pData->pre_speed) / DT;
        _pData->error = error;
        _pData->pre_speed = _pData->speed;


        if ((target_speed > 0 && error < 0) || (target_speed < 0 && error > 0)) {
            _pData->i2 *= INTEGRAL_CLAMP_RATE;
        }
        else if (llabs(error) > INTEGRAL_DEADBAND) {
            _pData->i2 += (float)error * _i * DT;
        }
        else if (llabs(_pData->i2) > 0) {
            _pData->i2 *= INTEGRAL_CLAMP_RATE;
        }

        if (_pData->i2 > PWM_MAX_POWER) {
            _pData->i2 = PWM_MAX_POWER;
        } else if (_pData->i2 < -PWM_MAX_POWER) {
            _pData->i2 = -PWM_MAX_POWER;
        }

        if (target_speed == 0) {
            _pData->i2 = 0;
            error = 0;
            d2 = 0;
        }
        _pData->duty = (float)_pData->i2 - (float)_pData->speed * _p - d2 * _d;

        if((target_speed > 0 && _pData->duty < 0) || (target_speed < 0 && _pData->duty > 0)){
        	_pData->duty = 0;
        }

        if (_pData->duty > PWM_MAX_POWER) {
            _pData->duty = PWM_MAX_POWER;
        } else if (_pData->duty < -PWM_MAX_POWER) {
            _pData->duty = -PWM_MAX_POWER;
        }

        if (_pData->duty > 0) {
            _pMotor->duty = _pData->duty;
            _pMotor->rotate_direction = CCW;
        } else {
            _pMotor->duty = _pData->duty * -1;
            _pMotor->rotate_direction = CW;
        }

        setMotor(_pMotor);
        // TODO: エンコーダー切断時の動作追加
    return USR_OK;
}

ReturnStateEnum setMotorEncoderFeedBack(MotorMoveData *_pMotor,UsrEncoder *_pEnc,const float _p
		,const float _i,const float _d,BoolEnum _enc_direction,EncData *_pData){

	int rotate_count = 0;
	int64_t deff = 0;
	float d2 = 0;
	uint32_t now_time = HAL_GetTick();
	if(now_time - _pData->time > PID_UPDATE_MS){
		_pData->time = now_time;
		if(_pMotor->rotate_direction == USR_TRUE){
			rotate_count = _pMotor->duty;
		}else{
			rotate_count = _pMotor->duty * -1;
		}
		_pData->count = readEnc(_pEnc);
		if(_enc_direction == USR_FALSE){
			_pData->count *= -1;
		}
		deff = rotate_count - _pData->count;
		d2 = deff - _pData->deff;
		_pData->deff = deff;
		_pData->i2 += (float)deff*_i;
		if(_pData->i2 > PWM_MAX_POWER){
			_pData->i2 = PWM_MAX_POWER;
		}else if(_pData->i2 < -PWM_MAX_POWER){
			_pData->i2 = -PWM_MAX_POWER;
		}
		if(rotate_count == 0){
			_pData->i2 = 0;
		}
		_pData->duty = (float)deff*_p + (float)_pData->i2 + d2*_d;
		if(_pData->duty > PWM_MAX_POWER){
			_pData->duty = PWM_MAX_POWER;
		}else if(_pData->duty < -PWM_MAX_POWER){
			_pData->duty = -PWM_MAX_POWER;
		}
		if(_pData->duty > 0){
			_pMotor->duty = _pData->duty;
			_pMotor->rotate_direction = CCW;
		}else{
			_pMotor->duty = _pData->duty * -1;
			_pMotor->rotate_direction = CW;
		}
		setMotor(_pMotor);
		resetEnc(_pEnc, ENC_RESET_VAL);

		//TODO:エンコーダー切断時の動作の追加
	}
	return USR_OK;
}
