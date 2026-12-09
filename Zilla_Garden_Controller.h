#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_can.h"
//#include "stm32f4xx_hal.h"
//#include "stm32f4xx_hal_gpio.h"

//Address for chip
#define Device_CAN_ID 0x1D7
#define PCF8563_ADDRESS 0x51
#define PCF8563_CONTROL1_REGISTER 0x00
#define PCF8563_CONTROL2_REGISTER 0x01
#define PCF8563_SECONDS_REGISTER 0x02
#define PCF8563_MINUTES_REGISTER 0x03
#define PCF8563_HOURS_REGISTER 0x04
#define PCF8563_DAYS_REGISTER 0x05
#define PCF8563_WEEKDAYS_REGISTER 0x06
#define PCF8563_MONTHS_REGISTER 0x07
#define PCF8563_YEARS_REGISTER 0x08
#define PCF8563_MINUTE_ALARM_REGISTER 0x09
#define PCF8563_HOUR_ALARM_REGISTER 0x0A
#define PCF8563_DAY_ALARM_REGISTER 0x0B

uint8_t Zilla_PCF8563_GetHour();
uint8_t Zilla_PCF8563_GetMinute();
uint8_t Zilla_PCF8563_GetSeconds();
void Zilla_Set_Time(uint8_t hourMilitary, uint8_t minute);
void Zilla_Voice_Detector_Recieve_Data();
void VD_Send_CAN_Command();
void VD_Init();
void Zilla_Activate_Camera1();
void Zilla_Disable_Camera1();
void Zilla_Activate_Ambient_Lighting();
void Zilla_Disable_Ambient_Lighting();
void Zilla_Activate_Air_Pumps1(uint8_t half_minutes);
void Zilla_Activate_Air_Pumps2(uint8_t half_minutes);
void Zilla_Disable_Air_Pumps1();
void Zilla_Disable_Air_Pumps2();
void Zilla_Activate_Water_Pumps1(uint8_t half_minutes);
void Zilla_Activate_Water_Pumps2(uint8_t half_minutes);
void Zilla_Activate_Water_Pumps3(uint8_t half_minutes);
void Zilla_Activate_Water_Pumps4(uint8_t half_minutes);
void Zilla_Disable_Water_Pumps1();
void Zilla_Disable_Water_Pumps2();
void Zilla_Disable_Water_Pumps3();
void Zilla_Disable_Water_Pumps4();

void zilla_i2c_write(uint8_t device_address, uint8_t register_pointer, uint8_t register_value); //Made static so its only valid ion this file, and does not conflict if zilla functions are used in main code
//void zilla_i2c_read(uint8_t device_address, uint8_t register_hex, uint8_t receive_array);



/*Command List
 * Write/Read Address - Register - Command
 * Write Address - Outputs(1-8) - On/Off (0/1): Writes output States
 * Write Address - Register(9) - On/Off (0/1): Writes hour
 * Write Address - Register(9) - On/Off (0/1): Writes minute
 * Write Address - Register(9) - On/Off (0/1): Writes hour
 *
 */
