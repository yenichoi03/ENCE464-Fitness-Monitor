#ifndef SERIAL_HAL_UART_H_
#define SERIAL_HAL_UART_H_

// Initialises and configures the GPIO pins for serial communication 
void initSerialHal(void);

void sendChar(char *pucBuffer);

#endif /* SERIAL_HAL_UART_H_ */