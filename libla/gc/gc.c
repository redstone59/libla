#include "gc.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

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
    GC_Flags flags;
} GC_Header;

typedef struct AllocationArray {
    void **elements;
    size_t count;
    size_t capacity;
}  AllocationArray;

static AllocationArray allocs;
static bool initialised = false;

void GC_Init(size_t capacity) {
    allocs = (AllocationArray){0};
    Array_Reserve(allocs, capacity);
    initialised = true;
    Libla_Log(LA_LOGLEVEL_DEBUG, "Initialised garbage collector!");
}

void GC_Destroy() {
    Libla_Log(LA_LOGLEVEL_DEBUG, "Destroying garbage collector...");
    for (size_t i = 0; i < allocs.count; i++) {
        void *alloc = Array_Get(allocs, i);
        GC_Header *header = alloc - sizeof(GC_Header);
        LA_FREE(header);
    }

    Libla_Log(LA_LOGLEVEL_DEBUG, "Garbage collector destroyed! Freed %zu objects.", allocs.count);
    Array_Free(allocs);
    initialised = false;
}

void *GC_Alloc(size_t size) {
    GC_Header *header = LA_ALLOC(sizeof(GC_Header) + size);
    memset(header, 0, sizeof(GC_Header));
    void *new = header + sizeof(GC_Header);

    Array_Push(allocs, new);
    Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocated %zu bytes at %p", size, new);

    return new;
}

void GC_Free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    LA_FREE(ptr - sizeof(GC_Header));
    Array_Remove(allocs, ptr);
}

void *GC_Realloc(void *ptr, size_t size) {
    GC_Header *header = LA_REALLOC(ptr, sizeof(GC_Header) + size);
    void *reallocated = header + sizeof(GC_Header);

    return reallocated;
}

void GC_Mark(void *ptr) {
    GC_Header *header = (GC_Header*)(ptr - sizeof(GC_Header));
    Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p marked", ptr);

    header->flags |= GC_MARK;
}

void GC_MakePermanent(void *ptr) {
    GC_Header *header = (GC_Header*)(ptr - sizeof(GC_Header));

    header->flags |= GC_UNDESTROYABLE;
    // If it's undestroyable, then its useless to check them on sweep.
    Array_Remove(allocs, ptr);
}

void GC_Sweep() {
    Libla_Log(LA_LOGLEVEL_DEBUG, "Beginning garbage collector sweep...");
    size_t freedObjects = 0;
    for (size_t i = 0; i < allocs.count; i++) {
        void *alloc = Array_Get(allocs, i);
        GC_Header *header = (GC_Header*)(alloc - sizeof(GC_Header));

        if ((header->flags & GC_UNDESTROYABLE) != 0) {
            // Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p kept (indestructible)", alloc.ptr);
            continue;
        }

        if ((header->flags & GC_MARK) != 0) {
            header->flags &= ~GC_MARK;
            // Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p kept (marked) %d", alloc.ptr, alloc.flags & GC_MARK);
            continue;
        }

        freedObjects++;
        Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p freed on sweep", alloc);
        LA_FREE(header);
        Array_RemoveAt(allocs, i);
    }
    Libla_Log(LA_LOGLEVEL_DEBUG, "Freed %zu objects on sweep", freedObjects);
}