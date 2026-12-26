#include "dwc/dwc_alloc.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_memfunc.h"

#define BLOCK_MAGIC 'DWCM'
#define BLOCK_ALIGN 32
#define KIND_GAMESPY 9

// In front of each block. Its size keeps the alignment of the block.
typedef struct DWCBlockHeader {
    u32 mMagic;     // 0x00
    u32 mSize;      // 0x04
    u32 mUnk08[6]; // 0x08
} DWCBlockHeader;

static DWCAllocFunc sAlloc;
static DWCFreeFunc sFree;

void fn_806A72C0(DWCAllocFunc alloc, DWCFreeFunc free) {
    sAlloc = alloc;
    sFree = free;
}

void* fn_806A72E0(int kind, u32 size) {
    return fn_806A7370(kind, size, BLOCK_ALIGN);
}

void* fn_806A7370(int kind, u32 size, int align) {
    DWCBlockHeader* header = sAlloc(kind, size + sizeof(DWCBlockHeader), align);

    if (header == NULL) {
        fn_806A76B0(DWC_WARN, "Failed to alloc memory. Original requested size: %d, Required size: %d, align: %d.\n",
                    size, size + sizeof(DWCBlockHeader), align);
        return NULL;
    }

    header->mMagic = BLOCK_MAGIC;
    header->mSize = size;
    return header + 1;
}

void fn_806A7400(int kind, void* buffer, u32 size) {
    if (buffer != NULL) {
        sFree(kind, (DWCBlockHeader*)buffer - 1, size);
    }
}

void* fn_806A7420(size_t size) {
    return fn_806A7370(KIND_GAMESPY, (u32)size, BLOCK_ALIGN);
}

static inline void* DWCi_ReallocBlock(int kind, void* buffer, u32 size, int align) {
    void* newBuffer = fn_806A7370(kind, size, align);
    DWCBlockHeader* header;
    u32 oldSize;

    if (newBuffer == NULL) {
        return NULL;
    }

    if (buffer != NULL) {
        header = (DWCBlockHeader*)buffer - 1;
        oldSize = header->mSize;
        fn_806A9CA0(newBuffer, buffer, oldSize > size ? size : oldSize);
        fn_806A7400(kind, buffer, oldSize);
    }

    return newBuffer;
}

void* fn_806A74C0(void* buffer, size_t size) {
    return DWCi_ReallocBlock(KIND_GAMESPY, buffer, (u32)size, BLOCK_ALIGN);
}

void fn_806A75C0(void* buffer) {
    fn_806A7400(KIND_GAMESPY, buffer, 0);
}

void* fn_806A75F0(size_t align, size_t size) {
    return fn_806A7370(KIND_GAMESPY, (u32)size, align);
}
