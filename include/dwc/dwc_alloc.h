// Memory of the DWC library, from functions of the game.
#ifndef DWC_ALLOC_H
#define DWC_ALLOC_H

#include <stddef.h>
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void* (*DWCAllocFunc)(int kind, u32 size, int align);
typedef void (*DWCFreeFunc)(int kind, void* block, u32 size);

void DWCi_SetMemFunc(DWCAllocFunc alloc, DWCFreeFunc free);

// The same for the GameSpy SDK
void* DWCi_GsMalloc(size_t size);
void* DWCi_GsRealloc(void* buffer, size_t size);
void DWCi_GsFree(void* buffer);
void* DWCi_GsMemalign(size_t align, size_t size);

#ifdef __cplusplus
}
#endif

#endif
