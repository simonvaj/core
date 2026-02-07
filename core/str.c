#include "str.h"

static Arena str_main_allocator;
static Arena str_temp_allocator;

void str_prepare_allocator(Arena* allocator, u64 size, u64 margin)
{
	if (!allocator->size)
	{
		arena_init(allocator, size);
	}
	else if (allocator->pos + margin > allocator->size)
	{
		arena_reset(allocator);
	}
}

void str_prepare_main_allocator(void)
{
	str_prepare_allocator(&str_main_allocator, MB(1), 512);
}

void str_prepare_temp_allocator(void)
{
	str_prepare_allocator(&str_temp_allocator, KB(4), 128);
}

void str_prepare_allocators(void)
{
	str_prepare_main_allocator();
	str_prepare_temp_allocator();
}

u32 cstr_length(char const* cstr)
{
	u32 len = 0;
	while (*cstr++)
	{
		len++;
	}
	return len;
}

b32 cstr_to_u32(u32* out, char const* cstr, char const** stop)
{
	u8 zero = (u8)'0';
	u8 nine = (u8)'9';
	b32 result = false;
	char const* null = 0;
	if (!stop)
	{
		stop = &null;
	}
	*out = 0;
	while (cstr != *stop)
	{
		u8 c = (u8)(*cstr);
		if (c >= zero && c <= nine)
		{
			u8 i = (u8)(c - zero);
			*out *= 10;
			*out += i;
			result = true;
		}
		else
		{
			break;
		}
		cstr++;
	}
	*stop = cstr;
	return result;
}

u32 cstr_find(char const* str, u32 len, char const* substring, u32 sublen)
{
	u32 index = len;
	for (u32 i = 0; i < len && index == len; i++)
	{
		index = i;
		for (u32 j = 0; j < sublen; j++)
		{
			if (str[i + j] != substring[j])
			{
				index = len;
				break;
			}
		}
	}
	return index;
}

u32 cstr_file_extension(char* dst, char const* src, u32 len)
{
	Assert(dst);
	Assert(src);
	u32 ext_len = 0;
	u32 index = str_find_last(src, len, ".", 1);
	if (index < len)
	{
		for (u32 i = index + 1; i < len; i++)
		{
			dst[i - index - 1] = src[i];
			ext_len++;
		}
	}
	return ext_len;
}

u32 wstr_length(u16 const* str)
{
	u32 len = 0;
	while (*str++)
	{
		len++;
	}
	return len;
}

void str_copy(char* dst, char const* src, u32 len)
{
	mim_copy((u8*)dst, (u8*)src, len);
}

b32 str_equal(char const* a, char const* b, u32 len)
{
	b32 result = mim_equal((u8*)a, (u8*)b, len);
	return result;
}

b32 str_equal_strings(String* a, String* b)
{
	b32 result = a == b;
	if (!result)
	{
		if (a->len == b->len)
		{
			result = a->buf == b->buf || str_equal(a->buf, b->buf, b->len);
		}
	}
	return result;
}

u32 str_find(String* str, String* substr)
{
	u32 len = str->len;
	u32 index = len;
	u32 sublen = substr->len;
	for (u32 i = 0; i < len && index == len; i++)
	{
		index = i;
		for (u32 j = 0; j < sublen; j++)
		{
			if (str->buf[i + j] != substr->buf[j])
			{
				index = len;
				break;
			}
		}
	}
	return index;
}

u32 str_find_from(String* str, String* substr, u32 start_index)
{
	u32 len = str->len;
	u32 index = len;
	u32 sublen = substr->len;
	for (u32 i = start_index; i < len && index == len; i++)
	{
		index = i;
		for (u32 j = 0; j < sublen; j++)
		{
			if (str->buf[i + j] != substr->buf[j])
			{
				index = len;
				break;
			}
		}
	}
	return index;
}

u32 str_find_char(String* str, char c)
{
	u32 len = str->len;
	u32 index = 0;
	while (index < len && str->buf[index] != c)
	{
		index++;
	}
	return index;
}

u32 str_find_char_from(String* str, char c, u32 start_index)
{
	u32 len = str->len;
	u32 index = start_index;
	while (index < len && str->buf[index] != c)
	{
		index++;
	}
	return index;
}

u32 str_find_last(char const* str, u32 len, char const* substring, u32 sublen)
{
	u32 index = len;
	if (len > 0 && sublen > 0)
	{
		for (i32 i = len - 1 - (sublen - 1); i >= 0 && index == len; i--)
		{
			index = (u32)i;
			for (u32 j = 0; j < sublen; j++)
			{
				if (str[i + j] != substring[j])
				{
					index = len;
					break;
				}
			}
		}
	}
	return index;
}

String str_file_extension(char const* src, u32 len)
{
	String result = {0};
	u32 index = str_find_last(src, len, ".", 1);
	if (index < len)
	{
		result.buf = src + index;
		result.len = len - index;
	}
	return result;
}

u32 str_next_whitespace(String* str, u32 index)
{
	while (index < str->len && !str_is_whitespace(str->buf[index]))
	{
		index++;
	}
	u32 result = index;
	return result;
}

u32 str_next_nonwhitespace(String* str, u32 index)
{
	while (index < str->len && str_is_whitespace(str->buf[index]))
	{
		index++;
	}
	u32 result = index;
	return result;
}

b32 str_is_whitespace(char c)
{
	b32 result = c == ' ' || c == '\t';
	return result;
}

b32 str_is_digit(char c)
{
	b32 result = c >= '0' && c <= '9';
	return result;
}

b32 str_is_alphabetic(char c)
{
	b32 result = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
	return result;
}

b32 str_is_alphanumeric(char c)
{
	b32 result = str_is_alphabetic(c) || str_is_digit(c);
	return result;
}

u64 str_to_u64(char const* str, char const** stop)
{
	u64 result = 0;
	u8 zero = (u8)'0';
	u8 nine = (u8)'9';
	char const* null = 0;
	if (!stop)
	{
		stop = &null;
	}
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c >= zero && c <= nine)
		{
			break;
		}
		str++;
	}
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c >= zero && c <= nine)
		{
			u8 i = (u8)(c - zero);
			result *= 10;
			result += i;
		}
		else
		{
			break;
		}
		str++;
	}
	*stop = str;
	return result;
}

i64 str_to_i64(char const* str, char const** stop)
{
	i64 result = 0;
	u8 zero = (u8)'0';
	u8 nine = (u8)'9';
	char const* null = 0;
	if (!stop)
	{
		stop = &null;
	}
	b32 is_negative = false;
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c == '-')
		{
			str++;
			is_negative = true;
			break;
		}
		else if (str_is_digit(c) || c == '+')
		{
			break;
		}
		str++;
	}
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c >= zero && c <= nine)
		{
			u8 i = (u8)(c - zero);
			result *= 10;
			result += i;
		}
		else
		{
			break;
		}
		str++;
	}
	*stop = str;
	if (is_negative)
	{
		result = -result;
	}
	return result;
}

f64 str_to_f64(char const* str, char const** stop)
{
	char const* null = 0;
	if (!stop)
	{
		stop = &null;
	}
	f64 result = (f64)str_to_i64(str, stop);
	str = *stop;
	if (str && *str == '.')
	{
		str++;
		f64 factor = 0.1;
		char zero = '0';
		char nine = '9';
		while (str != 0)
		{
			u8 c = (u8)(*str);
			if (c >= zero && c <= nine)
			{
				u8 i = (u8)(c - zero);
				result += (factor * i);
				factor *= 0.1;
			}
			else
			{
				break;
			}
			str++;
		}
	}
	*stop = str;
	return result;
}

b32 str_parse_u64(u64* out, char const* str, char const** stop)
{
	b32 result = false;
	u8 zero = (u8)'0';
	u8 nine = (u8)'9';
	char const* null = 0;
	if (!stop)
	{
		stop = &null;
	}
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c >= zero && c <= nine)
		{
			break;
		}
		str++;
	}
	*out = 0;
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c >= zero && c <= nine)
		{
			u8 i = (u8)(c - zero);
			*out *= 10;
			*out += i;
			result = true;
		}
		else
		{
			break;
		}
		str++;
	}
	*stop = str;
	return result;
}

b32 str_parse_i64(i64* out, char const* str, char const** stop)
{
	b32 result = false;
	u8 zero = (u8)'0';
	u8 nine = (u8)'9';
	char const* null = 0;
	if (!stop)
	{
		stop = &null;
	}
	b32 is_negative = false;
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c == '-')
		{
			str++;
			is_negative = true;
			break;
		}
		else if (c == '+')
		{
			str++;
			break;
		}
		else if (str_is_digit(c))
		{
			break;
		}
		str++;
	}
	*out = 0;
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c >= zero && c <= nine)
		{
			u8 i = (u8)(c - zero);
			*out *= 10;
			*out += i;
			result = true;
		}
		else
		{
			break;
		}
		str++;
	}
	*stop = str;
	if (result && is_negative)
	{
		*out = -(*out);
	}
	return result;
}

b32 str_parse_f64(f64* out, char const* str, char const** stop)
{
	b32 result = false;
	u8 zero = (u8)'0';
	u8 nine = (u8)'9';
	char const* null = 0;
	if (!stop)
	{
		stop = &null;
	}
	b32 is_negative = false;
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c == '-')
		{
			str++;
			is_negative = true;
			break;
		}
		else if (c == '+')
		{
			str++;
			break;
		}
		else if (str_is_digit(c))
		{
			break;
		}
		str++;
	}
	*out = 0;
	while (str != *stop)
	{
		u8 c = (u8)(*str);
		if (c >= zero && c <= nine)
		{
			u8 i = (u8)(c - zero);
			*out *= 10;
			*out += i;
			result = true;
		}
		else
		{
			break;
		}
		str++;
	}
	*stop = str;
	if (str && *str == '.')
	{
		str++;
		f64 factor = 0.1;
		while (str != 0)
		{
			u8 c = (u8)(*str);
			if (c >= zero && c <= nine)
			{
				u8 i = (u8)(c - zero);
				*out += (factor * i);
				factor *= 0.1;
				result = true;
			}
			else
			{
				break;
			}
			str++;
		}
	}
	*stop = str;
	if (result && is_negative)
	{
		*out = -(*out);
	}
	return result;
}

u64 str_buf_to_u64(char const* buf, u32 len)
{
	u64 result = 0;
	while (len-- && str_is_digit(*buf))
	{
		u8 c = (u8)(*buf);
		u8 u = (u8)(c - '0');
		result *= 10;
		result += u;
		buf++;
	}
	return result;
}

i64 str_buf_to_i64(char const* buf, u32 len)
{
	i64 result = 0;
	b32 is_negative = false;
	if (len > 0 && *buf == '-')
	{
		is_negative = true;
		buf++;
		len--;
	}
	result = (i64)str_buf_to_u64(buf, len);
	if (is_negative)
	{
		result = -result;
	}
	return result;
}

f64 str_buf_to_f64(char const* buf, u32 len)
{
	f64 result = 0;
	b32 is_negative = false;
	if (len > 0 && *buf == '-')
	{
		is_negative = true;
		buf++;
		len--;
	}
	while (len-- && str_is_digit(*buf))
	{
		u8 c = (u8)(*buf);
		u8 u = (u8)(c - '0');
		result *= 10;
		result += u;
		buf++;
	}
	if (buf && *buf == '.')
	{
		buf++;
		f64 factor = 0.1;
		char zero = '0';
		char nine = '9';
		while (buf != 0)
		{
			u8 c = (u8)(*buf);
			if (c >= zero && c <= nine)
			{
				u8 i = (u8)(c - zero);
				result += (factor * i);
				factor *= 0.1;
			}
			else
			{
				break;
			}
			buf++;
		}
	}
	if (is_negative)
	{
		result = -result;
	}
	return result;
}

b32 str_buf_parse_u64(u64* out, char const* buf, u32 len)
{
	b32 result = false;
	*out = 0;
	while (len-- && str_is_digit(*buf))
	{
		u8 c = (u8)(*buf);
		u8 u = (u8)(c - '0');
		*out *= 10;
		*out += u;
		buf++;
		result = true;
	}
	return result;
}

b32 str_buf_parse_i64(i64* out, char const* buf, u32 len)
{
	b32 is_negative = false;
	if (len > 0 && *buf == '-')
	{
		is_negative = true;
		buf++;
		len--;
	}
	u64 u = 0;
	b32 result = str_buf_parse_u64(&u, buf, len);
	if (result)
	{
		*out = (i64)u;
		if (is_negative)
		{
			*out = -(*out);
		}
	}
	return result;
}

b32 str_buf_parse_f64(f64* out, char const* buf, u32 len)
{
	b32 result = false;
	b32 is_negative = false;
	if (len > 0 && *buf == '-')
	{
		is_negative = true;
		buf++;
		len--;
	}
	*out = 0.0;
	while (len-- && str_is_digit(*buf))
	{
		u8 c = (u8)(*buf);
		u8 u = (u8)(c - '0');
		*out *= 10;
		*out += u;
		buf++;
		result = true;
	}
	if (buf && *buf == '.')
	{
		buf++;
		f64 factor = 0.1;
		char zero = '0';
		char nine = '9';
		while (buf != 0)
		{
			u8 c = (u8)(*buf);
			if (c >= zero && c <= nine)
			{
				u8 i = (u8)(c - zero);
				*out += (factor * i);
				factor *= 0.1;
				result = true;
			}
			else
			{
				break;
			}
			buf++;
		}
	}
	if (is_negative)
	{
		*out = -(*out);
	}
	return result;
}

String str_from_u32(u32 u)
{
	String result = str_from_u64(u);
	return result;
}

String str_from_u64(u64 u)
{
	str_prepare_allocators();
	Str_Builder builder;
	str_builder_init_cap(&builder, 32);
	str_append_u64(&builder, u);
	String result = str_build(&builder);
	return result;
}

String str_from_i32(i32 i)
{
	String result = str_from_i64(i);
	return result;
}

String str_from_i64(i64 i)
{
	str_prepare_allocators();
	Str_Builder builder;
	str_builder_init_cap(&builder, 32);
	str_append_i64(&builder, i);
	String result = str_build(&builder);
	return result;
}

String str_from_f32(f32 f, u32 precision)
{
	String result = str_from_f64(f, precision);
	return result;
}

String str_from_f64(f64 f, u32 precision)
{
	str_prepare_allocators();
	Str_Builder builder;
	str_builder_init_cap(&builder, 32);
	str_append_f64(&builder, f, precision);
	String result = str_build(&builder);
	return result;
}

String str_from_wide_string(u16 const* wide_string)
{
	u32 length = wstr_length(wide_string);
	str_prepare_allocators();
	Str_Builder builder;
	str_builder_init_cap(&builder, length);
	builder.len = os_wide_string_to_string(builder.buf, wide_string, length);
	String result = str_build(&builder);
	return result;
}

u32 str_append_u32(Str_Builder* builder, u32 u)
{
	u32 result = str_append_u64(builder, u);
	return result;
}

u32 str_append_u64(Str_Builder* builder, u64 u)
{
	u32 count = 0;
	char str[32];
	do
	{
		char rem = (char)(u % 10);
		char c = '0' + rem;
		str[count++] = c;
		u = u / 10;
	} while (u > 0);
	u32 len_before = builder->len;
	while (count-- && builder->len < builder->cap)
	{
		builder->buf[builder->len++] = str[count];
	}
	u32 result = builder->len - len_before;
	return result;
}

u32 str_append_i32(Str_Builder* builder, i32 i)
{
	u32 result = str_append_i64(builder, i);
	return result;
}

u32 str_append_i64(Str_Builder* builder, i64 i)
{
	u32 len_before = builder->len;
	if (i < 0 && builder->len < builder->cap)
	{
		builder->buf[builder->len++] = '-';
		i = -i;
	}
	str_append_u64(builder, (u64)i);
	u32 result = builder->len - len_before;
	return result;
}

u32 str_append_f64(Str_Builder* builder, f64 f, u32 precision)
{
	u32 len_before = builder->len;
	if (f < 0 && builder->len < builder->cap)
	{
		builder->buf[builder->len++] = '-';
		f = -f;
	}
	f64 mul = 1.0;
	for (u32 i = 0; i < precision; i++)
	{
		mul = mul * 10.0;
	}
	f = (f * mul + 0.51);
	u64 u = (u64)f;
	char str[32];
	u32 count = 0;
	do
	{
		char rem = (char)(u % 10);
		char c = '0' + rem;
		str[count++] = c;
		u = u / 10;
		if (count == precision)
		{
			str[count++] = '.';
			if (u == 0)
			{
				str[count++] = '0';
			}
		}
	} while (u > 0 || count < precision);
	while (count-- && builder->len < builder->cap)
	{
		builder->buf[builder->len++] = str[count];
	}
	u32 result = builder->len - len_before;
	return result;
}

u32 str_append_u32_pad(Str_Builder* builder, u32 u, u32 width, char padding, b32 right_aligned)
{
	u32 result = str_append_u64_pad(builder, u, width, padding, right_aligned);
	return result;
}

u32 str_append_u64_pad(Str_Builder* builder, u64 u, u32 width, char padding, b32 right_aligned)
{
	char str[32];
	u32 count = 0;
	do
	{
		char rem = (char)(u % 10);
		char c = '0' + rem;
		str[count++] = c;
		u = u / 10;
	} while (u > 0);
	if (count > width)
	{
		width = count;
	}
	u32 len_before = builder->len;
	while (width-- && builder->len < builder->cap)
	{
		if (right_aligned)
		{
			builder->buf[builder->len++] = width >= count ? padding : str[width];
		}
		else
		{
			if (builder->len - len_before < count)
			{
				builder->buf[builder->len++] = str[width];
			}
			else
			{
				builder->buf[builder->len++] = padding != '0' ? padding : ' ';
			}
		}
	}
	u32 result = builder->len - len_before;
	return result;
}

u32 str_append_i32_pad(Str_Builder* builder, i32 i, u32 width, char padding, b32 right_aligned)
{
	u32 result = str_append_u64_pad(builder, i, width, padding, right_aligned);
	return result;
}

u32 str_append_i64_pad(Str_Builder* builder, i64 i, u32 width, char padding, b32 right_aligned)
{
	char str[32];
	u32 count = 0;
	b32 is_negative = false;
	if (i < 0)
	{
		is_negative = true;
		i = -i;
	}
	do
	{
		char rem = (char)(i % 10);
		char c = '0' + rem;
		str[count++] = c;
		i = i / 10;
	} while (i > 0);
	if (is_negative)
	{
		str[count++] = '-';
	}
	if (count > width)
	{
		width = count;
	}
	u32 len_before = builder->len;
	while (width-- && builder->len < builder->cap)
	{
		if (right_aligned)
		{
			builder->buf[builder->len++] = width >= count ? padding : str[width];
		}
		else
		{
			if (count)
			{
				count--;
				builder->buf[builder->len++] = str[count];
			}
			else
			{
				builder->buf[builder->len++] = padding != '0' ? padding : ' ';
			}
		}
	}
	u32 result = builder->len - len_before;
	return result;
}

u32 str_append_buffer_pad(Str_Builder* builder, char const* buf, u32 len, u32 width, char padding, b32 right_aligned)
{
	u32 len_before = builder->len;
	if (right_aligned)
	{
		if (width < len)
		{
			width = len;
		}
		u32 j = 0;
		while (width-- && builder->len < builder->cap)
		{
			if (width >= len)
			{
				builder->buf[builder->len++] = padding;
			}
			else
			{
				builder->buf[builder->len++] = buf[j++];
			}
		}
	}
	else
	{
		u32 space = str_builder_space(builder);
		if (len > space)
		{
			len = space;
		}
		if (width < len)
		{
			width = len;
		}
		str_copy(builder->buf + builder->len, buf, len);
		for (u32 i = len; i < width && builder->len < builder->cap; i++)
		{
			builder->buf[builder->len++] = padding;
		}
	}
	u32 result = builder->len - len_before;
	return result;
}

typedef enum
{
	Str_PlaceholderType_undefined,
	Str_PlaceholderType_percent,
	Str_PlaceholderType_float,
	Str_PlaceholderType_unsigned,
	Str_PlaceholderType_u64,
	Str_PlaceholderType_integer,
	Str_PlaceholderType_string,
	Str_PlaceholderType_char,
	Str_PlaceholderType_bool,
	Str_PlaceholderType_buffer,
}
Str_PlaceholderType;

typedef struct
{
	Str_PlaceholderType type;
	u32 width;
	u32 precision;
	u32 pos;
	u32 end;
	char label[32];
	b32 right_aligned;
	char padding;
	u8 _padding[3];
}
Str_Placeholder;

typedef struct
{
	char const* source;
	u32 size;
	u32 pos;
	Str_Placeholder* placeholders;
	u32 placeholder_count;
	b32 had_error;
}
Str_FormatParser;


b32 str_format_parser_finished(Str_FormatParser* parser)
{
	b32 result = parser->pos >= parser->size;
	return result;
}

#if defined(IO)
void str_format_log_error(Str_FormatParser* parser)
{
	Assert(parser->pos < 256);
	char whitespace[256];
	for (u32 i = 0; i < parser->pos; i++)
	{
		whitespace[i] = ' ';
	}
	whitespace[parser->pos] = '\0';
	char buf[128];
	Assert(str_length(buf) < 100);
	//Err("Format error at %u", parser->pos + 1);
	fprintf(stderr, "Format error at %u", parser->pos + 1);
	u32 len = str_format(buf, "		%B", parser->source, parser->pos);
	io_stdout(buf, len);

	len = str_format(buf, "\033[1;31m%c\033[0m", parser->source[parser->pos]);
	io_stdout(buf, len);

	u32 count = parser->size - parser->pos;
	if (count > 0)
	{
		char const* data = parser->source + parser->pos + 1;
		len = str_format(buf, "%B\n		%s\033[1;31m^\033[0m\n", data, count, whitespace);
		io_stdout(buf, len);
	}
}
#endif

b32 str_format_parse_unsigned(Str_FormatParser* parser, u32* u)
{
	char const* src = parser->source + parser->pos;
	char const* stop = 0;
	b32 result = cstr_to_u32(u, src, &stop);
	if (result)
	{
		u32 len = (u32)(stop - src);
		parser->pos += len;
		result = true;
	}
	return result;
}

b32 str_format_parse_colon(Str_FormatParser* parser)
{
	b32 result = false;
	u8 val = parser->source[parser->pos];
	if (val == ':')
	{
		parser->pos++;
		result = true;
	}
	return result;
}

b32 str_format_parse_dot(Str_FormatParser* parser)
{
	b32 result = false;
	u8 val = parser->source[parser->pos];
	if (val == '.')
	{
		parser->pos++;
		result = true;
	}
	return result;
}

b32 str_format_parse_percent(Str_FormatParser* parser)
{
	b32 result = false;
	if (parser->source[parser->pos] == '%')
	{
		parser->pos++;
		result = true;
	}
	return result;
}

b32 str_format_parse_placeholder_type(Str_FormatParser* parser, Str_Placeholder* placeholder)
{
	b32 result = true;
	if (placeholder->type == Str_PlaceholderType_float)
	{
		if (parser->source[parser->pos] != 'f')
		{
#if defined(IO)
			str_format_log_error(parser);
#endif
			parser->had_error = true;
			result = false;
		}
	}
	else
	{
		switch (parser->source[parser->pos])
		{
			case 's':
				placeholder->type = Str_PlaceholderType_string;
				break;
			case 'i':
			case 'd':
				placeholder->type = Str_PlaceholderType_integer;
				break;
			case 'f':
				placeholder->type = Str_PlaceholderType_float;
				break;
			case 'u':
				placeholder->type = Str_PlaceholderType_unsigned;
				break;
			case 'l':
				{
					u64 pos = parser->pos + 1;
					if (parser->source[pos] == 'l' && parser->source[pos + 1] == 'u')
					{
						placeholder->type = Str_PlaceholderType_u64;
						parser->pos += 2;
					}
					break;
				}
			case 'c':
				placeholder->type = Str_PlaceholderType_char;
				break;
			case 'b':
				placeholder->type = Str_PlaceholderType_bool;
				break;
			case 'B':
				placeholder->type = Str_PlaceholderType_buffer;
				break;
			default:
				result = false;
				break;
		}
	}
	if (result)
	{
		parser->pos++;
	}
	return result;
}

b32 str_format_parse_close_brace(Str_FormatParser* parser)
{
	b32 result = false;
	if (parser->source[parser->pos] == '}')
	{
		parser->pos++;
		result = true;
	}
	return result;
}

b32 str_format_parse_dash(Str_FormatParser* parser, Str_Placeholder* placeholder)
{
	b32 result = false;
	if (parser->source[parser->pos] == '-')
	{
		placeholder->right_aligned = false;
		parser->pos++;
		result = true;
	}
	return result;
}

b32 str_format_parse_padding(Str_FormatParser* parser, Str_Placeholder* placeholder)
{
	b32 result = false;
	char val = parser->source[parser->pos];
	if (val == '0' || val == ' ')
	{
		placeholder->padding = val;
		parser->pos++;
		result = true;
	}
	return result;
}

b32 str_format_parse_placeholder(Str_FormatParser* parser)
{
	b32 result = false;
	if (str_format_parse_percent(parser))
	{
		Str_Placeholder* placeholder = parser->placeholders + parser->placeholder_count;
		placeholder->type = Str_PlaceholderType_undefined;
		placeholder->pos = parser->pos - 1;
		placeholder->precision = 6;
		placeholder->width = 0;
		placeholder->right_aligned = true;
		placeholder->padding = ' ';
		if (str_format_parse_percent(parser))
		{
			placeholder->type = Str_PlaceholderType_percent;
		}
		else
		{
			str_format_parse_dash(parser, placeholder);
			str_format_parse_padding(parser, placeholder);
			str_format_parse_unsigned(parser, &placeholder->width);
			if (str_format_parse_dot(parser))
			{
				placeholder->type = Str_PlaceholderType_float;
				if (!str_format_parse_unsigned(parser, &placeholder->precision))
				{
#if defined(IO)
					str_format_log_error(parser);
#endif
					parser->had_error = true;
				}
			}
			if (!str_format_parse_placeholder_type(parser, placeholder))
			{
				if (!parser->had_error)
				{
					parser->had_error = true;
#if defined(IO)
					str_format_log_error(parser);
#endif
				}
			}
		}
		if (!parser->had_error)
		{
			placeholder->end = parser->pos;
		}
		result = true;
	}
	return result;
}

void str_format_find_placeholders(Str_FormatParser* parser)
{
	while (!parser->had_error && !str_format_parser_finished(parser))
	{
		if (str_format_parse_placeholder(parser))
		{
			parser->placeholder_count++;
		}
		else
		{
			parser->pos++;
		}
	}
}

u32 str_format_from_placeholder(Str_Builder* builder, Str_Placeholder* placeholder, va_list* args)
{
	u32 len = 0;
	switch (placeholder->type)
	{
		case Str_PlaceholderType_integer:
		{
			i32 value = va_arg(*args, i32);
			len += str_append_i32(builder, value);
		} break;

		case Str_PlaceholderType_unsigned:
		{
			u32 value = va_arg(*args, u32);
			len += str_append_u32_pad(
				builder,
				value,
				placeholder->width,
				placeholder->padding,
				placeholder->right_aligned);
		} break;

		case Str_PlaceholderType_u64:
		{
			u64 value = va_arg(*args, u64);
			len += str_append_u64_pad(
				builder,
				value,
				placeholder->width,
				placeholder->padding,
				placeholder->right_aligned);
		} break;

		case Str_PlaceholderType_float:
		{
			f64 value = va_arg(*args, f64);
			char buffer[32];
			Str_Builder temp_builder;
			temp_builder.buf = buffer;
			temp_builder.len = 0;
			temp_builder.cap = ArrayCount(buffer);
			u32 count = str_append_f64(&temp_builder, value, placeholder->precision);
			count = str_append_buffer_pad(builder, temp_builder.buf, count, placeholder->width, placeholder->padding, placeholder->right_aligned);
			len += count;
		} break;

		case Str_PlaceholderType_string:
		{
			char const* str = va_arg(*args, char const*);
			if (str)
			{
				u32 count = str_append_buffer_pad(builder, str, cstr_length(str), placeholder->width, placeholder->padding, placeholder->right_aligned);
				len += count;
			}
		} break;

		case Str_PlaceholderType_char:
		{
			if (builder->len < builder->cap)
			{
				char* value = va_arg(*args, char*);
				builder->buf[builder->len++] = *value;
			}
		} break;

		case Str_PlaceholderType_bool:
		{
			b32 value = va_arg(*args, b32);
			char const* buf;
			u32 count = 0;
			if (value)
			{
				buf = "true";
				count = 4;
			}
			else
			{
				buf = "false";
				count = 5;
			}
			len += str_append_buffer_pad(builder, buf, count, placeholder->width, placeholder->padding, placeholder->right_aligned);
		} break;

		case Str_PlaceholderType_buffer:
		{
			char* buffer = va_arg(*args, char*);
			u32 count = va_arg(*args, u32);
			if (count < 4096)
			{
				len += str_append_buffer_pad(builder, buffer, count, placeholder->width, placeholder->padding, placeholder->right_aligned);
			}
			else
			{
#if defined(IO)
				//Err("Format error: Invalid input for buffer placeholder: count: %u", count);
#endif
			}
		} break;

		case Str_PlaceholderType_percent:
		{
			if (builder->len < builder->cap)
			{
				builder->buf[builder->len++] = '%';
			}
		} break;

		case Str_PlaceholderType_undefined:
		{
			Assert(false);
		} break;

	}
	return len;
}

String str_format(char const* cstr, ...)
{
	str_prepare_allocators();
	Str_Builder builder;
	str_builder_init(&builder);
	va_list args;
	va_start(args, cstr);
	u32 len = str_append_va(&builder, cstr, args);
	va_end(args);
	String result = {0};
	if (len)
	{
		result = str_build(&builder);
	}
	return result;
}

Str_Builder str_builder_create(void)
{
	Str_Builder builder;
	str_builder_init(&builder);
	return builder;
}

b32 str_builder_init_cap(Str_Builder* builder, u32 cap)
{
	str_prepare_allocators();
	b32 result = str_builder_alloc(builder, &str_main_allocator, cap);
	return result;
}

void str_builder_init(Str_Builder* builder)
{
	str_builder_init_cap(builder, KB(1));
}

b32 str_builder_alloc(Str_Builder* builder, Arena* allocator, u32 cap)
{
	b32 result = false;
	if (arena_space(allocator) >= cap)
	{
		builder->buf = (char*)arena_push(allocator, cap);
		builder->len = 0;
		builder->cap = cap;
		result = true;
	}
	return result;
}

u32 str_builder_space(Str_Builder* builder)
{
	Assert(builder->cap >= builder->len);
	u32 result = builder->cap - builder->len;
	return result;
}

u32 str_append_va(Str_Builder* builder, char const* cstr, va_list args)
{
	Assert(builder);
	Str_Placeholder placeholders[32];
	Str_FormatParser parser = {0};
	parser.source = cstr;
	parser.size = cstr_length(cstr);
	parser.placeholders = placeholders;
	str_format_find_placeholders(&parser);
	u32 len_before = builder->len;
	if (!parser.had_error)
	{
		u32 at = 0;
		for (u32 i = 0; i < parser.placeholder_count; i++)
		{
			Str_Placeholder* placeholder = parser.placeholders + i;
			if (placeholder->pos > at)
			{
				str_append_buffer(builder, parser.source + at, placeholder->pos - at);
			}
			str_format_from_placeholder(builder, placeholder, (va_list*)&args);
			at = placeholder->end;
		}
		if (parser.size > at)
		{
			str_append_buffer(builder, parser.source + at, parser.size - at);
		}
	}
	u32 result = builder->len - len_before;
	return result;
}

u32 str_append(Str_Builder* builder, char const* cstr, ...)
{
	va_list args;
	va_start(args, cstr);
	u32 result = str_append_va(builder, cstr, args);
	va_end(args);
	return result;
}

u32 str_append_char(Str_Builder* builder, char c)
{
  u32 result = 0;
  if (builder->len < builder->cap)
  {
    builder->buf[builder->len++] = c;
    result++;
  }
  return result;
}

u32 str_append_buffer(Str_Builder* builder, char const* buf, u32 len)
{
	u32 space = str_builder_space(builder);
	if (space < len)
	{
		len = space;
	}
	for (u32 i = 0; i < len; i++)
	{
		builder->buf[builder->len++] = buf[i];
	}
	return len;
}

String str_build(Str_Builder* builder)
{
	String result;
	result.buf = builder->buf;
	result.len = builder->len;
	return result;
}
