#pragma once

#include <memory.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

/* branch prediction hints */
#if defined(__GNUC__)
#define likely(x)   __builtin_expect((x), 1)
#define unlikely(x) __builtin_expect((x), 0)
#else
#define likely(x)   (x)
#define unlikely(x) (x)
#endif


#define ALLOC_OBJ(dptr, type)                                       \
{                                                               \
	(dptr) = (type *)malloc(sizeof(type)); \
}

#define ALLOC_OBJ_CLEAR(dptr, type)      \
{                                    \
	ALLOC_OBJ(dptr, type);           \
	memset((dptr), 0, sizeof(type)); \
}

#define ASSERT assert


static inline size_t
array_mult_safe(const size_t m1, const size_t m2, const size_t extra)
{
	const size_t limit = 0xFFFFFFFF;
	unsigned long long res =
	    (unsigned long long)m1 * (unsigned long long)m2 + (unsigned long long)extra;
	if (unlikely(m1 > limit) || unlikely(m2 > limit) || unlikely(extra > limit)
	    || unlikely(res > (unsigned long long)limit))
	{
		assert(false); // "attempted allocation of excessively large array");
	}
	return (size_t)res;
}

#define ALLOC_ARRAY(dptr, type, n)                                                           \
{											     \
	(dptr) = (type *)malloc(array_mult_safe(sizeof(type), (n), 0)); \
}