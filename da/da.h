#ifndef DA_H_
#define DA_H_

#include <stddef.h>
#include <string.h>

#ifndef DA_REALLOC
#   include <stdlib.h>
#   define DA_REALLOC realloc
#endif

#ifndef DA_FREE
#   include <stdlib.h>
#   define DA_FREE free
#endif

#ifndef DA_ASSERT
#   include <assert.h>
#   define DA_ASSERT assert
#endif

#ifndef DA_MINIMUM_CAPACITY
#   define DA_MINIMUM_CAPACITY 64
#endif

/*
// Consider adding the below macro
#define array(type, name) struct name { \
    type *elements;  \
    size_t count;    \
    size_t capacity; \
} name

// so then you can do
// typedef array(float, FloatArray);
*/

#define Array_Reserve(arr, cap) do {                   \
    size_t size = cap * sizeof((arr).elements[0]);     \
    (arr).elements = DA_REALLOC((arr).elements, size); \
    (arr).capacity = cap;                              \
} while (0)

#define Array_Free(arr) do { \
    DA_FREE((arr).elements); \
    (arr).elements = NULL;   \
    (arr).count = 0;         \
    (arr).capacity = 0;      \
} while (0)

#define Array_At(arr, index) (arr).elements[index]
#define Array_Get Array_At
#define Array_Set(arr, index, value) Array_At(arr, index) = value

#define Array_Push(arr, value) do {              \
    if ((arr).count + 1 > (arr).capacity) {      \
        Array_Reserve(                           \
            arr,                                 \
            (arr).capacity == 0                  \
                ? DA_MINIMUM_CAPACITY            \
                : (arr).capacity << 1            \
        );                                       \
    }                                            \
    (arr).elements[(arr).count++] = value;       \
} while (0)

#define Array_Insert(arr, index, value) do {             \
    if ((arr).count + 1 > (arr).capacity) {              \
        Array_Reserve(                                   \
            arr,                                         \
            (arr).capacity == 0                          \
                ? DA_MINIMUM_CAPACITY                    \
                : (arr).capacity << 1                    \
        );                                               \
    }                                                    \
    memmove(                                             \
        &(arr).elements[index + 1],                      \
        &(arr).elements[index],                          \
        ((arr).count - index) * sizeof(*(arr).elements)  \
    );                                                   \
    (arr).elements[index] = value;                       \
    (arr).count++;                                       \
} while (0)

#define Array_RemoveAt(arr, index) do {                  \
    memmove(                                             \
        &(arr).elements[index],                          \
        &(arr).elements[index + 1],                      \
        ((arr).count - index) * sizeof(*(arr).elements)  \
    );                                                   \
    (arr).count--;                                       \
} while (0)

#define Array_Remove(arr, element) do {        \
    for (size_t i = 0; i < (arr).count; i++) { \
        if (Array_Get(arr, i) != (element)) {  \
            continue;                          \
        }                                      \
        Array_RemoveAt(arr, i);                \
        break;                                 \
    }                                          \
} while (0)

#ifndef DA_NO_STDIO
#define Array_Print(arr, specifier) do {                  \
    printf("[ ");                                         \
    for (size_t i = 0; i < (arr).count; i++) {            \
        printf(specifier " ", Array_Get(arr, i));         \
    }                                                     \
    printf("] (%zu/%zu)\n", (arr).count, (arr).capacity); \
} while (0)
#else
#define Array_Print(arr, specifier)
#endif // DA_NO_STDIO

#endif // DA_H_