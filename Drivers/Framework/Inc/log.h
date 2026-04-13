#ifndef LOG_H
#define LOG_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
typedef enum
{
    LOG_LEVEL_OFF = 0,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_WARN,
    LOG_LEVEL_INFO,
    LOG_LEVEL_DEBUG
} log_level_t;

typedef void (*log_output_fn_t)(const char *data, uint16_t len);

void LOG_Init(log_output_fn_t output_fn);
void LOG_SetLevel(log_level_t level);
log_level_t LOG_GetLevel(void);

void LOG_Write(log_level_t level, const char *tag, const char *msg);
void LOG_WriteDec(log_level_t level, const char *tag, const char *prefix, int32_t value);


#define LOG_ERROR(tag, msg)         LOG_Write(LOG_LEVEL_ERROR, tag, msg)
#define LOG_WARN(tag, msg)          LOG_Write(LOG_LEVEL_WARN,  tag, msg)
#define LOG_INFO(tag, msg)          LOG_Write(LOG_LEVEL_INFO,  tag, msg)
#define LOG_DEBUG(tag, msg)         LOG_Write(LOG_LEVEL_DEBUG, tag, msg)

#define LOG_ERROR_DEC(tag, p, v)    LOG_WriteDec(LOG_LEVEL_ERROR, tag, p, v)
#define LOG_WARN_DEC(tag, p, v)     LOG_WriteDec(LOG_LEVEL_WARN,  tag, p, v)
#define LOG_INFO_DEC(tag, p, v)     LOG_WriteDec(LOG_LEVEL_INFO,  tag, p, v)
#define LOG_DEBUG_DEC(tag, p, v)    LOG_WriteDec(LOG_LEVEL_DEBUG, tag, p, v)


#ifdef __cplusplus
}
#endif

#endif
