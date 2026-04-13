#ifndef BSP_UART_H
#define BSP_UART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include <stddef.h>

void BSP_UART_Init(UART_HandleTypeDef *huart);
HAL_StatusTypeDef BSP_UART_Write(const uint8_t *data, size_t len);
HAL_StatusTypeDef BSP_UART_WriteString(const char *str);

#ifdef __cplusplus
}
#endif

#endif
