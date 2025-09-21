/*
MAX30105.c

This is the library to configure and read out the MAX30105 particle sensor.
This library functions are inspired from the arduino Library written by
SparkFun Electronics <techsupport@sparkfun.com>

The original library can be found here:
https://github.com/sparkfun/SparkFun_MAX3010x_Sensor_Library

Autor: Gion-Pol Catregn (HTW Chur)
Version: 1.0
Changes:
16.03.20 First Version.
*/

/********************************************************************************************/
/* Includes                                                                                 */
/********************************************************************************************/

#include "main.h"
#include <stdio.h>
#include <string.h>
#include "i2c.h"

/********************************************************************************************/
/* Constants                                                                               */
/********************************************************************************************/

// Address of the particle sensor
const uint8_t MAX30105_ADDR = 0x57 << 1; // Use 8-bit address
// Addresses of the particle sensor registers
const uint8_t REG_FIFO_Config = 0x08;
const uint8_t REG_Mode = 0x09;
const uint8_t REG_Part_Sens = 0x0A;
const uint8_t REG_LED_Pulse_Red = 0x0C;
const uint8_t REG_LED_Pulse_IR = 0x0D;
const uint8_t REG_LED_Pulse_Green = 0x0E;
const uint8_t REG_LED_Pulse_Pilot = 0x10;
const uint8_t REG_Slot_12 = 0x11;
const uint8_t REG_Slot_34 = 0x12;
const uint8_t REG_FIFO_WR_PTR = 0x04;
const uint8_t REG_FIFO_OVF_CNT = 0x05;
const uint8_t REG_FIFO_RD_PTR = 0x06;
const uint8_t REG_FIFO = 0x07;

/********************************************************************************************/
/* Global Variables  2,3 * img = -                                                                        */
/********************************************************************************************/

// 1 = Only red, 2 = red & IR, 3 = all LED's
uint8_t activeLEDs = 3;

// Array for the FIFO fdata to read
extern uint8_t fifoData[300];

/********************************************************************************************/
 /* Functions                                                                               */
/********************************************************************************************/

// This function initializes the sensor
// Parameters: None
// Return: None

void MAX30105_Init(void)
{
	uint8_t regData;			// Contains the register data

	printf("Start initialisation of MAX30105!\r\n");
	//FIFO Configuration
	regData = I2C_Read_Register(MAX30105_ADDR,REG_FIFO_Config); 	// Read out the FIFO_Config register
	printf("FIFO Config Register = 0X%x\r\n", regData);				// Write the value to the serial output
	uint8_t writeData = regData | 0b01010000;						// Bit 4 = FIFO roll over enabled / Bit 5-7 averaging of 4
	I2C_Write_Register(MAX30105_ADDR, REG_FIFO_Config, writeData);	// Write the data to the register
	regData = I2C_Read_Register(MAX30105_ADDR,REG_FIFO_Config);     // Read out the FIFO_CONFIG register
	printf("FIFO Config Register = 0X%x\r\n", regData);				// Write the value to the serial output

	//Mode Configuration
	regData = I2C_Read_Register(MAX30105_ADDR,REG_Mode);			// Read out the Mode register
	printf("Mode Register = 0X%x\r\n",  regData);					// Write the value to the serial output
	writeData = regData | 0b00000111;								// Bits 0-2 multi LED mode (green, red, IR)
	I2C_Write_Register(MAX30105_ADDR, REG_Mode, writeData);			// Write the data to the register
	regData = I2C_Read_Register(MAX30105_ADDR,REG_Mode);			// Read out the Mode register
	printf("Mode Register = 0X%x\r\n",  regData);					// Write the value to the serial output

	//Particle Sensing Configuration
	regData = I2C_Read_Register(MAX30105_ADDR,REG_Part_Sens);		// Read out the Mode register
	printf("Particle Sensing Register = 0X%x\r\n",  regData);		// Write the value to the serial output
	writeData = regData | 0b01101100;								// Bits 5-6 LSB size = 15.6pA / Bits 2-4 sample rate = 400
																	// Bits 0-1 LED pulse with = 69us
	I2C_Write_Register(MAX30105_ADDR, REG_Part_Sens, writeData);	// Write the data to the register
	regData = I2C_Read_Register(MAX30105_ADDR,REG_Part_Sens);		// Read out the Mode register
	printf("Particle Sensing Register = 0X%x\r\n",  regData);		// Write the value to the serial output

	//LED Pulse Amplitude Configuration
	writeData = 0x0F;													// Set the red LED to 3.1 mA
	I2C_Write_Register(MAX30105_ADDR, REG_LED_Pulse_Red, writeData);	// Write the data to the register
	writeData = 0xFF;													// Set the IR LED to 50 mA
	I2C_Write_Register(MAX30105_ADDR, REG_LED_Pulse_IR, writeData); 	// Write the data to the register
	writeData = 0x00;													// Switch off the green LED
	I2C_Write_Register(MAX30105_ADDR, REG_LED_Pulse_Green, writeData);  // Write the data to the register
	writeData = 0xFF;													// Switch off the pilot LED
	I2C_Write_Register(MAX30105_ADDR, REG_LED_Pulse_Pilot, writeData);	// Write the data to the register
	regData = I2C_Read_Register(MAX30105_ADDR,REG_LED_Pulse_Red);		// Read the register
	printf("Red LED Pulse Register = 0X%x\r\n",  regData);				// Write the value to the serial output
	regData = I2C_Read_Register(MAX30105_ADDR,REG_LED_Pulse_IR);		// Read the register
	printf("IR LED Pulse Register = 0X%x\r\n",  regData);				// Write the value to the serial output
	regData = I2C_Read_Register(MAX30105_ADDR,REG_LED_Pulse_Green);		// Read the register
	printf("Green LED Pulse Register = 0X%x\r\n",  regData);			// Write the value to the serial output
	regData = I2C_Read_Register(MAX30105_ADDR,REG_LED_Pulse_Pilot);		// Read the register
	printf("Pilot Pulse Register = 0X%x\r\n",  regData);				// Write the value to the serial output

	//Multi-LED Mode Configuration, Enable the reading of the three LEDs
	writeData = 0b00010010;												// Bit 4-6 slot2 = red / Bit 0-2 slot1 = IR
	I2C_Write_Register(MAX30105_ADDR, REG_Slot_12, writeData);			// Write the data to the register
	writeData = 0b00000011;												// Bit 0-2 slot3 = green
	I2C_Write_Register(MAX30105_ADDR, REG_Slot_34, writeData);			// Write the data to the register
	regData = I2C_Read_Register(MAX30105_ADDR,REG_Slot_12);				// Read the register
	printf("Slot 1 and 2 Register = 0X%x\r\n",  regData);				// Write the value to the serial output
	regData = I2C_Read_Register(MAX30105_ADDR,REG_Slot_34);				// Read the register
	printf("Slot 3 and 4 Register = 0X%x\r\n",  regData);				// Write the value to the serial output

	// Clear FIFO
	writeData = 0;
	I2C_Write_Register(MAX30105_ADDR, REG_FIFO_WR_PTR, writeData);		// Write 0 to the register
	I2C_Write_Register(MAX30105_ADDR, REG_FIFO_OVF_CNT, writeData);		// Write 0 to the register
	I2C_Write_Register(MAX30105_ADDR, REG_FIFO_RD_PTR, writeData);		// Write 0 to the register

	// Print to the serial output
	printf("Initialisation of MAX30105 done!\r\n");
}

// This function initializes the sensor
// Parameters: Wavelength that should be returned
// Return: Value of the desired wavelength
uint32_t MAX30105_Read_Data(uint8_t wavelenght)
{
	//Read the read pointer of the fifo
	uint8_t readPointer =  I2C_Read_Register(MAX30105_ADDR,REG_FIFO_RD_PTR);
	//Read the write pointer of the fifo
	uint8_t writePointer =  I2C_Read_Register(MAX30105_ADDR,REG_FIFO_WR_PTR);
	// Temporal array of 4 bytes
    uint8_t temp[sizeof(uint32_t)];
    // Variable to convert the array into long
    uint32_t tempLong;
    // Number of samples
	int numberOfSamples = 0;

	//There is new data available if the read pointer is different to the write pointer
	if (readPointer != writePointer)
	{
		//Calculate the number of readings we need to get from sensor
		numberOfSamples = writePointer - readPointer;
		// If the number of samples is negative a rollover took place.
		if (numberOfSamples < 0) numberOfSamples += 32;

		// Calculate the bytes to read. Here all three wavelenght with three bytes
		int bytesLeftToRead = numberOfSamples * activeLEDs * 3;

		//Read the data out of the sensor
		I2C_Read_FIFO(MAX30105_ADDR,REG_FIFO,bytesLeftToRead);

		// Decide witch wavelength should be returned
        if(wavelenght == 0) // IR
        {
            //Copy the bytes from the read FIFO to the temporal array
            temp[3] = 0;
            temp[2] = fifoData[0];
            temp[1] = fifoData[1];
            temp[0] = fifoData[2];

            //Convert the temporal array to long
            memcpy(&tempLong, temp, sizeof(tempLong));

            // Delete the leading bits
    		tempLong &= 0x3FFFF;
        }
        else if (wavelenght == 1) // red
        {
        	//Copy the bytes from the read FIFO to the temporal array
            temp[3] = 0;
            temp[2] = fifoData[3];
            temp[1] = fifoData[4];
            temp[0] = fifoData[5];

            //Convert the temporal array to long
            memcpy(&tempLong, temp, sizeof(tempLong));

            // Delete the leading bits
    		tempLong &= 0x3FFFF; //Zero out all but 18 bits
        }
        else // green
        {
        	//Copy the bytes from the read FIFO to the temporal array
            temp[3] = 0;
            temp[2] = fifoData[6];
            temp[1] = fifoData[7];
            temp[0] = fifoData[8];

            //Convert the temporal array to long
            memcpy(&tempLong, temp, sizeof(tempLong));

            // Delete the leading bits
    		tempLong &= 0x3FFFF; //Zero out all but 18 bits
        }
	}
	// return the value
	return tempLong;
}
