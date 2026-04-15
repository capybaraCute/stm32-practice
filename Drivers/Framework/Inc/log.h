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

typedef void (*log_output_fn_t)(void *ctx, const char *data, uint16_t len);

void LOG_Init(void* ctx, log_output_fn_t output_fn);
void LOG_SetLevel(log_level_t level);
log_level_t LOG_GetLevel(void);

void LOG_Write(log_level_t level, const char *tag, const char *msg);
void LOG_WriteDec(log_level_t level, const char *tag, const char *prefix, int32_t value);
void LOG_WriteHex(log_level_t level, const char *tag, const char *prefix, uint32_t value);
void LOG_Raw(const char *str);
void LOG_U32ToHexStr(uint32_t value, char *buf);
void LOG_I32ToDecStr(int32_t value, char *buf);
void LOG_U32ToDecStr(uint32_t value, char *buf);


#define LOG_ERROR(tag, msg)         LOG_Write(LOG_LEVEL_ERROR, tag, msg)
#define LOG_WARN(tag, msg)          LOG_Write(LOG_LEVEL_WARN,  tag, msg)
#define LOG_INFO(tag, msg)          LOG_Write(LOG_LEVEL_INFO,  tag, msg)
#define LOG_DEBUG(tag, msg)         LOG_Write(LOG_LEVEL_DEBUG, tag, msg)

#define LOG_ERROR_DEC(tag, p, v)    LOG_WriteDec(LOG_LEVEL_ERROR, tag, p, v)
#define LOG_WARN_DEC(tag, p, v)     LOG_WriteDec(LOG_LEVEL_WARN,  tag, p, v)
#define LOG_INFO_DEC(tag, p, v)     LOG_WriteDec(LOG_LEVEL_INFO,  tag, p, v)
#define LOG_DEBUG_DEC(tag, p, v)    LOG_WriteDec(LOG_LEVEL_DEBUG, tag, p, v)

#define LOG_ERROR_HEX(tag, p, v)    LOG_WriteHex(LOG_LEVEL_ERROR, tag, p, v)
#define LOG_WARN_HEX(tag, p, v)     LOG_WriteHex(LOG_LEVEL_WARN,  tag, p, v)
#define LOG_INFO_HEX(tag, p, v)     LOG_WriteHex(LOG_LEVEL_INFO,  tag, p, v)
#define LOG_DEBUG_HEX(tag, p, v)    LOG_WriteHex(LOG_LEVEL_DEBUG, tag, p, v)




#ifdef __cplusplus
}
#endif

#endif
