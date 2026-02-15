#include "uart.h"
#include <string.h>
void UART_DeviceInit(UART_HandleTypeDef *uart_device, UART_Device_t *device) {
  device->huart = uart_device;
  memset(device->txBuffer, 0, UART_TX_BUFFER_SIZE);
  memset(device->rxBuffer, 0, UART_RX_BUFFER_SIZE);
  device->txLength = 0;
  device->rxLength = 0;
}
HAL_StatusTypeDef UART_Send_Buffer(UART_Device_t *device,
                                   uint8_t *send_buffer) {
  if (device == NULL || send_buffer == NULL)
    return HAL_ERROR;

  uint16_t length = strlen((char *)send_buffer);

  if (length > UART_TX_BUFFER_SIZE)
    length = UART_TX_BUFFER_SIZE;

  memcpy(device->txBuffer, send_buffer, length);
  device->txLength = length;

  return HAL_UART_Transmit(device->huart, device->txBuffer, device->txLength,
                           100); // timeout 100ms
}

HAL_StatusTypeDef UART_Receive_Buffer(UART_Device_t *device,
                                      uint8_t *receive_buffer,
                                      uint16_t max_length) {
  if (device == NULL || receive_buffer == NULL || max_length == 0)
    return HAL_ERROR;
  uint16_t i = 0;
  uint8_t ch;
  while (i < (max_length - 1)) {
    if (HAL_UART_Receive(device->huart, &ch, 1, 100) != HAL_OK)
      break;
    receive_buffer[i++] = ch;
    if (ch == '\n')
      break;
  }
  receive_buffer[i] = '\0';
  device->rxLength = i;
  memcpy(device->rxBuffer, receive_buffer, i);
  return HAL_OK;
}
