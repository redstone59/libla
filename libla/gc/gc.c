#include "gc.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include <time.h>

#include "libla/common.h"

#define DA_REALLOC LA_REALLOC
#define DA_FREE LA_FREE
#include "da/da.h"

typedef enum GC_FlagPositions {
    GC_MARK = 1 << 0,
    GC_UNDESTROYABLE = 1 << 1 
} GC_FlagPositions;

typedef uint8_t GC_Flags;

typedef struct GC_Header {
    size_t bytesAllocated;
    GC_Flags flags;
} GC_Header;

typedef struct AllocationArray {
    void **elements;
    size_t count;
    size_t capacity;
}  AllocationArray;

// TODO: make 3 arrays for generational gc
//       each marked allocation that survives gets pushed onto the next generation
static AllocationArray allocs;
static bool initialised = false;
static size_t totalAllocatedBytes = 0;
static uint8_t allocationsMadeSinceLastCheck = 0;

static bool GC_CanSweep() {
    return allocs.count >= GC_SWEEP_MINIMUM_ALLOCS &&
           totalAllocatedBytes >= GC_SWEEP_MINIMUM_SIZE_BYTES &&
           allocationsMadeSinceLastCheck++ >= 25;
}

void GC_Init(size_t capacity) {
    allocs = (AllocationArray){0};
    Array_Reserve(allocs, capacity);
    initialised = true;
    totalAllocatedBytes = 0;
    allocationsMadeSinceLastCheck = 0;
    R_Log(R_LOGLEVEL_DEBUG, "Initialised garbage collector!");
}

void GC_Destroy() {
    R_Log(R_LOGLEVEL_DEBUG, "Destroying garbage collector...");
    for (size_t i = 0; i < allocs.count; i++) {
        void *alloc = Array_Get(allocs, i);
        GC_Header *header = (GC_Header*)alloc - 1;
        LA_FREE(header);
    }

    R_Log(R_LOGLEVEL_DEBUG, "Garbage collector destroyed! Freed %zu objects. (%zu bytes)", allocs.count, totalAllocatedBytes);
    Array_Free(allocs);
    initialised = false;
    totalAllocatedBytes = 0;
}

void *GC_Alloc(size_t size) {
    GC_Header *header = LA_ALLOC(sizeof(GC_Header) + size);
    memset(header, 0, sizeof(GC_Header));
    header->bytesAllocated = size;
    header->flags = GC_MARK;
    totalAllocatedBytes += size;
    
    GC_Check();

    void *new = (void*)(header + 1);
    Array_Push(allocs, new);
    R_Log(R_LOGLEVEL_VERBOSE, "Allocated %zu bytes at %p", size, new);

    return new;
}

void GC_Free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    GC_Header *header = (GC_Header*)ptr - 1;
    totalAllocatedBytes -= header->bytesAllocated;
    LA_FREE(header);
    R_Log(R_LOGLEVEL_VERBOSE, "Freed allocation %p", ptr);
    Array_Remove(allocs, ptr);
}

void *GC_Realloc(void *ptr, size_t size) {
    GC_Header *header = (GC_Header*)ptr - 1;
    header = LA_REALLOC(ptr, sizeof(GC_Header) + size);
    totalAllocatedBytes += size - header->bytesAllocated;
    header->bytesAllocated = size;

    void *reallocated = (void*)(header + 1);
    return reallocated;
}

void GC_Mark(void *ptr) {
    GC_Header *header = (GC_Header*)ptr - 1;
    
    R_Log(R_LOGLEVEL_VERBOSE, "Attemping to mark allocation %p", ptr);
    header->flags |= GC_MARK;
    R_Log(R_LOGLEVEL_VERBOSE, "Allocation %p marked", ptr);
}

void GC_MakePermanent(void *ptr) {
    GC_Header *header = (GC_Header*)ptr - 1;

    header->flags |= GC_UNDESTROYABLE;
    // If it's undestroyable, then its useless to check them on sweep.
    Array_Remove(allocs, ptr);
}

void GC_Check() {
    if (GC_CanSweep()) {
        R_Log(R_LOGLEVEL_DEBUG, "Minimum sweep requirements met! Doing sweep now!");
        GC_Sweep();
    }
}

// TODO: sweep could probably only do a portion of the allocated memory
//       i.e. only sweep up to 1000 allocations so then its not *as* intensive?
//            i think thats how incremental gc works
void GC_Sweep() {
    R_Log(R_LOGLEVEL_DEBUG, "Beginning garbage collector sweep...");
    R_Log(R_LOGLEVEL_DEBUG, "Currently %zu allocations (%zu bytes)", allocs.count, totalAllocatedBytes);
    size_t freedObjects = 0;
    size_t freedBytes = 0;

    clock_t startClock = clock();
    for (size_t i = 0; i < allocs.count; i++) {
        void *alloc = Array_Get(allocs, i);
        GC_Header *header = (GC_Header*)alloc - 1;

        if ((header->flags & GC_UNDESTROYABLE) != 0) {
            // R_Log(R_LOGLEVEL_VERBOSE, "Allocation %p kept (indestructible)", alloc.ptr);
            continue;
        }

        if ((header->flags & GC_MARK) != 0) {
            header->flags &= ~GC_MARK;
            // R_Log(R_LOGLEVEL_VERBOSE, "Allocation %p kept (marked) %d", alloc.ptr, alloc.flags & GC_MARK);
            continue;
        }

        freedObjects++;
        freedBytes += header->bytesAllocated;
        totalAllocatedBytes -= header->bytesAllocated;
        
        LA_FREE(header);

        R_Log(R_LOGLEVEL_VERBOSE, "Allocation %p freed on sweep", alloc);
        Array_RemoveAt(allocs, i);
    }
    R_Log(R_LOGLEVEL_DEBUG, "Sweep completed in %fs!", (double)(clock() - startClock) / CLOCKS_PER_SEC);

    allocationsMadeSinceLastCheck = 0;
    
    R_Log(R_LOGLEVEL_DEBUG, "Freed %zu objects on sweep (%zu bytes)", freedObjects, freedBytes);
    R_Log(R_LOGLEVEL_DEBUG, "Now %zu allocations (%zu bytes)", allocs.count, totalAllocatedBytes);
}