#include <stdint.h>

typedef uint8_t      u8;
typedef uint16_t     u16;
typedef uint32_t     u32;
typedef uint64_t     u64;
typedef unsigned int uint;

typedef int8_t       i8;
typedef int16_t      i16;
typedef int32_t      i32;
typedef int64_t      i64;

typedef uint32_t     b32;

typedef float        f32;
typedef double       f64;

#define true (1)
#define false (0)

#define KB(x) (1024 *   (x))
#define MB(x) (1024 * KB((u64)x))
#define GB(x) (1024 * MB((u64)x))
#define TB(x) (1024 * GB((u64)x))

#define ArrayCount(a) (sizeof(a) / sizeof(a[0]))

#define CONCAT(a, b) a ## b

#define ENCLOSE_IMPL2(begin, end, index) for (u32 index = ((begin), 0); !index; ((end), index++))
#define ENCLOSE_IMPL(begin, end, index, counter) ENCLOSE_IMPL2(begin, end, CONCAT(index, counter))
#define ENCLOSE(begin, end) ENCLOSE_IMPL(begin, end, base_index_, __COUNTER__)

#define DEFER_IMPL2(end, index) for (u32 index = 0; !index; ((end), index++))
#define DEFER_IMPL(end, index, counter) DEFER_IMPL2(end, CONCAT(index, counter))
#define DEFER(end) DEFER_IMPL(end, base_index_, __COUNTER__)

#ifdef DEVELOPER
#define Assert(expr) do { if (!(expr)) { log_err("\n%s:%s[%d] Assert error: %s\n", __FILE__, __FUNCTION__, __LINE__, #expr); exit(1); } } while(0)
#else
#define Assert(expr)
#endif
