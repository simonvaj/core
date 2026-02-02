#ifndef LOG_H
#define LOG_H

#include "os.h"

enum
{
  Log_info,
  Log_warn,
  Log_err,
  Log_debug,
};
typedef u32 Log_Level;

enum
{
	Log_reset = 0,
	Log_red = 31,
	Log_green= 32,
	Log_blue = 34,
	Log_cyan = 36,
	Log_white = 37,
	Log_yellow = 93,
	Log_bright_white = 97,
};
typedef u32 Log_Color;

b32 log_colors_on;

void log_set_sink(Log_Level level, OS_Handle sink);
void log_setup_default(void);

void log_info(char const* msg, ...);
void log_warn(char const* msg, ...);
void log_err(char const* msg, ...);
void log_debug(char const* msg, ...);

#endif
