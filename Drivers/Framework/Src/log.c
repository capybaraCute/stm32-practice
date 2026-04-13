#include "log.h"
#include <string.h>

static log_level_t s_level = LOG_LEVEL_DEBUG;
static log_output_fn_t s_output_fn = 0;

static const char *log_level_to_str(log_level_t level){
    switch (level) {
    case LOG_LEVEL_ERROR: return "E";
    case LOG_LEVEL_WARN:  return "W";
    case LOG_LEVEL_INFO:  return "I";
    case LOG_LEVEL_DEBUG: return "D";
    default:              return "?";
    }
}



static void out_str(const char *s){
    if ((s_output_fn != 0) && (s != 0)){
        size_t len = strlen(s);
        if (len > 0U){
            s_output_fn(s, (uint16_t)len);
        }
    }
}

static void write_prefix(log_level_t level, const char *tag){
    out_str("[");
    out_str(log_level_to_str(level));
    out_str("]");

    if (tag){
        out_str("[");
        out_str(tag);
        out_str("]");
    }

    out_str(" ");
}

static void u32_to_dec_str(uint32_t value, char *buf){
    char tmp[10];
    uint16_t i = 0;
    uint16_t j = 0;

    if (buf == 0){
        return;
    }

    if (value == 0U){
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    while (value > 0U){
        tmp[i++] = (char)('0' + (value % 10U));
        value /= 10U;
    }

    while (i > 0U){
        buf[j++] = tmp[--i];
    }

    buf[j] = '\0';
}

static void i32_to_dec_str(int32_t value, char *buf){
    uint32_t mag;

    if (buf == 0){
        return;
    }

    if (value < 0){
        *buf++ = '-';
        mag = (uint32_t)(-(value + 1)) + 1U;
        u32_to_dec_str(mag, buf);
    }
    else{
        u32_to_dec_str((uint32_t)value, buf);
    }
}


void LOG_Init(log_output_fn_t output_fn){
	s_output_fn = output_fn;
}

void LOG_SetLevel(log_level_t level){
	s_level = level;
}

log_level_t LOG_GetLevel(void){
	return s_level;
}

void LOG_Write(log_level_t level, const char *tag, const char *msg){
	 if ((level == LOG_LEVEL_OFF) || (level > s_level)){
	        return;
	 }

	 write_prefix(level, tag);
	 out_str((msg != 0) ? msg : "(null)");
	 out_str("\r\n");
}

void LOG_WriteDec(log_level_t level, const char *tag, const char *prefix, int32_t value){
	char num_buf[12];
	 if ((level == LOG_LEVEL_OFF) || (level > s_level)){
	        return;
	 }
	 i32_to_dec_str(value, num_buf);
	 write_prefix(level, tag);
	 out_str((prefix != 0) ? prefix : "");
	 out_str(num_buf);
	 out_str("\r\n");
}
