#include "bsp_usart.h"
#include "board.h"
#include "main.h"
#include "log.h"
#include "bsp_i2c.h"
#include "bsp_config.h"


static void log_uart_adapter(void* ctx, const char* data, uint16_t len)
{
	bsp_usart_t usart = *(bsp_usart_t*) ctx;
    BSP_USART_Write(usart, (const uint8_t*)data, len);
}


void Board_Init(void){
#if BSP_USE_USART1
	BSP_USART_Init(BSP_USART_1);
#endif
#if BSP_USE_USART2
	BSP_USART_Init(BSP_USART_2);
#endif
#if BSP_USE_USART3
	BSP_USART_Init(BSP_USART_3);
#endif
#if BSP_USE_I2C1
	BSP_I2C_Init(BSP_I2C_1);
#endif
#if BSP_USE_I2C2
	BSP_I2C_Init(BSP_I2C_2);
#endif
#if BSP_LOG_PORT_USART1
	static bsp_usart_t s_log_usart = BSP_USART_1;
	LOG_Init(&s_log_usart, log_uart_adapter);
#endif
	LOG_SetLevel(LOG_LEVEL_DEBUG);
    LOG_Raw("Board init done.\r\n");
}
