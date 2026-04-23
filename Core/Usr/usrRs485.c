/*
 * rs485.c
 *
 *  Created on: Mar 12, 2025
 *      Author: fryuk
 */

#include "usrRs485.h"
#include "usrIo.h"
#include "usrStrage.h"
/******data******/

int crc8_table[ 256 ] = {
    0x00, 0x85, 0x8F, 0x0A, 0x9B, 0x1E, 0x14, 0x91,
    0xB3, 0x36, 0x3C, 0xB9, 0x28, 0xAD, 0xA7, 0x22,
    0xE3, 0x66, 0x6C, 0xE9, 0x78, 0xFD, 0xF7, 0x72,
    0x50, 0xD5, 0xDF, 0x5A, 0xCB, 0x4E, 0x44, 0xC1,
    0x43, 0xC6, 0xCC, 0x49, 0xD8, 0x5D, 0x57, 0xD2,
    0xF0, 0x75, 0x7F, 0xFA, 0x6B, 0xEE, 0xE4, 0x61,
    0xA0, 0x25, 0x2F, 0xAA, 0x3B, 0xBE, 0xB4, 0x31,
    0x13, 0x96, 0x9C, 0x19, 0x88, 0x0D, 0x07, 0x82,

    0x86, 0x03, 0x09, 0x8C, 0x1D, 0x98, 0x92, 0x17,
    0x35, 0xB0, 0xBA, 0x3F, 0xAE, 0x2B, 0x21, 0xA4,
    0x65, 0xE0, 0xEA, 0x6F, 0xFE, 0x7B, 0x71, 0xF4,
    0xD6, 0x53, 0x59, 0xDC, 0x4D, 0xC8, 0xC2, 0x47,
    0xC5, 0x40, 0x4A, 0xCF, 0x5E, 0xDB, 0xD1, 0x54,
    0x76, 0xF3, 0xF9, 0x7C, 0xED, 0x68, 0x62, 0xE7,
    0x26, 0xA3, 0xA9, 0x2C, 0xBD, 0x38, 0x32, 0xB7,
    0x95, 0x10, 0x1A, 0x9F, 0x0E, 0x8B, 0x81, 0x04,

    0x89, 0x0C, 0x06, 0x83, 0x12, 0x97, 0x9D, 0x18,
    0x3A, 0xBF, 0xB5, 0x30, 0xA1, 0x24, 0x2E, 0xAB,
    0x6A, 0xEF, 0xE5, 0x60, 0xF1, 0x74, 0x7E, 0xFB,
    0xD9, 0x5C, 0x56, 0xD3, 0x42, 0xC7, 0xCD, 0x48,
    0xCA, 0x4F, 0x45, 0xC0, 0x51, 0xD4, 0xDE, 0x5B,
    0x79, 0xFC, 0xF6, 0x73, 0xE2, 0x67, 0x6D, 0xE8,
    0x29, 0xAC, 0xA6, 0x23, 0xB2, 0x37, 0x3D, 0xB8,
    0x9A, 0x1F, 0x15, 0x90, 0x01, 0x84, 0x8E, 0x0B,

    0x0F, 0x8A, 0x80, 0x05, 0x94, 0x11, 0x1B, 0x9E,
    0xBC, 0x39, 0x33, 0xB6, 0x27, 0xA2, 0xA8, 0x2D,
    0xEC, 0x69, 0x63, 0xE6, 0x77, 0xF2, 0xF8, 0x7D,
    0x5F, 0xDA, 0xD0, 0x55, 0xC4, 0x41, 0x4B, 0xCE,
    0x4C, 0xC9, 0xC3, 0x46, 0xD7, 0x52, 0x58, 0xDD,
    0xFF, 0x7A, 0x70, 0xF5, 0x64, 0xE1, 0xEB, 0x6E,
    0xAF, 0x2A, 0x20, 0xA5, 0x34, 0xB1, 0xBB, 0x3E,
    0x1C, 0x99, 0x93, 0x16, 0x87, 0x02, 0x08, 0x8D,
};
typedef enum{
	INIT_RAM = 2,
	INIT_ROM,
	READ_DATA,//1:リターンパケットを要求するか0:書き込むのか
}Rs485FlagEnum;

typedef struct{
	int rd_ptr;
	uint8_t rx_buff[RS485_BUFF_LEN];
	UART_HandleTypeDef *pHuart;
}Rs485Dma;

typedef enum{
	SHORT_PACKET,
	LONG_PACKET,
	ERROR_PACKET,
}Rs485Id;

Rs485Dma rs485_dma;

//uint8_t RxBuff[RS485_BUFF_LEN] = {0};

//////flag//////
BoolEnum is_connected = USR_FALSE;
//////prottype//////
Rs485Id detectId(const int _target_id, const int _source_id);
int serialReadDma(Rs485Dma *_pDma);
int getCrc8(int *_pData, const int _start, const int _end);
BoolEnum getRs485Flag(const int _flags, Rs485FlagEnum _flag);
int getByteBit(const int _byte, const int _bit_index);
ReturnStateEnum decodeCobs(int *_pDecodedLength, int *_pDecoded, const int _decoded_max, int *_pEncoded, const int _encoded_len);
ReturnStateEnum encodeCobs(int *_pEncodedLength, int *_pEncoded, const int _encoded_max, int *_pSource, const int _source_len);
void initRs485(void);
ReturnStateEnum taskRs485(const uint32_t _timeout_ms);
ReturnStateEnum getSerialUntilZero(int *_pLength, int *_pBuffer, const int _buffer_max, const uint32_t _timeout_ms);
ReturnStateEnum getSerialUntilZeroWithDma(int *_pLength, int *_pBuffer, const int _buffer_max);
ReturnStateEnum decodeData(int *_pLength, int *_pDest, const int _dest_max, int *_pSrc, const int _src_len);
ReturnStateEnum readData(int *_pPacket, const int _packet_len, const int _packet_id);
void clearLen(int *_pBuffer, const int _len);
///////////////////
int serialReadDma(Rs485Dma *_pDma){
	int data = -1;
	int dma_write_len = ((RS485_BUFF_LEN - _pDma->pHuart->hdmarx->Instance->NDTR) % RS485_BUFF_LEN);
	if(_pDma->rd_ptr != dma_write_len) {
		data = (int)_pDma->rx_buff[_pDma->rd_ptr++];
		_pDma->rd_ptr %= RS485_BUFF_LEN;
	}
	return data;
}

/*
 * Read a single byte from the circular DMA receive buffer.
 * Returns the byte value (0-255) if available, or -1 if no new data.
 * Advances the internal read pointer on success.
 */

int getCrc8(int *_pData, const int _start, const int _end){
	int crc8 = 0;
	for(int i = _start; i <= _end; i++){
		crc8 = crc8_table[ crc8 ^ (~_pData[i] & 0xFF)];
	}
	return crc8;
}

/*
 * Calculate CRC-8 over an integer buffer range.
 * _pData: pointer to data (each element treated as a byte)
 * _start/_end: inclusive range indexes
 * Returns computed CRC-8 value.
 */

BoolEnum getRs485Flag(const int _flags, Rs485FlagEnum _flag){
	if(getByteBit(_flags, (int)_flag) == 1){
		return USR_TRUE;
	}
	return USR_FALSE;
}

/*
 * Test whether a specific flag bit is set in _flags.
 * Returns USR_TRUE if the bit is 1, otherwise USR_FALSE.
 */

int getByteBit(const int _byte, const int _bit_index){
	if(_bit_index > 7){
		return INT_ERROR;
	}
	return (_byte >> _bit_index) & 0b1;
}

/*
 * Return the value of a single bit in a byte.
 * _bit_index must be 0..7. Returns 0 or 1 on success, INT_ERROR for invalid index.
 */

ReturnStateEnum decodeCobs(int *_decoded_length, int *_decoded, const int _decoded_max, int *_encoded, const int _encoded_len){
	if(_encoded_len > _decoded_max + 2){
		for(int i = 0; i < _decoded_max; i++){
			_decoded[i] = 0;
		}
		*_decoded_length = 0;
		return USR_ERROR;
	}
	int next_zero = _encoded[0];
	for(int i = 1; i < _encoded_len - 1; i++){
		if(i == next_zero){
			next_zero += _encoded[i];
			_decoded[i - 1] = 0;
		}else{
			_decoded[i - 1] = _encoded[i];
		}
	}
	*_decoded_length = _encoded_len - 2;
	return USR_OK;
}

/*
 * Decode COBS-encoded data.
 * _encoded: input encoded buffer, _encoded_len: its length
 * _decoded: output buffer, _decoded_max: maximum elements
 * _decoded_length will be set to number of decoded bytes on success.
 * Returns USR_OK on success, USR_ERROR on failure.
 */

ReturnStateEnum encodeCobs(int *_encoded_length, int *_encoded, const int _encoded_max, int *_source, const int _source_len){
	if(_source_len + 2 > _encoded_max){
		for(int i = 0; i < _encoded_max; i++){
			_encoded[i] = 0;
		}
		*_encoded_length = 0;
		return USR_ERROR;
	}
	for(int i = 0; i < _source_len; i++){
	  _encoded[i+1] = _source[i];
	}
	int i2 = 0;
	for(int i = _source_len; i >= 0; i--){
		i2++;
	    if(_encoded[i] == 0){
	      _encoded[i] = i2;
	      i2 = 0;
	    }
	}
	*_encoded_length = _source_len + 2;
	return USR_OK;

}

/*
 * Encode data using COBS into _encoded buffer.
 * _source/_source_len are the input payload. _encoded_length is set on success.
 * Returns USR_OK on success, USR_ERROR if encoded buffer is too small.
 */

/******initRs485******/
void initRs485(void){
	rs485_dma.pHuart = &huart3;
	rs485_dma.rd_ptr = 0;
	memset(rs485_dma.rx_buff,0, RS485_BUFF_LEN);
	__HAL_UART_DISABLE_IT(rs485_dma.pHuart, UART_IT_PE);
	__HAL_UART_DISABLE_IT(rs485_dma.pHuart, UART_IT_ERR);
	HAL_UART_Receive_DMA(rs485_dma.pHuart, rs485_dma.rx_buff, RS485_BUFF_LEN);
}

/*
 * Initialize RS-485 DMA reception on the configured UART.
 * Sets up the DMA circular buffer and disables UART error/PE interrupts.
 */
/******taskRs485******/

Rs485Id detectId(const int _target_id, const int _source_id){
	if(_source_id == LONG_PACKET_ID){
		return LONG_PACKET;
	}else if(_target_id != _source_id){
		return ERROR_PACKET;
	}
	return SHORT_PACKET;
}

/*
 * Determine whether a received packet is SHORT_PACKET, LONG_PACKET or ERROR_PACKET.
 * _target_id: id from incoming packet, _source_id: this device's configured id.
 */
ReturnStateEnum taskRs485(const uint32_t _timeout_ms){
	int pReceive_data[SERIAL_RECEIVE_LENGTH + 3] = {0};
	int pDecode_data[SERIAL_RECEIVE_LENGTH];
	int receive_length = 0;
	int decode_length = 0;
	uint32_t now_time = HAL_GetTick();
	static BoolEnum is_receive = USR_FALSE;
	static uint32_t receive_time = 0;
	ReturnStateEnum serial_flag = getSerialUntilZeroWithDma(&receive_length, pReceive_data, SERIAL_RECEIVE_LENGTH + 3);
	ReturnStateEnum decode_flag = decodeData(&decode_length, pDecode_data, SERIAL_RECEIVE_LENGTH, pReceive_data, receive_length);
	Rs485Id id = detectId(pDecode_data[ID_POS],strage_getter.systemData(ID));

	if(serial_flag == USR_ERROR || decode_flag == USR_ERROR || id == ERROR_PACKET){
		is_receive = USR_FALSE;
	}else{
		receive_time = now_time;
		is_receive = USR_TRUE;
	}
	if(now_time - receive_time > RECEIVE_ERROR_MS && is_receive == USR_FALSE){
		is_connected = USR_FALSE;
		strage_initializer.rs485Ram();
		return USR_ERROR;
	}else{
		is_connected = USR_TRUE;
	}
	if(is_receive == USR_FALSE){//先でタイムアウトしたら、ここで処理が終わるのでstrageは変化しない。
		return USR_ERROR;
	}

	ReturnStateEnum read_flag = readData(pDecode_data, decode_length, id);
	return read_flag;


}

/*
 * Main RS-485 task: read a packet (via DMA), decode and validate it,
 * update connection status and dispatch the packet for handling.
 * Returns USR_OK when packet processed successfully, USR_ERROR otherwise.
 */
////////////rs485state////////////
BoolEnum isRs485Connected(void){
	return is_connected;
}

/*
 * Return current RS-485 connection status (true if recently received packets).
 */
/******rs485******/

ReturnStateEnum getSerialUntilZero(int *_length,int *_buffer,const int _buffer_max,const uint32_t _timeout_ms){
	uint8_t rcv_data = 1;
	clearLen(_buffer,_buffer_max);
	HAL_StatusTypeDef rcv_status = HAL_OK;
	for(*_length = 0; *_length< _buffer_max && rcv_data != 0 && rcv_status == HAL_OK; (*_length)++){
		rcv_status = HAL_UART_Receive(RS_485.huart, &rcv_data, 1, _timeout_ms);
		_buffer[*_length] = (int)rcv_data;
	}
	if(rcv_status != HAL_OK || _buffer[*_length] != 0){
		return USR_ERROR;
	}
	return USR_OK;
}

/*
 * Block and read bytes from UART until a zero byte (terminator) is received
 * or until buffer is full or timeout occurs.
 * On success sets *_length including the terminating zero and returns USR_OK.
 */

ReturnStateEnum getSerialUntilZeroWithDma(int *_length,int *_buffer,const int _buffer_max){
	BoolEnum is_received = USR_FALSE;
	int rcv_data = 1;
	static int i = 0;

	clearLen(_buffer,_buffer_max);
	static int pData[RS485_BUFF_LEN] = {0};
	while(1){//i < RS485_BUFF_LEN && i< _buffer_max
		rcv_data = serialReadDma(&rs485_dma);
		//printf("%d ",rcv_data);
		if(rcv_data == -1){
			break;
		}
		pData[i] = rcv_data;
		i++;
		if(rcv_data == 0){
			if(i < RS485_BUFF_LEN && i < _buffer_max){
				for(int i2 = 0; i2 < i; i2++){
					_buffer[i2] = pData[i2];
				}
				*_length = i;
				is_received = USR_TRUE;
			}
			i = 0;

		}
	}
	if(is_received == USR_TRUE){
		return USR_OK;
	}
	*_length = 0;
	return USR_ERROR;
}

/*
 * Read bytes from the DMA circular buffer until a zero terminator is found.
 * Copies the packet into _buffer and sets *_length. Returns USR_OK on success.
 */

ReturnStateEnum decodeData(int *_length,int *_dest,const int _dest_max,int *_src,const int _src_len){
	if(_src_len < 3){
		return USR_ERROR;
	}
	int pData[SERIAL_RECEIVE_LENGTH] = {0};
	int data_length = 0;
	ReturnStateEnum cobs_flag = decodeCobs(&data_length, pData, _dest_max, _src, _src_len);
	int checksum_pos = data_length - 1;
	if(getCrc8(pData, 0, checksum_pos - 1) != pData[checksum_pos] || cobs_flag == USR_ERROR){
		return USR_ERROR;
	}
	for(int i = 0; i < checksum_pos; i++){
		_dest[i] = pData[i];
	}
	*_length = checksum_pos;
	return USR_OK;
}

/*
 * Decode a received COBS packet and verify its CRC.
 * On success fills _dest with payload (without CRC) and sets *_length.
 */

ReturnStateEnum sendReturnPacket(BoolEnum to_ram ,const int _adress,const int _length){
	int pSend_data[SERIAL_SEND_LENGTH + 1] = {0};
	int pEncode_data[SERIAL_SEND_LENGTH + 3] = {0};
	uint8_t pEncode_data2[SERIAL_SEND_LENGTH + 3] = {0};
	int encode_len = 0;
	pSend_data[ID_POS] = strage_getter.systemData(ID);
	pSend_data[FLAG_POS] = 0;//////////////////////////
	pSend_data[ADDRESS_POS] = _adress;
	pSend_data[LENGTH_POS] = _length;
	if(to_ram == USR_TRUE){
		for(int i = 0; i < _length; i++){
			pSend_data[DATA_HEAD_POS + i] = strage_getter.rs485Ram((Rs485RamEnum)(i + _adress));
		}
	}else{
		for(int i = 0; i < _length; i++){
			pSend_data[DATA_HEAD_POS + i] = strage_getter.rs485Rom((Rs485RomEnum)(i + _adress));
		}
	}
	int crc8 = getCrc8(pSend_data, 0, DATA_HEAD_POS + _length - 1);
	pSend_data[DATA_HEAD_POS + _length] = crc8;
	encodeCobs(&encode_len, pEncode_data, SERIAL_SEND_LENGTH + 3, pSend_data, SERIAL_SEND_LENGTH + 1);
	for(int i = 0; i < encode_len; i++){
		pEncode_data2[i] = pEncode_data[i];
	}
	HAL_UART_Transmit(RS_485.huart, pEncode_data2, encode_len, 10);
	return USR_OK;
}

/*
 * Build and transmit a response packet containing _length bytes starting at _adress.
 * If to_ram is true the bytes come from RAM storage, otherwise ROM storage.
 * The ROM strage is not implemented yet, so this function uses RAM for both cases.
 */

ReturnStateEnum readData(int *_packet,const int _packet_len,const int _packet_id){
	int flag = _packet[FLAG_POS];
	if(_packet_id == SHORT_PACKET && getRs485Flag(flag, READ_DATA) == USR_TRUE){//データ読み出し//TODO
		int adress = _packet[ADDRESS_POS];
		int length = _packet[LENGTH_POS];
		sendReturnPacket(flag,adress, length);
		return USR_OK;
	}else if(_packet_id == SHORT_PACKET && getRs485Flag(flag, READ_DATA) == USR_FALSE){//データ
		if(getRs485Flag(flag, INIT_RAM) == USR_TRUE){
			strage_initializer.rs485Ram();
		}
		if(getRs485Flag(flag, INIT_ROM) == USR_TRUE){
			strage_initializer.rs485Rom();
		}
		int adress = _packet[ADDRESS_POS];
		int length = _packet[LENGTH_POS];
		if(adress + length > RS485_RAM_LENGTH+RS485_ROM_LENGTH){
			return USR_ERROR;
		}
		//printf("receive");
		for(int i = 0; i < length; i++){
			if(i + adress < RS485_ROM_LENGTH){
				strage_setter.rs485Rom((Rs485RomEnum)(i + adress),_packet[DATA_HEAD_POS + i]);
			}else{
			strage_setter.rs485Ram((Rs485RamEnum)(i + adress - RS485_ROM_LENGTH),_packet[DATA_HEAD_POS + i]);
			}
		}
	
/*
		if(getRs485Flag(flag, TO_RAM) == USR_TRUE){//ramに書き込むかromに書き込むか
			if(adress + length > RS485_RAM_LENGTH){
				return USR_ERROR;
			}
			for(int i = 0; i < length; i++){
				strage_setter.rs485Ram((Rs485RamEnum)(i + adress),_packet[DATA_HEAD_POS + i]);
			}
		}else{
			if(adress + length > RS485_ROM_LENGTH){
				return USR_ERROR;
			}
			for(int i = 0; i < length; i++){
				strage_setter.rs485Rom((Rs485RomEnum)(i + adress),_packet[DATA_HEAD_POS + i]);
			}
		}
		*/
		return USR_OK;
	}else if(_packet_id == LONG_PACKET){//データ書き込み//TODO

	}
	return USR_ERROR;
}

/*
 * Handle a decoded packet based on its type (short or long).
 * For short packets performs read or write operations into storage.
 * Returns USR_OK on success or USR_ERROR on invalid requests.
 */




void clearLen(int *_buffer,const int _len){
	for(int i = 0; i < _len; i++){
		_buffer[i] = 0;
	}
}

/*
 * Set _len elements of _buffer to zero.
 */
