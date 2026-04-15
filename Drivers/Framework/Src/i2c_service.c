#include "i2c_service.h"

static i2c_service_config_t s_cfg =  {
	    .timeout_ms = 20,
	    .retry_count = 2,
	    .enable_log = true
	};

static i2c_svc_status_t I2C_Service_MapBSPStatus(bsp_status_t bsp_status)
{
    switch (bsp_status) {
    case BSP_OK:
        return I2C_SVC_OK;
    case BSP_ERR_PARAM:
        return I2C_SVC_ERR_PARAM;
    case BSP_ERR_TIMEOUT:
        return I2C_SVC_ERR_TIMEOUT;
    case BSP_ERR_BUSY:
        return I2C_SVC_ERR_BUS;
    case BSP_ERR_UNKNOWN:
    default:
        return I2C_SVC_ERR_UNKNOWN;
    }
}

const char *I2C_Service_StrError(i2c_svc_status_t status){
	switch (status) {
	    case I2C_SVC_OK:
	        return "OK";
	    case I2C_SVC_ERR_PARAM:
	        return "Invalid parameter";
	    case I2C_SVC_ERR_NOT_INIT:
	        return "Not initialized";
	    case I2C_SVC_ERR_TIMEOUT:
	        return "Timeout";
	    case I2C_SVC_ERR_NACK:
	        return "NACK received";
	    case I2C_SVC_ERR_BUS:
	        return "Bus error";
	    case I2C_SVC_ERR_UNKNOWN:
	    default:
	        return "Unknown error";
	    }
}

static int s_inited = 0;

void I2C_Service_Init(const i2c_service_config_t *cfg){
	if(cfg != NULL){
		s_cfg = *cfg;
	}
	s_inited = 1;
}

void I2C_Service_SetConfig(const i2c_service_config_t *cfg){
	if(cfg != NULL){
		s_cfg = *cfg;
	}
}


i2c_service_config_t I2C_Service_GetConfig(void){
	return s_cfg;
}


i2c_svc_status_t I2C_Service_IsReady(bsp_i2c_t i2c, uint8_t addr_7bit){
	if (!s_inited){
	    return I2C_SVC_ERR_NOT_INIT;
	}
	if (addr_7bit < I2C_SCAN_MIN_ADDR || addr_7bit > I2C_SCAN_MAX_ADDR){
	    return I2C_SVC_ERR_PARAM;
	}
	bsp_status_t bsp_ret;
	bsp_ret = BSP_I2C_IsDeviceReady(i2c, addr_7bit, s_cfg.retry_count, s_cfg.timeout_ms);

	return I2C_Service_MapBSPStatus(bsp_ret);
}

i2c_svc_status_t I2C_Service_Scan(bsp_i2c_t i2c, i2c_scan_result_t *result){
	if (result == NULL){
	    return I2C_SVC_ERR_PARAM;
	}
	if (!s_inited) {
	    return I2C_SVC_ERR_NOT_INIT;
	}
	result->count = 0;
    uint8_t addr;
    i2c_svc_status_t st;
    for(addr = I2C_SCAN_MIN_ADDR; addr <= I2C_SCAN_MAX_ADDR; addr++){
    	st = I2C_Service_IsReady(i2c, addr);
        if (st == I2C_SVC_OK){
            if (result->count < I2C_SCAN_MAX_DEVICES) {
                result->addresses[result->count] = addr;
                result->count++;
            }
        }
    }
    return I2C_SVC_OK;
}




