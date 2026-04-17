#ifndef BSP_COMMON_H
#define BSP_COMMON_H

#ifdef __cplusplus
extern "C" {
#endif


typedef enum {
    BSP_OK = 0,
    BSP_ERR_PARAM,
    BSP_ERR_TIMEOUT,
    BSP_ERR_BUSY,
    BSP_ERR_NACK,
    BSP_ERR_HW,
    BSP_ERR_UNKNOWN
} bsp_status_t;


#ifdef __cplusplus
}
#endif

#endif
