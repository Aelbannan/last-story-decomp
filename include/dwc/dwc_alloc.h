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

void fn_806A72C0(DWCAllocFunc alloc, DWCFreeFunc free);

// The same for the GameSpy SDK
void* fn_806A7420(size_t size);
void* fn_806A74C0(void* buffer, size_t size);
void fn_806A75C0(void* buffer);
void* fn_806A75F0(size_t align, size_t size);

#ifdef __cplusplus
}
#endif

#endif
