#ifndef LA_ARRAYS_H_
#define LA_ARRAYS_H_

#include <stddef.h>

#include "libla/common.h"

#define DA_REALLOC LA_REALLOC
#define DA_FREE LA_FREE
#include "da/da.h"

typedef struct ScalarArray {
    Scalar *elements;
    size_t count;
    size_t capacity;
} ValueArray;

typedef struct IntArray {
    int *elements;
    size_t count;
    size_t capacity;
} IntArray;

typedef struct IndexArray {
    size_t *elements;
    size_t count;
    size_t capacity;
} IndexArray;

#endif // LA_ARRAYS_H_