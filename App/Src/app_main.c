#include <bsp_usart.h>
#include "app_main.h"
#include "log.h"
#include "i2c_service.h"

static void I2C_Scan_Test(void)
{
    i2c_service_config_t cfg = {
        .timeout_ms = 20,
        .retry_count = 2,
        .enable_log = true
    };

    i2c_scan_result_t result;
    i2c_svc_status_t st;
    uint8_t i;
    I2C_Service_Init(&cfg);
    char num_buf[11];

    LOG_INFO("I2C","I2C scan start:");
    st = I2C_Service_Scan(BSP_I2C_1, &result);
    if (st != I2C_SVC_OK) {
    	LOG_ERROR("I2C", "I2C scan failed");
        return;
    }

    for (i = 0; i < result.count; i++) {
    	LOG_Raw("found: ");
    	LOG_U32ToHexStr((uint32_t) result.addresses[i], num_buf);
    	LOG_Raw("\r\n");
    }
    if (result.count == 0) {
    	LOG_WARN("I2C", "No I2C device found.");
    }
}

void App_MainInit(void)
{
    /* user app init */
	LOG_INFO("APP", "Test Info.");
	LOG_ERROR("APP", "Test Error.");
	LOG_WARN("APP", "Test Warn.");
	LOG_DEBUG("APP", "Test Debug.");
	I2C_Scan_Test();
}

void App_MainLoop(void)
{
    /* user app loop */
}

