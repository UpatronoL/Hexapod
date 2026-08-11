/*
 * pca9685.h
 *
 *  Created on: Jul 21, 2025
 *      Author: conno
 */

#ifndef INC_PCA9685_H_
#define INC_PCA9685_H_

#include "stm32g4xx_hal.h"


typedef struct
{
	uint16_t freq;
	I2C_HandleTypeDef* i2cHandler;


} PCA9685;


typedef enum
{
	CH0,
	CH1,
	CH2,
	CH3,
	CH4,
	CH5,
	CH6,
	CH7,
	CH8,
	CH9,
	CH10,
	CH11,
	CH12,
	CH13,
	CH14,
	CH15
} PCA9685ChannelIDs;

typedef struct
{
	uint8_t LED_ON_L;
	uint8_t LED_ON_H;
	uint8_t LED_OFF_L;
	uint8_t LED_OFF_H;
} Channels;

#define PCA9685_ADDR 		   (0x40<<1)

#define PCA9685_MODE1          0x00
#define PCA9685_MODE2          0x01

#define PCA9685_SUBADR1        0x02
#define PCA9685_SUBADR2        0x03
#define PCA9685_SUBADR3        0x04

#define PCA9685_ALLCALLADR     0x05

#define SelectChannel ((Channels*)0x06)

#define PCA9685_PRESCALE       0xFE

#define PCA9685_TESTMODE       0xFF

#define INTERNAL_FREQUENCY_OSCILLATOR 25000000

#define PCA9685_PRESCALE_MIN 3
#define PCA9685_PRESCALE_MAX 255

void PCA9685_Init(PCA9685* PCA, I2C_HandleTypeDef* handler);

void PCA9685_SetDutyCycle(PCA9685* PCA, PCA9685ChannelIDs channel, uint8_t dutyCycle);

#endif /* INC_PCA9685_H_ */
