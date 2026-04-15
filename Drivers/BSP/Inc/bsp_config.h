#ifndef BSP_CONFIG_H
#define BSP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif


#define BSP_USE_USART1 1
#define BSP_USE_USART2 0
#define BSP_USE_USART3 0

#define BSP_USE_I2C1 1
#define BSP_USE_I2C2 0

#define BSP_LOG_PORT_USART1 1

#if BSP_LOG_UART_PORT_USART1 && !BSP_USE_USART1
#error "Log UART is set to USART1, but BSP_USE_USART1 is disabled."
#endif




#ifdef __cplusplus
}
#endif

#endif
