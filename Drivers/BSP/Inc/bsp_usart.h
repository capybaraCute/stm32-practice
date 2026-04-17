#ifndef BSP_UART_H
#define BSP_UART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include <stddef.h>
#include "bsp_common.h"
#include "bsp_config.h"


typedef enum {
    BSP_USART_1 = 0,
    BSP_USART_2,
	BSP_USART_3
} bsp_usart_t;


#if BSP_USE_USART1
extern UART_HandleTypeDef huart1;
#endif

#if BSP_USE_USART2
extern UART_HandleTypeDef huart2;
#endif

#if BSP_USE_USART3
extern UART_HandleTypeDef huart3;
#endif


bsp_status_t BSP_USART_Init(bsp_usart_t usart);
HAL_StatusTypeDef BSP_USART_Write(bsp_usart_t usart, const uint8_t *data, size_t len);
HAL_StatusTypeDef BSP_USART_WriteString(bsp_usart_t usart, const char *str);

#ifdef __cplusplus
}
#endif

#endif
