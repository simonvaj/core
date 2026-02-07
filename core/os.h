#pragma once

#include "base.h"

#define OS_DEFAULT_PATH_LEN 512

void* os_alloc(u64 size);
b32 os_free(void* data, u64 size);

typedef struct
{
	u32 year;
	u32 month;
	u32 day;
	u32 hour;
	u32 minute;
	u32 second;
}
OS_Time;

OS_Time os_get_time(void);

enum
{
  OS_File_read,
  OS_File_write,
  OS_File_write_append,
};
typedef u32 OS_FileMode;

typedef void* OS_Handle;
typedef void* OS_Window;

OS_Handle os_stdout(void);
OS_Handle os_stderr(void);

u64 os_file_size(OS_Handle file);
b32 os_open(OS_Handle* file, char const* filename, u64 filename_len, OS_FileMode mode);
b32 os_read(u8* output, OS_Handle file, u64 size);
b32 os_write(OS_Handle file, u8 const* buffer, u64 size);
void os_close(OS_Handle file);
void os_exit(int code);
void os_exit_app(int code);
// Don't cleanup
void os_exit_process(uint code);

void os_sleep(u32 milliseconds);

b32 os_window_focused(OS_Window window);

typedef struct
{
	char filename[OS_DEFAULT_PATH_LEN];
	u32 filename_length;
	b32 success;
}
OS_OpenFileResult;

typedef struct
{
	char filename[OS_DEFAULT_PATH_LEN];
	u32 filename_length;
	u32 filter_index;
	b32 success;
}
OS_SaveFileResult;

OS_OpenFileResult os_open_file(char const* filter);
OS_SaveFileResult os_save_file(char const* filter);

b32 os_key_pressed(u8 key);
b32 os_get_window_box(OS_Window window, int* left, int* right, int* bottom, int* top);

u32 os_wide_string_length(u16 const* wide_string);
u32 os_wide_string_to_string(char* buffer, u16 const* wide_string, u32 max_chars);

char* os_get_command_line(void);

/** Windows specific ******************************************************************************/

// Validate window rect to prevent windows from spamming WM_PAINT messages
void os_validate_window(OS_Window window);
