#pragma once

#include "base.h"

typedef struct
{
	u64 size;
	u8* data;
}
Buffer;

typedef struct
{
	u64 size;
	u64 pos;
	u64 scratch_count;
	u8* base;
	b32 reserved;
}
Arena;

typedef struct
{
	Arena* arena;
	u64 pos;
}
ScratchArena;

#define ARENA_PUSH_ARRAY(arena, type, count) (type*)arena_push((arena), sizeof(type) * (count))
#define ARENA_PUSH(arena, type) (type*)arena_push((arena), sizeof(type))

#define MAX_U8  0xff
#define MAX_U16 0xffff
#define MAX_U32 0xffffffff
#define MAX_U64 0xffffffffffffffff

void* mim_alloc(u64 size);
b32 mim_free(void* data, u64 size);
void mim_copy(void* dst, void* src, u64 size);
b32 mim_equal(u8* dst, u8* src, u64 size);
void mim_fill(void* data, u64 size, u64 value);
void mim_zero(void* data, u64 size);
u64 mim_align16(u64 size);

/** Arena *****************************************************************************************/

u8* arena_pointer(Arena* arena);
u64 arena_space(Arena* arena);
Arena* arena_create(u64 size);
void arena_init(Arena* arena, u64 size);
b32 arena_destroy(Arena* arena);
u8* arena_push(Arena* arena, u64 size);
void arena_pop(Arena* arena, u64 size);
void arena_reset(Arena* arena);
u8* arena_reserve(Arena* arena);
void arena_commit(Arena* arena, u64 size);
ScratchArena scratch_begin(Arena* arena);
void scratch_end(ScratchArena* scratch);

typedef struct
{
	u64 size;
	u64 read_pos;
	u64 write_pos;
	u64 element_size;
	u8* base;
}
RingBuffer;

RingBuffer ring_create(u64 size);
void ring_destroy(RingBuffer* ring_buffer);
u8* ring_pointer(RingBuffer* ring_buffer);
void ring_write(RingBuffer* ring_buffer, u8* data, u64 size);
void ring_read(RingBuffer* ring_buffer, u8* data, u64 size);

/** Serialization *********************************************************************************/

typedef struct
{
	u64 size;
	u64 pos;
	u8* base;
	Arena* arena;
}
WriteBuffer;

#define SERIALIZE(write_buffer, arena) ENCLOSE(mim_serialize_begin(write_buffer, arena), mim_serialize_end(write_buffer))

void mim_serialize_begin(WriteBuffer* write_buffer, Arena* arena);
void mim_serialize_end(WriteBuffer* write_buffer);
u8* mim_write_buffer_pointer(WriteBuffer* write_buffer);
void mim_write_data(WriteBuffer* write_buffer, u8* data, u64 size);
void mim_write_u32(WriteBuffer* write_buffer, u32 value);
void mim_write_u64(WriteBuffer* write_buffer, u64 value);
void mim_write_f32(WriteBuffer* write_buffer, f32 value);
void mim_write_f64(WriteBuffer* write_buffer, f64 value);
void mim_write_buffer(WriteBuffer* write_buffer, u8* data, u64 size);

typedef struct
{
	u64 size;
	u64 pos;
	u8* base;
}
ReadBuffer;

ReadBuffer mim_create_read_buffer(Buffer* buffer);
u8* mim_read_buffer_pointer(ReadBuffer* read_buffer);
u64 mim_read_buffer_space(ReadBuffer* read_buffer);
b32 mim_read_data(u8* out, ReadBuffer* buffer, u64 size);
b32 mim_read_u32(u32* out, ReadBuffer* buffer);
b32 mim_read_u64(u64* out, ReadBuffer* buffer);
b32 mim_read_f32(f32* out, ReadBuffer* buffer);
b32 mim_read_f64(f64* out, ReadBuffer* buffer);
b32 mim_read_buffer(u8* output_data, u64* output_size, ReadBuffer* buffer);

