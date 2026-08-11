/*
 * pca9685.c
 *
 *  Created on: Jul 21, 2025
 *      Author: conno
 */
#include "pca9685.h"

void PCA9685_Init(PCA9685* PCA, I2C_HandleTypeDef* handler)
{

	PCA->freq =330;
	PCA->i2cHandler = handler;
	uint8_t buffer[2];

	buffer[0] = PCA9685_MODE1;
	buffer[1] = 0x30;

	HAL_StatusTypeDef status;

	status = HAL_I2C_Master_Transmit(handler,  PCA9685_ADDR, buffer, 2, 100);

	uint8_t prescaler = ((INTERNAL_FREQUENCY_OSCILLATOR / (PCA->freq*4096))) - 1;

	buffer[0] = PCA9685_PRESCALE;
	buffer[1] = prescaler;

	status = HAL_I2C_Master_Transmit(handler,  PCA9685_ADDR, buffer, 2, 100);

	buffer[0] = PCA9685_MODE1;
	buffer[1] = 0xA0;

	status = HAL_I2C_Master_Transmit(handler,  PCA9685_ADDR, buffer, 2, 100);

	return;
}



void PCA9685_SetDutyCycle(PCA9685* PCA, PCA9685ChannelIDs channel, uint8_t duty)
{

	uint16_t upper = 2500;
	uint16_t lower = 500;

	float cycleToTime = (duty - 0) * (upper - lower) / (100 - 0) + lower;
	float timePercentage = (cycleToTime/3030);
	uint8_t actualCycle = timePercentage*100;
	uint16_t onCount = 0;
	uint16_t offCount = (uint16_t)((actualCycle * 4096) / 100);


	uint8_t buffer[4];

	buffer[0] = onCount & 0xFF;
	buffer[1] = (onCount >> 8) & 0x0F;
	buffer[2] = offCount & 0xFF;
	buffer[3] = (offCount >> 8) & 0x0F;

	uint8_t channelAddress = (uint8_t)&SelectChannel[channel];

	HAL_I2C_Mem_Write(PCA->i2cHandler, PCA9685_ADDR, channelAddress, I2C_MEMADD_SIZE_8BIT, buffer, 4, HAL_MAX_DELAY);

}
