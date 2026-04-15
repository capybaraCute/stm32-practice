#include "bsp_usart.h"
#include <string.h>



static UART_HandleTypeDef *BSP_USART_GetHandle(bsp_usart_t usart)
{
    switch (usart) {
	#if BSP_USE_USART1
		case BSP_USART_1:
			return &huart1;
	#endif

	#if BSP_USE_USART_2
		case BSP_USART_2:
			return &huart2;
	#endif

	#if BSP_USE_USART_3
		case BSP_USART_3:
			return &huart3;
	#endif

		default:
			return NULL;
    }
}


bsp_status_t BSP_USART_Init(bsp_usart_t usart){
	UART_HandleTypeDef *huart = BSP_USART_GetHandle(usart);
    if(huart == NULL){
        return BSP_ERR_PARAM;
    }
    HAL_UART_StateTypeDef state = HAL_UART_GetState(huart);
    if(state == HAL_UART_STATE_RESET){
        return BSP_ERR_HW;
    }
    if(state != HAL_UART_STATE_READY){
            return BSP_ERR_BUSY;
    }

    return BSP_OK;
}

HAL_StatusTypeDef BSP_USART_Write(bsp_usart_t usart, const uint8_t *data, size_t len){
	UART_HandleTypeDef *huart = BSP_USART_GetHandle(usart);
	if(huart == NULL || data == NULL || len == 0){
		return HAL_ERROR;
	}
	return HAL_UART_Transmit(huart, data, (uint16_t)len, 100);
}

HAL_StatusTypeDef BSP_USART_WriteString(bsp_usart_t usart, const char *str){
    if (str == NULL) {
        return HAL_ERROR;
    }
    return BSP_USART_Write(usart, (const uint8_t *)str, strlen(str));
}
