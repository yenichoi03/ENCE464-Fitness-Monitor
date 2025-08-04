#ifndef I2C_DRIVER_H_
#define I2C_DRIVER_H_

// *******************************************************
// i2c_driver.h
//
// Provides the interface for configuring I2C pins and helper 
// functions for I2C communication on the Tiva board.
// ENCE464-FitnessMonitor
//
// Author: C.P. Moore
//
// *******************************************************


// I2C pin configuration
#define I2CPort         GPIO_PORTB_BASE
#define I2CSDAPort      GPIO_PORTB_BASE
#define I2CSCLPort      GPIO_PORTB_BASE
#define I2CSDA_PIN      GPIO_PIN_3
#define I2CSCL_PIN      GPIO_PIN_2
#define I2CSCL          GPIO_PB2_I2C0SCL
#define I2CSDA          GPIO_PB3_I2C0SDA
#define READ            1
#define WRITE           0

// Delay function for timing in micro-seconds
void Delay_us(void);

// Perform I2C transmit operation
// Parameters:
//  - pbData: Pointer to transmit buffer (read or write)
//  - cSize: number of bytes
//  - fRW: READ or WRITE mode
//  - bAddr: I2C slave address
char I2CGenTransmit(char * pbData, int32_t cSize, bool fRW, char bAddr);

// Check if I2C bus is not idle (i.e., still transmitting)
bool I2CGenIsNotIdle();

#endif /* I2C_DRIVER_H_ */
