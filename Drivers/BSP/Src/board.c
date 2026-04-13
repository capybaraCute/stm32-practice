#include "board.h"
#include "bsp_uart.h"
#include "main.h"
#include "log.h"

extern UART_HandleTypeDef huart1;

void Board_Init(void){
	BSP_UART_Init(&huart1);
	BSP_UART_WriteString("Board init done.\r\n");
}
