#include "log.h"

#include <stdarg.h>

// #define EndPrint io_stdout(CSTR_UNPACK("\033[0m"))

// #define BeginPrintRed io_stdout(CSTR_UNPACK("\033[0;31m"))
// #define BeginPrintBoldRed io_stdout(CSTR_UNPACK("\033[1;31m"))
// #define PrintRed ENCLOSE(BeginPrintRed, EndPrint)
// #define PrintBoldRed ENCLOSE(BeginPrintBoldRed, EndPrint)

// #define BeginPrintGreen io_stdout(CSTR_UNPACK("\033[0;32m"))
// #define BeginPrintBoldGreen io_stdout(CSTR_UNPACK("\033[1;32m"))
// #define PrintGreen ENCLOSE(BeginPrintGreen, EndPrint)
// #define PrintBoldGreen ENCLOSE(BeginPrintBoldGreen, EndPrint)

// #define BeginPrintBlue io_stdout(CSTR_UNPACK("\033[0;34m"))
// #define BeginPrintBoldBlue io_stdout(CSTR_UNPACK("\033[1;34m"))
// #define PrintBlue ENCLOSE(BeginPrintBlue, EndPrint)
// #define PrintBoldBlue ENCLOSE(BeginPrintBoldBlue, EndPrint)

// #define BeginPrintYellow io_stdout(CSTR_UNPACK("\033[0;93m"))
// #define BeginPrintBoldYellow io_stdout(CSTR_UNPACK("\033[1;93m"))
// #define PrintYellow ENCLOSE(BeginPrintYellow, EndPrint)
// #define PrintBoldYellow ENCLOSE(BeginPrintBoldYellow, EndPrint)

// #define BeginPrintCyan io_stdout(CSTR_UNPACK("\033[0;36m"))
// #define BeginPrintBoldCyan io_stdout(CSTR_UNPACK("\033[1;36m"))
// #define PrintCyan ENCLOSE(BeginPrintCyan, EndPrint)
// #define PrintBoldCyan ENCLOSE(BeginPrintBoldCyan, EndPrint)

#define LOG_COLOR_ESCAPE "\033["

OS_Handle log_sinks[4] = {0, 0, 0, 0};
static char const* log_strings[4] = {"[INFO ]", "[WARN ]", "[ERROR]", "[DEBUG]"};
static Log_Color log_colors[4] = {Log_bright_white, Log_yellow, Log_red, Log_cyan};
static u32 log_font_weights[4] = {0, 1, 1, 0};

void log_set_sink(Log_Level level, OS_Handle sink)
{
	log_sinks[level] = sink;
}

void log_setup_default(void)
{
	OS_Handle stdout = os_stdout();
	OS_Handle stderr = os_stderr();
	log_sinks[Log_info] = stdout;
	log_sinks[Log_warn] = stdout;
	log_sinks[Log_err] = stderr;
	log_sinks[Log_debug] = stdout;
}

void log_internal(char const* msg, u32 level, va_list args)
{
	if (!log_sinks[level])
	{
		log_setup_default();
	}
	Str_Builder builder;
	str_builder_init(&builder);
	OS_Time time = os_get_time();
	str_append(&builder, "[%02u:%02u:%02u]", time.hour, time.minute, time.second);
	if (log_colors_on)
	{
		str_append(&builder, "%s%u;%um", LOG_COLOR_ESCAPE, log_font_weights[level], log_colors[level]);
	}
	str_append(&builder, " %s ", log_strings[level]);
	str_append_va(&builder, msg, args);
	if (log_colors_on)
	{
		str_append(&builder, "%s%um", LOG_COLOR_ESCAPE, 0);
	}
	str_append_char(&builder, '\n');
	String string = str_build(&builder);
	os_write(log_sinks[level], (void*)string.buf, string.len);
}

void log_info(char const* msg, ...)
{
	va_list args;
	va_start(args, msg);
	log_internal(msg, Log_info, args);
	va_end(args);
}

void log_warn(char const* msg, ...)
{
	va_list args;
	va_start(args, msg);
	log_internal(msg, Log_warn, args);
	va_end(args);
}

void log_err(char const* msg, ...)
{
	va_list args;
	va_start(args, msg);
	log_internal(msg, Log_err, args);
	va_end(args);
}

void log_debug(char const* msg, ...)
{
	va_list args;
	va_start(args, msg);
	log_internal(msg, Log_debug, args);
	va_end(args);
}

