#pragma once

#include <stdarg.h>

#include "base.h"
#include "mimir.h"

#define S(cstring) {cstring, cstr_length(cstring)}
#define SU(string) (string).buf, (string).len
#define CU(cstring) (cstring), cstr_length(cstring)

typedef struct
{
	char const* buf;
	u32 len;
}
String;

u32 cstr_length(char const* str);
/** Note: works when the str starts with a number **/
b32 cstr_to_u32(u32* out, char const* str, char const** stop);
u32 cstr_find(char const* str, u32 len, char const* substring, u32 sublen);

u32 wstr_length(u16 const* str);

void str_copy(char* dst, char const* src, u32 len);
b32 str_equal(char const* a, char const* b, u32 len);
b32 str_equal_strings(String* a, String* b);

u32 str_find(String* str, String* substr);
u32 str_find_from(String* str, String* substr, u32 start_index);
u32 str_find_char(String* str, char c);
u32 str_find_char_from(String* str, char c, u32 start_index);
u32 str_find_last(char const* str, u32 len, char const* substring, u32 sublen);
String str_file_extension(char const* src, u32 len);

/** Return the index of next whitespace character, starting from `index` **/
u32 str_next_whitespace(String* str, u32 index);
/** Return the index of next non-whitespace character, starting from `index` **/
u32 str_next_nonwhitespace(String* str, u32 index);
b32 str_is_whitespace(char c);
b32 str_is_digit(char c);
b32 str_is_alphabetic(char c);
b32 str_is_alphanumeric(char c);

u64 str_to_u64(char const* str, char const** stop);
i64 str_to_i64(char const* str, char const** stop);
f64 str_to_f64(char const* str, char const** stop);
b32 str_parse_u64(u64* out, char const* str, char const** stop);
b32 str_parse_i64(i64* out, char const* str, char const** stop);
b32 str_parse_f64(f64* out, char const* str, char const** stop);
u64 str_buf_to_u64(char const* buf, u32 len);
i64 str_buf_to_i64(char const* buf, u32 len);
f64 str_buf_to_f64(char const* buf, u32 len);
b32 str_buf_parse_u64(u64* out, char const* buf, u32 len);
b32 str_buf_parse_i64(i64* out, char const* buf, u32 len);
b32 str_buf_parse_f64(f64* out, char const* buf, u32 len);

String str_from_u32(u32 u);
String str_from_u64(u64 u);
String str_from_i32(i32 i);
String str_from_i64(i64 i);
String str_from_f32(f32 value, u32 precision);
String str_from_f64(f64 value, u32 precision);
String str_from_wide_string(u16 const* wide_string);

String str_format(char const* str, ...);

/** String builder ********************************************************************************/

typedef struct
{
	char* buf;
	u32 len;
	u32 cap;
}
Str_Builder;

// Initialization
Str_Builder str_builder_create(void);
void str_builder_init(Str_Builder* builder);
b32 str_builder_init_cap(Str_Builder* builder, u32 cap);
b32 str_builder_alloc(Str_Builder* builder, Arena* arena, u32 cap);

u32 str_builder_space(Str_Builder* builder);

// Appending
u32 str_append(Str_Builder* builder, char const* cstr, ...);
u32 str_append_va(Str_Builder* builder, char const* cstr, va_list args);
u32 str_append_buffer(Str_Builder* builder, char const* buf, u32 len);
u32 str_append_string(Str_Builder* builder, String* string);
u32 str_append_char(Str_Builder* builder, char c);
u32 str_append_u32(Str_Builder* builder, u32 u);
u32 str_append_u64(Str_Builder* builder, u64 u);
u32 str_append_i32(Str_Builder* builder, i32 i);
u32 str_append_i64(Str_Builder* builder, i64 i);
u32 str_append_f32(Str_Builder* builder, f32 f);
u32 str_append_f64(Str_Builder* builder, f64 f, u32 precision);
// with padding
u32 str_append_u32_pad(Str_Builder* builder, u32 u, u32 width, char padding, b32 right_aligned);
u32 str_append_u64_pad(Str_Builder* builder, u64 u, u32 width, char padding, b32 right_aligned);
u32 str_append_i32_pad(Str_Builder* builder, i32 i, u32 width, char padding, b32 right_aligned);
u32 str_append_i64_pad(Str_Builder* builder, i64 i, u32 width, char padding, b32 right_aligned);
u32 str_append_f64_pad(Str_Builder* builder, f64 f, u32 width, char padding, b32 right_aligned);

// Finalize
String str_build(Str_Builder* builder);
