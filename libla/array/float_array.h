#ifndef LA_DYNAMIC_ARRAY_H_
#define LA_DYNAMIC_ARRAY_H_

#include <stddef.h>

#include "libla/common.h"

#define DA_REALLOC LA_REALLOC
#define DA_FREE LA_FREE
#include "da/da.h"

typedef struct FloatArray {
    float *elements;
    size_t count;
    size_t capacity;
} FloatArray;

#endif // LA_DYNAMIC_ARRAY_H_