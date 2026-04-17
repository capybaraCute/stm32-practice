#ifndef I2C_SERVICE_H
#define I2C_SERVICE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "bsp_i2c.h"


#define I2C_SCAN_MIN_ADDR     0x08u
#define I2C_SCAN_MAX_ADDR     0x77u
#define I2C_SCAN_MAX_DEVICES  16u

typedef enum
{
    I2C_SVC_OK = 0,
    I2C_SVC_ERR_PARAM,
    I2C_SVC_ERR_NOT_INIT,
    I2C_SVC_ERR_TIMEOUT,
    I2C_SVC_ERR_NACK,
    I2C_SVC_ERR_BUSY,
	I2C_SVC_ERR_HW,
    I2C_SVC_ERR_UNKNOWN
} i2c_svc_status_t;

typedef struct
{
    uint32_t timeout_ms;
    uint8_t retry_count;
    bool enable_log;
} i2c_service_config_t;

typedef struct
{
    uint8_t addresses[I2C_SCAN_MAX_DEVICES];
    uint8_t count;
    uint16_t nack_count;
    uint16_t err_count;
} i2c_scan_result_t;

const char *I2C_Service_StrError(i2c_svc_status_t status);
void I2C_Service_Init(const i2c_service_config_t *cfg);
void I2C_Service_SetConfig(const i2c_service_config_t *cfg);
i2c_service_config_t I2C_Service_GetConfig(void);
i2c_svc_status_t I2C_Service_IsReady(bsp_i2c_t i2c, uint8_t addr_7bit);
i2c_svc_status_t I2C_Service_ScanBus(bsp_i2c_t i2c, i2c_scan_result_t *result);
i2c_svc_status_t I2C_Service_ScanList(bsp_i2c_t i2c, const uint8_t *addr_list, uint8_t addr_count, i2c_scan_result_t *result);
i2c_svc_status_t I2C_Service_RecoverBus(bsp_i2c_t i2c);


#ifdef __cplusplus
}
#endif

#endif
