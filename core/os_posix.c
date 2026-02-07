#include "os.h"

#include <sys/mman.h>
#include <unistd.h>
#include <time.h>
#include <stdio.h>

void* os_alloc(u64 size)
{
	void* result = mmap(0, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	return result;
}

b32 os_free(void* data, u64 size)
{
	b32 result = false;
	if (data)
	{
		munmap(data, size);
		result = true;
	}
	return result;
}

OS_Time os_get_time(void)
{
	OS_Time result;
	time_t now;
	struct tm* tm_info;
	time(&now);
	tm_info = localtime(&now);
	result.year = tm_info->tm_year + 1900;
	result.month = tm_info->tm_mon + 1;
	result.day = tm_info->tm_mday;
	result.hour = tm_info->tm_hour;
	result.minute = tm_info->tm_min;
	result.second = tm_info->tm_sec;
	return result;
}

u64 os_file_size(OS_Handle file)
{
  u64 result = 0;
	// LARGE_INTEGER size;
	// b32 file_size_result = GetFileSizeEx(file, &size);
	// if (file_size_result)
	// {
	// 	result = size.QuadPart;
	// }
	return result;
}

b32 os_open(OS_Handle* file, char const* filename, u64 filename_len, OS_FileMode mode)
{
  b32 result = false;
  char const* cfilename = filename;
  char const* mode_str = 0;
  switch(mode)
  {
    case OS_File_read:
      mode_str = "r";
    break;
    case OS_File_write:
      mode_str = "w";
    break;
    case OS_File_write_append:
      mode_str = "a";
    break;
  }
  FILE* f = fopen(cfilename, mode_str);
  if (f)
  {
    *file = (OS_Handle)f;
    result = true;
  }
  return result;
}

b32 os_read(u8* output, OS_Handle file, u64 size)
{
  u32 count = 1;
  b32 result = fread(output, size, count, file) == count;
	// Assert(output != 0);
	// b32 result = false;
	// DWORD bytes_read;
	// b32 read_result = ReadFile(file, buffer, (DWORD)size, &bytes_read, 0);
	// if (read_result && (u64)bytes_read == size)
	// {
	// 	result = true;
	// }
	return result;
}

b32 os_write(OS_Handle file, u8 const* buffer, u64 size)
{
  u32 count = 1;
  b32 result = fwrite(buffer, size, count, file) == count;
	// Assert(file_valid(file));
	// Assert(size <= MAX_U32); // Only supports up to max size of u32 at the moment
	// b32 result = false;
	// DWORD written;
	// b32 write_result = WriteFile(file, buffer, (DWORD)size, &written, 0);
	// result = (write_result && written == (DWORD)size);
	return result;
}

void os_close(OS_Handle file)
{
	//CloseHandle(file);
  fclose(file);
}

OS_Handle os_stdout(void)
{
	//  OS_Handle result = 0;
	// HANDLE handle = GetStdHandle(STD_ERROR_HANDLE);
	// if (handle != INVALID_HANDLE_VALUE)
	//  {
	//    result = (OS_Handle)handle;
	//  }
  OS_Handle result = stdout;
  return result;
}

OS_Handle os_stderr(void)
{
	//  OS_Handle result = 0;
	// HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	// if (handle != INVALID_HANDLE_VALUE)
	//  {
	//    result = (OS_Handle)handle;
	//  }
  OS_Handle result = stderr;
  return result;
}

void os_exit(int code)
{
	exit(code);
}

void os_sleep(u32 milliseconds)
{
	usleep(1000 * milliseconds);
}

//#include <wchar.h>
#include <stdlib.h>

u32 os_wide_string_length(u16 const* wide_string)
{
  u32 result = (u32)wcstombs(0, (wchar_t const*)wide_string, 0);
  return result;
}

u32 os_wide_string_to_string(char* buffer, u16 const* wide_string, u32 max_chars)
{
	u32 result = 0;
	if (max_chars > 0)
	{
    u32 len = os_wide_string_length(wide_string);
    if (len + 1 > max_chars)
    {
      len = max_chars - 1;
    }
    result = (u32)wcstombs(buffer, (wchar_t const*)wide_string, len + 1);
	}
	return result;
}

