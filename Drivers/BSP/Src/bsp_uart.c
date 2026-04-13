#include "bsp_uart.h"
#include <string.h>

static UART_HandleTypeDef *s_log_uart = NULL;

void BSP_UART_Init(UART_HandleTypeDef *huart){
	s_log_uart = huart;
}

HAL_StatusTypeDef BSP_UART_Write(const uint8_t *data, size_t len){
	if(s_log_uart == NULL || data == NULL || len == 0){
		return HAL_ERROR;
	}
	return HAL_UART_Transmit(s_log_uart, data, (uint16_t)len, 100);
}

HAL_StatusTypeDef BSP_UART_WriteString(const char *str){
    if (str == NULL) {
        return HAL_ERROR;
    }
    return BSP_UART_Write((const uint8_t *)str, strlen(str));
}
