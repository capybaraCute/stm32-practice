#ifndef BSP_I2C_H
#define BSP_I2C_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include "bsp_common.h"
#include "bsp_config.h"

typedef enum {
    BSP_I2C_1 = 0,
    BSP_I2C_2
} bsp_i2c_t;


#if BSP_USE_I2C1
extern I2C_HandleTypeDef hi2c1;
#endif

#if BSP_USE_I2C2
extern I2C_HandleTypeDef hi2c2;
#endif


bsp_status_t BSP_I2C_Init(bsp_i2c_t i2c);
bsp_status_t BSP_I2C_IsDeviceReady(bsp_i2c_t i2c, uint8_t addr_7bit, uint32_t trials, uint32_t timeout);
bsp_status_t BSP_I2C_Recover(bsp_i2c_t i2c);
uint32_t BSP_I2C_GetLastError(bsp_i2c_t i2c);

#ifdef __cplusplus
}
#endif

#endif
