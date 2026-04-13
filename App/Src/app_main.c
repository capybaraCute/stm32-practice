#include "app_main.h"
#include "bsp_uart.h"
#include "log.h"


static void log_uart_adapter(const char* data, uint16_t len)
{
    BSP_UART_Write((const uint8_t*)data, len);
}


void App_MainInit(void)
{
    /* user app init */
	LOG_Init(log_uart_adapter);
	LOG_SetLevel(LOG_LEVEL_DEBUG);
	LOG_INFO("APP", "Test Info.");
	LOG_ERROR("APP", "Test Error.");
	LOG_WARN("APP", "Test Warn.");
	LOG_DEBUG("APP", "Test Debug.");

}

void App_MainLoop(void)
{
    /* user app loop */
}

