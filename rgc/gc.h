#ifndef RGC_H_
#define RGC_H_

#ifndef GC__ALLOC
#   include <stdlib.h>
#   define GC__ALLOC malloc
#endif

#ifndef GC__FREE
#   include <stdlib.h>
#   define GC__FREE free
#endif

#ifndef GC__REALLOC
#   include <stdlib.h>
#   define GC__REALLOC realloc
#endif

#include <stddef.h>

#define GC_SWEEP_MINIMUM_ALLOCS 1024
#define GC_SWEEP_MINIMUM_SIZE_BYTES (1 << 25) // 32 MiB

void GC_Init(size_t capacity);
void GC_Destroy();

/**
 * Allocates memory on the heap that the garbage collector can free.
 * 
 * @param size The number of bytes to allocate on the heap.
 * 
 * @returns A pointer to the allocated data.
 */
void *GC_Alloc(size_t size);

/**
 * Manually frees allocated memory.
 * 
 * @param ptr A pointer to the allocated memory to free.
 */
void GC_Free(void *ptr);

/**
 * Changes the size of the allocated memory at `ptr` to `size` bytes.
 * 
 * @param ptr A pointer to the allocated memory to resize.
 * @param size The new number of bytes to allocate.
 * 
 * @returns A pointer to the reallocated data.
 */
void *GC_Realloc(void *ptr, size_t size);

/**
 * Marks an allocation so then it does not get freed on the next garbage collector sweep.
 * 
 * @param ptr A pointer to the allocated memory to mark.
 */
void GC_Mark(void *ptr);

/**
 * Makes an allocation impervious to the garbage collector.
 * It must be freed explicitly.
 * 
 * @param ptr A pointer to the allocated memory to make permanent.
 */
void GC_MakePermanent(void *ptr);

/**
 * Check if the minimum sweep requirements have been met.
 * If they have been, force a sweep immediately.
 */
void GC_Check();

/**
 * Manually sweep the garbage collector, regardless of allocation count or size.
 */
void GC_Sweep();

#endif // RGC_H_