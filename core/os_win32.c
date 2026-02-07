#include "os.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <commdlg.h> // Used for opening file dialogs, used when browsing a file

///	D3D11 libraries and inclde	///////////////////////////////////////////////
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "d3dcompiler")

#pragma warning(push)
#pragma warning(disable: 4820 4201 4115)
#define CINTERFACE
#define COBJMACROS
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#pragma warning(pop)

void* os_alloc(u64 size)
{
	void* result = VirtualAlloc(0, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	return result;
}

b32 os_free(void* data, u64 size)
{
	size;
	b32 result = (b32)VirtualFree(data, 0, MEM_RELEASE);
	return result;
}

OS_Time os_get_time(void)
{
	OS_Time time;
	SYSTEMTIME systemtime;
	GetLocalTime(&systemtime);
	time.year = (u32)systemtime.wYear;
	time.month = (u32)systemtime.wMonth;
	time.day = (u32)systemtime.wDay;
	time.hour = (u32)systemtime.wHour;
	time.minute = (u32)systemtime.wMinute;
	time.second = (u32)systemtime.wSecond;
	return time;
}

OS_Handle os_stdout(void)
{
	OS_Handle result = 0;
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	if (handle != INVALID_HANDLE_VALUE)
	{
		result = (OS_Handle)handle;
	}
	return result;
}

OS_Handle os_stderr(void)
{
	OS_Handle result = 0;
	HANDLE handle = GetStdHandle(STD_ERROR_HANDLE);
	if (handle != INVALID_HANDLE_VALUE)
	{
		result = (OS_Handle)handle;
	}
	return result;
}

u64 os_file_size(OS_Handle file)
{
	u64 result = 0;
	LARGE_INTEGER size;
	b32 file_size_result = GetFileSizeEx(file, &size);
	if (file_size_result)
	{
		result = size.QuadPart;
	}
	return result;
}

b32 os_open(OS_Handle* file, char const* filename, u64 filename_len, OS_FileMode mode)
{
	b32 result = true;
	char buffer[512];
	for (u32 i = 0; i < filename_len; i++)
	{
		buffer[i] = filename[i];
	}
	buffer[filename_len] = '\0';
	HANDLE file_handle = 0;
	switch (mode)
	{
		case OS_File_read:
			file_handle = CreateFileA(
				buffer, GENERIC_READ, FILE_SHARE_READ, 0,
				OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
		break;

		case OS_File_write:
			file_handle = CreateFileA(
				buffer, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		break;

		case OS_File_write_append:
			file_handle = CreateFileA(
				buffer, FILE_APPEND_DATA, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		break;

		default:
			result = false;
		break;
	}
	if (result)
	{
		if (file_handle != INVALID_HANDLE_VALUE)
		{
			*file = (OS_Handle)file_handle;
		}
		else
		{
			result = false;
		}
	}
	return result;
}

b32 os_read(u8* output, OS_Handle file, u64 size)
{
	Assert(file != INVALID_HANDLE_VALUE);
	Assert(output != 0);
	b32 result = false;
	DWORD bytes_read;
	b32 read_result = ReadFile(file, output, (DWORD)size, &bytes_read, 0);
	if (read_result && (u64)bytes_read == size)
	{
		result = true;
	}
	return result;
}

b32 os_write(OS_Handle file, u8 const* buffer, u64 size)
{
	Assert(file != INVALID_HANDLE_VALUE);
	Assert(size <= MAX_U32); // TODO: Only supports up to max size of u32 at the moment
	b32 result = false;
	DWORD written;
	b32 write_result = WriteFile(file, buffer, (DWORD)size, &written, 0);
	result = (write_result && written == (DWORD)size);
	return result;
}

void os_close(OS_Handle file)
{
	CloseHandle(file);
}

void os_exit(int code)
{
	exit(code);
}

void os_exit_app(int code)
{
	PostQuitMessage(code);
}

void os_exit_process(uint code)
{
	ExitProcess(code);
}

void os_sleep(u32 milliseconds)
{
	Sleep(milliseconds);
}

OS_OpenFileResult os_open_file(char const* filter)
{
	OS_OpenFileResult result = {0};
	char current_folder[MAX_PATH];
	GetCurrentDirectoryA(MAX_PATH, current_folder);
	DEFER(SetCurrentDirectoryA(current_folder))
	{
		OPENFILENAME ofn = {0};
		ofn.lStructSize = sizeof(ofn);
		ofn.lpstrFilter = filter;
		ofn.lpstrFile = result.filename;
		ofn.nMaxFile = MAX_PATH;
		ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
		if (GetOpenFileName(&ofn))
		{
			result.filename_length = cstr_length(result.filename);
			result.success = true;
		}
	}
	return result;
}

OS_SaveFileResult os_save_file(char const* filter)
{
	OS_SaveFileResult result = {0};
	char current_folder[MAX_PATH];
	GetCurrentDirectoryA(MAX_PATH, current_folder);
	DEFER(SetCurrentDirectoryA(current_folder))
	{
		OPENFILENAME ofn = {0};
		ofn.lStructSize = sizeof(ofn);
		ofn.lpstrFilter = filter;
		ofn.lpstrFile = result.filename;
		ofn.nMaxFile = MAX_PATH;
		ofn.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
		if (GetSaveFileName(&ofn))
		{
			result.filename_length = cstr_length(result.filename);
			result.filter_index = ofn.nFilterIndex;
			result.success = true;
		}
	}
	return result;
}

b32 os_window_focused(OS_Window window)
{
	HWND fg_window = GetForegroundWindow();
	b32 result = (HWND)window == fg_window;
	return result;
}

b32 os_key_pressed(u8 key)
{
	b32 result = key & 0x80;
	return result;
}

b32 os_get_window_box(OS_Window window, int* left, int* right, int* bottom, int* top)
{
	b32 success = false;
	RECT rect;
	if (GetWindowRect(window, &rect))
	{
		*left = rect.left;
		*right = rect.right;
		*bottom = rect.bottom;
		*top = rect.top;
		success = true;
	}
	return success;
}

u32 os_wide_string_length(u16 const* wide_string)
{
	u32 result = (u32)WideCharToMultiByte(CP_UTF8, 0, wide_string, -1, 0, 0, 0, 0);
	return result;
}

u32 os_wide_string_to_string(char* buffer, u16 const* wide_string, u32 max_chars)
{
	u32 result = 0;
	if (max_chars > 0)
	{
		result = (u32)WideCharToMultiByte(CP_UTF8, 0, wide_string, -1, buffer, max_chars, 0, 0);
	}
	return result;
}

char* os_get_command_line(void)
{
	char* result = GetCommandLine();
	return result;
}

void os_validate_window(OS_Window window)
{
	ValidateRect(window, 0);
}