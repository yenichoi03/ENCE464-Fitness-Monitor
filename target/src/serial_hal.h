#ifndef SERIAL_HAL_H_
#define SERIAL_HAL_H_

// Initialises and configures the GPIO pins for serial communication 
void initSerialHal(void);

void sendChar(char *pucBuffer);

// bool serialCharactersAvailable(void);

uint32_t readChar();

#endif /* SERIAL_HAL_H_ */