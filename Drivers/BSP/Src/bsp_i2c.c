#include "bsp_i2c.h"
#include "stm32f1xx_hal_i2c.h"
//#include "log.h"


static I2C_HandleTypeDef *BSP_I2C_GetHandle(bsp_i2c_t i2c)
{
    switch (i2c) {

	#if BSP_USE_I2C1
		case BSP_I2C_1:
			return &hi2c1;
	#endif

	#if BSP_USE_I2C2
		case BSP_I2C_2:
			return &hi2c2;
	#endif

		default:
			return NULL;
    }
}

static bsp_status_t BSP_MapHalStatus(HAL_StatusTypeDef hal_status, I2C_HandleTypeDef *hi2c){
    switch (hal_status) {
    case HAL_OK:
        return BSP_OK;
    case HAL_TIMEOUT:
        return BSP_ERR_TIMEOUT;
    case HAL_BUSY:
        return BSP_ERR_BUSY;
    case HAL_ERROR: {
    	uint32_t err = HAL_I2C_GetError(hi2c);
        if(err & HAL_I2C_ERROR_AF) return BSP_ERR_NACK;
        if(err & HAL_I2C_ERROR_TIMEOUT) return BSP_ERR_TIMEOUT;
        if (err & (HAL_I2C_ERROR_SIZE | HAL_I2C_ERROR_DMA_PARAM)) return BSP_ERR_PARAM;
        if(err & HAL_I2C_ERROR_ARLO) return BSP_ERR_HW;
        if(err & (HAL_I2C_ERROR_BERR | HAL_I2C_ERROR_OVR | HAL_I2C_ERROR_DMA | HAL_I2C_WRONG_START) ) return BSP_ERR_HW;
        return BSP_ERR_UNKNOWN;
    }
    default:
        return BSP_ERR_UNKNOWN;
    }
}

bsp_status_t BSP_I2C_Init(bsp_i2c_t i2c){
	I2C_HandleTypeDef *hi2c = BSP_I2C_GetHandle(i2c);
    if(hi2c == NULL){
        return BSP_ERR_PARAM;
    }
    HAL_I2C_StateTypeDef state = HAL_I2C_GetState(hi2c);
    if(state == HAL_I2C_STATE_RESET){
        return BSP_ERR_HW;
    }
    if(state != HAL_I2C_STATE_READY){
            return BSP_ERR_BUSY;
    }

    return BSP_OK;
}


bsp_status_t BSP_I2C_IsDeviceReady(bsp_i2c_t i2c, uint8_t addr_7bit, uint32_t trials, uint32_t timeout){
	I2C_HandleTypeDef *hi2c = BSP_I2C_GetHandle(i2c);
	if(hi2c == NULL){
		return BSP_ERR_PARAM;
	}
	HAL_StatusTypeDef status = HAL_I2C_IsDeviceReady(hi2c, (uint16_t)(addr_7bit << 1), trials, timeout);

	return BSP_MapHalStatus(status, hi2c);

}


bsp_status_t BSP_I2C_Recover(bsp_i2c_t i2c){
    I2C_HandleTypeDef *hi2c = BSP_I2C_GetHandle(i2c);
    if(hi2c == NULL){
        return BSP_ERR_PARAM;
    }

    (void)HAL_I2C_DeInit(hi2c);

    if(HAL_I2C_Init(hi2c) != HAL_OK){
        return BSP_ERR_HW;
    }

    return BSP_OK;
}

uint32_t BSP_I2C_GetLastError(bsp_i2c_t i2c){
    I2C_HandleTypeDef *hi2c = BSP_I2C_GetHandle(i2c);
    if (hi2c == NULL){
        return 0u;
    }

    return HAL_I2C_GetError(hi2c);
}

