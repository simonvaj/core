#include "mimir.h"

void* mim_alloc(u64 size)
{
	void* result = os_alloc(size);
	return result;
}

b32 mim_free(void* data, u64 size)
{
	b32 result = os_free(data, size);
	return result;
}

// TODO: optimize
void mim_copy(void* dst, void* src, u64 size)
{
	Assert(dst);
	Assert(src);
	u64 count = size / 8;
	// u64 rem = size % 8;
	u64* dst64 = (u64*)dst;
	u64* src64 = (u64*)src;
	for (u64 i = 0; i < count; i++)
	{
		dst64[i] = src64[i];
	}
	// if (rem > 0)
	// {
	// 	dst += count * 8;
	// 	src += count * 8;
	// 	for (u64 i = 0; i < rem; i++)
	// 	{
	// 		dst[i] = src[i];
	// 	}
	// }
}

// TODO: optimize
b32 mim_equal(u8* dst, u8* src, u64 size)
{
	Assert(dst);
	Assert(src);
	b32 result = true;
	if (dst != src)
	{
		u64 count = size / 8;
		u64 rem = size % 8;
		u64* dst64 = (u64*)dst;
		u64* src64 = (u64*)src;
		for (u64 i = 0; i < count && result; i++)
		{
			result = dst64[i] == src64[i];
		}
		if (result && rem > 0)
		{
			dst += count * 8;
			src += count * 8;
			for (u64 i = 0; i < rem && result; i++)
			{
				result = dst[i] == src[i];
			}
		}
	}
	return result;
}

// TODO: optimize
void mim_fill(void* data, u64 size, u64 value)
{
	u64 count = size / 8;
	u64* arr = (u64*)data;
	for (u64 i = 0; i < count; i++)
	{
		arr[i] = value;
	}
}

void mim_zero(void* data, u64 size)
{
	mim_fill(data, size, 0);
	u64 count = size / 8;
	u8* bytes = (u8*)data;
	for (u64 i = count * 8; i < size; i++)
	{
		bytes[i] = 0;
	}
}

u64 mim_align16(u64 value)
{
	u64 result = (value + 15) & ~15;
	return result;
}

u8* arena_pointer(Arena* arena)
{
	u8* result = arena->base + arena->pos;
	return result;
}

u64 arena_space(Arena* arena)
{
	Assert(arena);
	Assert(arena->size >= arena->pos);
	u64 result = arena->size - arena->pos;
	return result;
}

Arena* arena_create(u64 size)
{
	Assert(size > sizeof(Arena));
  Arena* arena = 0;
	u8* data = (u8*)mim_alloc(size);
	if (data)
	{
    arena = (Arena*)data;
		arena->size = size;
		arena->pos = sizeof(Arena);
		arena->scratch_count = 0;
		arena->base = data;
		arena->reserved = false;
	}
	return arena;
}

void arena_init(Arena* arena, u64 size)
{
	u8* data = (u8*)mim_alloc(size);
	if (data)
	{
		arena->size = size;
		arena->pos = 0;
		arena->scratch_count = 0;
		arena->base = data;
		arena->reserved = false;
	}
}

b32 arena_destroy(Arena* arena)
{
	Assert(arena);
	Assert(arena->base);
	Assert(!(arena->reserved));
	b32 result = mim_free(arena->base, arena->size);
	arena->size = 0;
	arena->pos = 0;
	return result;
}

u8* arena_push(Arena* arena, u64 size)
{
	Assert(arena->base);
	Assert(arena->pos + size <= arena->size);
	Assert(!(arena->reserved));
	u8* result = arena->base + arena->pos;
	arena->pos += size;
	return result;
}

void arena_pop(Arena* arena, u64 size)
{
	Assert(arena);
	Assert(arena->base);
	Assert(arena->pos >= size);
	Assert(!(arena->reserved));
	arena->pos -= size;
}

void arena_reset(Arena* arena)
{
	Assert(arena);
	Assert(arena->base);
	Assert(!(arena->reserved));
	arena->pos = 0;
}

u8* arena_reserve(Arena* arena)
{
	Assert(arena);
	Assert(!(arena->reserved));
	arena->reserved = true;
	u8* result = arena->base + arena->pos;
	return result;
}

void arena_commit(Arena* arena, u64 size)
{
	Assert(arena);
	Assert(arena->reserved);
	Assert(arena->pos + size < arena->size);
	arena->reserved = false;
	arena->pos += size;
}

ScratchArena scratch_begin(Arena* arena)
{
	Assert(arena);
	Assert(arena->base);
	Assert(!(arena->reserved));
	ScratchArena result;
	result.arena = arena;
	result.pos = arena->pos;
	arena->scratch_count++;
	return result;
}

void scratch_end(ScratchArena* scratch)
{
	Assert(scratch);
	Assert(scratch->arena);
	Assert(scratch->arena->base);
	Assert((i64)scratch->arena->pos - (i64)scratch->pos >= 0);
	Arena* arena = scratch->arena;
	Assert(arena->scratch_count > 0);
	arena->pos = scratch->pos;
	arena->scratch_count--;
}

void mim_serialize_begin(WriteBuffer* write_buffer, Arena* arena)
{
	Assert(write_buffer);
	Assert(arena);
	Assert(arena->size >= arena->pos);
	write_buffer->size = arena->size - arena->pos;
	write_buffer->pos = 0;
	write_buffer->base = arena_reserve(arena);
	write_buffer->arena = arena;
}

void mim_serialize_end(WriteBuffer* write_buffer)
{
	Assert(write_buffer);
	Assert(write_buffer->arena);
	Assert(write_buffer->arena->reserved);
	Assert(write_buffer->pos <= write_buffer->size);
	arena_commit(write_buffer->arena, write_buffer->pos);
	write_buffer->size = write_buffer->pos;
	write_buffer->pos = 0;
}

u8* mim_write_buffer_pointer(WriteBuffer* write_buffer)
{
	Assert(write_buffer);
	Assert(write_buffer->base);
	Assert(write_buffer->pos <= write_buffer->size);
	u8* result = write_buffer->base + write_buffer->pos;
	return result;
}

// Internal
void mim_write_buffer_push(WriteBuffer* write_buffer, u64 size)
{
	Assert(write_buffer->pos + size <= write_buffer->size);
	write_buffer->pos += size;
}

void mim_write_data(WriteBuffer* write_buffer, u8* data, u64 size)
{
	Assert(data);
	Assert(write_buffer->arena->reserved);
	u8* dst = mim_write_buffer_pointer(write_buffer);
	mim_copy(dst, data, size);
	mim_write_buffer_push(write_buffer, size);
}

void mim_write_u32(WriteBuffer* write_buffer, u32 value)
{
	u32* dst = (u32*)mim_write_buffer_pointer(write_buffer);
	*dst = value;
	mim_write_buffer_push(write_buffer, sizeof(u32));
}

void mim_write_u64(WriteBuffer* write_buffer, u64 value)
{
	u64* dst = (u64*)mim_write_buffer_pointer(write_buffer);
	*dst = value;
	mim_write_buffer_push(write_buffer, sizeof(u64));
}

void mim_write_f32(WriteBuffer* write_buffer, f32 value)
{
	f32* dst = (f32*)mim_write_buffer_pointer(write_buffer);
	*dst = value;
	mim_write_buffer_push(write_buffer, sizeof(f32));
}

void mim_write_f64(WriteBuffer* write_buffer, f64 value)
{
	f64* dst = (f64*)mim_write_buffer_pointer(write_buffer);
	*dst = value;
	mim_write_buffer_push(write_buffer, sizeof(f64));
}

void mim_write_buffer(WriteBuffer* write_buffer, u8* data, u64 size)
{
	mim_write_u64(write_buffer, size);
	mim_write_data(write_buffer, data, size);
}

ReadBuffer mim_create_read_buffer(Buffer* buffer)
{
	ReadBuffer result;
	result.pos = 0;
	result.size = buffer->size;
	result.base = buffer->data;
	return result;
}

u8* mim_read_buffer_pointer(ReadBuffer* read_buffer)
{
	Assert(read_buffer);
	Assert(read_buffer->base);
	Assert(read_buffer->pos <= read_buffer->size);
	u8* result = read_buffer->base + read_buffer->pos;
	return result;
}

u64 mim_read_buffer_space(ReadBuffer* read_buffer)
{
	Assert(read_buffer);
	Assert(read_buffer->size >= read_buffer->pos);
	u64 result = read_buffer->size - read_buffer->pos;
	return result;
}

b32 mim_read_buffer_can_push(ReadBuffer* read_buffer, u64 size)
{
	u64 space = mim_read_buffer_space(read_buffer);
	b32 result = size <= space;
	return result;
}

b32 mim_read_data(u8* out, ReadBuffer* read_buffer, u64 size)
{
	Assert(out);
	Assert(read_buffer);
	b32 result = false;
	if (mim_read_buffer_can_push(read_buffer, size))
	{
		u8* data = read_buffer->base + read_buffer->pos;
		mim_copy(out, data, size);
		read_buffer->pos += size;
		result = true;
	}
	return result;
}

b32 mim_read_u32(u32* out, ReadBuffer* read_buffer)
{
	Assert(out);
	Assert(read_buffer);
	b32 result = false;
	u64 size = sizeof(u32);
	if (mim_read_buffer_can_push(read_buffer, size))
	{
		u32* data = (u32*)(read_buffer->base + read_buffer->pos);
		*out = *data;
		read_buffer->pos += size;
		result = true;
	}
	return result;
}

b32 mim_read_u64(u64* out, ReadBuffer* read_buffer)
{
	Assert(out);
	Assert(read_buffer);
	b32 result = false;
	u64 size = sizeof(u64);
	if (mim_read_buffer_can_push(read_buffer, size))
	{
		u64* data = (u64*)(read_buffer->base + read_buffer->pos);
		*out = *data;
		read_buffer->pos += size;
		result = true;
	}
	return result;
}

b32 read_f32(f32* out, ReadBuffer* read_buffer)
{
	Assert(out);
	Assert(read_buffer);
	b32 result = false;
	u64 size = sizeof(f32);
	if (mim_read_buffer_can_push(read_buffer, size))
	{
		f32* data = (f32*)(read_buffer->base + read_buffer->pos);
		*out = *data;
		read_buffer->pos += size;
		result = true;
	}
	return result;
}

b32 mim_read_f64(f64* out, ReadBuffer* read_buffer)
{
	Assert(out);
	Assert(read_buffer);
	b32 result = false;
	u64 size = sizeof(f64);
	if (mim_read_buffer_can_push(read_buffer, size))
	{
		f64* data = (f64*)(read_buffer->base + read_buffer->pos);
		*out = *data;
		read_buffer->pos += size;
		result = true;
	}
	return result;
}

b32 mim_read_buffer(u8* output_data, u64* output_size, ReadBuffer* buffer)
{
	Assert(output_data);
	Assert(output_size);
	Assert(buffer);
	b32 result = mim_read_u64(output_size, buffer) && mim_read_data(output_data, buffer, *output_size);
	return result;
}
