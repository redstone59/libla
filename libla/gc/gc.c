#include "gc.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "libla/common.h"

#define DA_REALLOC LA_REALLOC
#define DA_FREE LA_FREE
#include "da/da.h"

typedef enum GCFlagPositions {
    GC_MARK = 1 << 0,
    GC_UNDESTROYABLE = 1 << 1 
} GCFlagPositions;

typedef uint8_t GCFlags;

typedef struct GCAllocation {
    void *ptr;
    GCFlags flags;
} GCAllocation;

typedef struct AllocationArray {
    GCAllocation *elements;
    size_t count;
    size_t capacity;
}  AllocationArray;

static AllocationArray allocs;
static bool initialised = false;

static void AllocationArray_Remove(GCAllocation alloc) {
    for (size_t i = 0; i < allocs.count; i++) {
        if (Array_Get(allocs, i).ptr != alloc.ptr) {
            continue;
        }

        Array_RemoveAt(allocs, i);
        break;
    }
}

static GCAllocation *AllocationArray_GetFromPointer(void *ptr) {
    for (size_t i = 0; i < allocs.count; i++) {
        GCAllocation *alloc = &Array_Get(allocs, i);
        if (alloc->ptr == ptr) {
            return alloc;
        }
    }
    
    return NULL;
}

void GC_Init(size_t capacity) {
    allocs = (AllocationArray){0};
    Array_Reserve(allocs, capacity);
    initialised = true;
    Libla_Log(LA_LOGLEVEL_DEBUG, "Initialised garbage collector!");
}

void GC_Destroy() {
    Libla_Log(LA_LOGLEVEL_DEBUG, "Destroying garbage collector...");
    for (size_t i = 0; i < allocs.count; i++) {
        GCAllocation alloc = Array_Get(allocs, i);
        LA_FREE(alloc.ptr);
        alloc.ptr = NULL;
    }

    Libla_Log(LA_LOGLEVEL_DEBUG, "Garbage collector destroyed! Freed %zu objects.", allocs.count);
    Array_Free(allocs);
    initialised = false;
}

void *GC_Alloc(size_t size) {
    GCAllocation new = {
        .ptr = LA_ALLOC(size),
        .flags = 0,
    };

    Array_Push(allocs, new);
    Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocated %zu bytes at %p", size, new.ptr);

    return new.ptr;
}

void GC_Free(void *ptr) {
    GCAllocation* alloc = AllocationArray_GetFromPointer(ptr);
    if (alloc == NULL) {
        Libla_Log(LA_LOGLEVEL_ERR, "Failed to get allocation %p (%p)", ptr, alloc);
        return;
    }

    LA_FREE(ptr);
    AllocationArray_Remove(*alloc);
}

void *GC_Realloc(void *ptr, size_t size) {
    GCAllocation* alloc = AllocationArray_GetFromPointer(ptr);
    if (alloc == NULL) {
        Libla_Log(LA_LOGLEVEL_ERR, "Failed to get allocation %p (%p)", ptr, alloc);
        return NULL;
    }

    return LA_REALLOC(alloc->ptr, size);
}

void GC_Mark(void *ptr) {
    GCAllocation* alloc = AllocationArray_GetFromPointer(ptr);
    if (alloc == NULL) {
        Libla_Log(LA_LOGLEVEL_ERR, "Failed to get allocation %p (%p)", ptr, alloc);
        return;
    }
    Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p marked", alloc->ptr);

    alloc->flags |= GC_MARK;
}

void GC_MakePermanent(void *ptr) {
    GCAllocation* alloc = AllocationArray_GetFromPointer(ptr);
    if (alloc == NULL) {
        return;
    }

    alloc->flags |= GC_UNDESTROYABLE;
    // If it's undestroyable, then its useless to check them on sweep.
    AllocationArray_Remove(*alloc);
}

void GC_Sweep() {
    Libla_Log(LA_LOGLEVEL_DEBUG, "Beginning garbage collector sweep...");
    size_t freedObjects = 0;
    for (size_t i = 0; i < allocs.count; i++) {
        GCAllocation alloc = Array_Get(allocs, i);

        if ((alloc.flags & GC_UNDESTROYABLE) != 0) {
            // Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p kept (indestructible)", alloc.ptr);
            continue;
        }

        if ((alloc.flags & GC_MARK) != 0) {
            alloc.flags &= ~GC_MARK;
            // Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p kept (marked) %d", alloc.ptr, alloc.flags & GC_MARK);
            continue;
        }

        freedObjects++;
        Libla_Log(LA_LOGLEVEL_VERBOSE, "Allocation %p freed on sweep", alloc.ptr);
        LA_FREE(alloc.ptr);
        Array_RemoveAt(allocs, i);
    }
    Libla_Log(LA_LOGLEVEL_DEBUG, "Freed %zu objects on sweep", freedObjects);
}