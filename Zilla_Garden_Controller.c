/*
 * There are 8 Thermistors on this board
 */

#include <Zilla_Garden_Controller.h>
extern CAN_HandleTypeDef hcan;
extern I2C_HandleTypeDef hi2c1;
uint8_t Command = 0;
uint8_t TxData[1];
uint8_t RxData[1];
uint8_t VD_Data[1];
CAN_TxHeaderTypeDef TxHeader;
CAN_RxHeaderTypeDef RxHeader;
uint32_t TxMailbox;
uint8_t NewDataFlag = 0;
uint8_t Hour = 0;
uint8_t Minutes = 0;
uint8_t Seconds = 0;
uint8_t AirPumpStatusFlag1 = 0;
uint8_t AirPumpStatusFlag2 = 0;
uint8_t AirPumpStatusFlag3 = 0;
uint8_t AirPumpStatusFlag4 = 0;
uint8_t WaterPumpStatusFlag1 = 0;
uint8_t WaterPumpStatusFlag2 = 0;
uint8_t WaterPumpStatusFlag3 = 0;
uint8_t WaterPumpStatusFlag4 = 0;
uint8_t var;

uint8_t Zilla_PCF8563_GetSeconds(){
	uint8_t data;
	HAL_I2C_Mem_Read(&hi2c1, PCF8563_ADDRESS << 1, PCF8563_SECONDS_REGISTER, 1, &data, 1, 100);
	data = ((data & 0xF0) >> 4) * 10 + (data & 0x0F);
	data = data - 80;


return data;

}

uint8_t Zilla_PCF8563_GetHour(){
	uint8_t data;
	HAL_I2C_Mem_Read(&hi2c1, PCF8563_ADDRESS << 1, PCF8563_HOURS_REGISTER, 1, &data, 1, 100);
	data = data & 0x3f;
return data;

}

uint8_t Zilla_PCF8563_GetMinute(){
	uint8_t data;
	HAL_I2C_Mem_Read(&hi2c1, PCF8563_ADDRESS << 1, PCF8563_MINUTES_REGISTER, 1, &data, 1, 100);
	//data = ((data & 0xF0) >> 4) * 10 + (data & 0x0F);
	//data = data & 0x7f;
	//data = data - 80;
    data &= 0x7F; // mask unused bit 7
    return ((data >> 4) * 10) + (data & 0x0F);

	return data;

}

void Zilla_Set_Time(uint8_t hourMilitary, uint8_t minute) {
	zilla_i2c_write(PCF8563_ADDRESS, PCF8563_MINUTES_REGISTER, minute);
	zilla_i2c_write(PCF8563_ADDRESS, PCF8563_HOURS_REGISTER, hourMilitary);
}

void Zilla_Activate_Camera1() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, SET);
}

void Zilla_Disable_Camera1() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, RESET);
}

void Zilla_Activate_Ambient_Lighting() {
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, SET);
}

void Zilla_Disable_Ambient_Lighting() {
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, SET);
}

void Zilla_Activate_Air_Pumps1(uint8_t half_minutes) {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, SET);
	for (var = 0; var < half_minutes; ++var) {
		HAL_Delay(30000);
	}
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET);
	return;
}

void Zilla_Activate_Air_Pumps2(uint8_t half_minutes) {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, SET);
	for (var = 0; var < half_minutes; ++var) {
		HAL_Delay(30000);
	}
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, RESET);
	return;
}

void Zilla_Disable_Air_Pumps1() {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET);
}

void Zilla_Disable_Air_Pumps2() {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, RESET);
}

void Zilla_Activate_Water_Pumps1(uint8_t half_minutes) {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, SET);
	for (var = 0; var < half_minutes; ++var) {
		HAL_Delay(30000);
	}
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, RESET);
	return;
}

void Zilla_Activate_Water_Pumps2(uint8_t half_minutes) {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, SET);
	for (var = 0; var < half_minutes; ++var) {
		HAL_Delay(30000);
	}
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, RESET);
	return;
}

void Zilla_Activate_Water_Pumps3(uint8_t half_minutes) {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, SET);
	for (var = 0; var < half_minutes; ++var) {
		HAL_Delay(30000);
	}
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, RESET);
	return;
}

void Zilla_Activate_Water_Pumps4(uint8_t half_minutes) {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, SET);
	for (var = 0; var < half_minutes; ++var) {
		HAL_Delay(30000);
	}
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET);
	return;
}

void Zilla_Disable_Water_Pumps1() {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, RESET);
}

void Zilla_Disable_Water_Pumps2() {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, RESET);
}

void Zilla_Disable_Water_Pumps3() {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, RESET);
}

void Zilla_Disable_Water_Pumps4() {
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET);
}

void Zilla_Broadcast_Hour(uint8_t hour) {
	TxHeader.DLC = 1; //Data length
	TxHeader.IDE = CAN_ID_STD;
	TxHeader.RTR = CAN_RTR_DATA;
	TxHeader.StdId = Device_CAN_ID;  //ID of device

	TxData[0] = 100;
	TxData[1] = 10;
	HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox);
}

void Zilla_Garden_Controller_Init() {
	//  HAL_CAN_Init(&hcan);
	HAL_CAN_Start(&hcan);
	HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
	HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO1_MSG_PENDING);
	;
}

void Zilla_CAN_ActivateNotification() {
	HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);

}

void zilla_i2c_write(uint8_t device_address, uint8_t register_pointer,
		uint8_t register_value) //Made static so its only valid ion this file, and does not conflict if zilla functions are used in main code
{
	uint8_t data[2];

	data[0] = register_pointer;     // 0x0C in your example
	data[1] = register_value;       // LSB byte of 16bit data

	HAL_I2C_Master_Transmit(&hi2c1, device_address << 1, data, 2, 100); // data is the start pointer of our array
}

void Zilla_CAN_Transmit_Test() {
	TxHeader.DLC = 1; //Data length
	TxHeader.IDE = CAN_ID_STD;
	TxHeader.RTR = CAN_RTR_DATA;
	TxHeader.StdId = Device_CAN_ID;  //ID of device

	TxData[0] = 100;
	TxData[1] = 10;
	HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox);

}

void VD_Send_CAN_Command() {
	TxHeader.DLC = 1; //Data length
	TxHeader.IDE = CAN_ID_STD;
	TxHeader.RTR = CAN_RTR_DATA;
	TxHeader.StdId = Device_CAN_ID;  //ID of device

	HAL_CAN_AddTxMessage(&hcan, &TxHeader, VD_Data, &TxMailbox);

}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {

	HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData);
	if (RxHeader.DLC == 1) {

	}
}

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan) {

	HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &RxHeader, RxData);
	if (RxHeader.DLC == 1) {

	}
}

