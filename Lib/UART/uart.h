#ifndef UART_H
#define UART_H
#include "stm32f1xx_hal_uart.h"

#define UART_TX_BUFFER_SIZE 256
#define UART_RX_BUFFER_SIZE 256

typedef struct {
  UART_HandleTypeDef *huart;
  uint8_t txBuffer[UART_TX_BUFFER_SIZE];
  uint8_t rxBuffer[UART_RX_BUFFER_SIZE];
  uint16_t txLength;
  uint16_t rxLength;
} UART_Device_t;

void UART_DeviceInit(UART_HandleTypeDef *uart_device, UART_Device_t *device);
HAL_StatusTypeDef UART_Send_Buffer(UART_Device_t *device, uint8_t* send_buffer);
HAL_StatusTypeDef UART_Receive_Buffer(UART_Device_t *device, uint8_t *receive_buffer, uint16_t max_length);
#endif