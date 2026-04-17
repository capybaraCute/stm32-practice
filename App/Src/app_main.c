#include <bsp_usart.h>
#include "app_main.h"
#include "log.h"
#include "i2c_service.h"
#include <stddef.h>
#include <stdint.h>


static void I2C_ScanBus_Test(void)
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

    LOG_INFO("I2C","I2C scan bus 1 start:");
    st = I2C_Service_ScanBus(BSP_I2C_1, &result);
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

    LOG_Raw("[I2C] Scan done. found=");
    LOG_U32ToDecStr((uint32_t)result.count, num_buf);
    LOG_Raw(" err=");
    LOG_U32ToDecStr((uint32_t)result.err_count, num_buf);
    LOG_Raw("\r\n");
}

static void I2C_ScanList_Test(void)
{
    i2c_service_config_t cfg = {
        .timeout_ms = 20,
        .retry_count = 2,
        .enable_log = true
    };

    i2c_scan_result_t result;
    i2c_svc_status_t st;

    //bh1750 0x23, SSD1306 0x3C, AT24C256 0x50 0x58, DS3231 0x57 0x68
    uint8_t addrList[] = {0x23u , 0x3Cu, 0x50u, 0x68u};
    size_t addr_count = sizeof(addrList) / sizeof(addrList[0]);
    I2C_Service_Init(&cfg);
    char num_buf[11];

    LOG_INFO("I2C","I2C scan device list start:");
    st = I2C_Service_ScanList(BSP_I2C_1, addrList, addr_count, &result);
    if (st != I2C_SVC_OK) {
    	LOG_ERROR("I2C", "I2C scan failed");
        return;
    }

    for (uint8_t i = 0; i < result.count; i++) {
    	LOG_Raw("found: ");
    	LOG_U32ToHexStr((uint32_t) result.addresses[i], num_buf);
    	LOG_Raw("\r\n");
    }
    if (result.count < addr_count) {
    	LOG_WARN("I2C", "Some devices are wrong!");
    }

    LOG_Raw("[I2C] Scan done. found=");
    LOG_U32ToDecStr((uint32_t)result.count, num_buf);
    LOG_Raw(" nack=");
    LOG_U32ToDecStr((uint32_t)result.nack_count, num_buf);
    LOG_Raw(" err=");
    LOG_U32ToDecStr((uint32_t)result.err_count, num_buf);
    LOG_Raw("\r\n");
}

void App_MainInit(void)
{
    /* user app init */
	LOG_INFO("APP", "Test Info.");
	LOG_ERROR("APP", "Test Error.");
	LOG_WARN("APP", "Test Warn.");
	LOG_DEBUG("APP", "Test Debug.");
	I2C_ScanBus_Test();
	I2C_ScanList_Test();
}

void App_MainLoop(void)
{
    /* user app loop */
}

