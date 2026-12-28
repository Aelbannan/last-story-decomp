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

void DWCi_SetMemFunc(DWCAllocFunc alloc, DWCFreeFunc free) {
    sAlloc = alloc;
    sFree = free;
}

void* DWC_Alloc(int kind, u32 size) {
    return DWC_AllocEx(kind, size, BLOCK_ALIGN);
}

void* DWC_AllocEx(int kind, u32 size, int align) {
    DWCBlockHeader* header = sAlloc(kind, size + sizeof(DWCBlockHeader), align);

    if (header == NULL) {
        DWC_Printf(DWC_WARN, "Failed to alloc memory. Original requested size: %d, Required size: %d, align: %d.\n",
                    size, size + sizeof(DWCBlockHeader), align);
        return NULL;
    }

    header->mMagic = BLOCK_MAGIC;
    header->mSize = size;
    return header + 1;
}

void DWC_Free(int kind, void* buffer, u32 size) {
    if (buffer != NULL) {
        sFree(kind, (DWCBlockHeader*)buffer - 1, size);
    }
}

void* DWCi_GsMalloc(size_t size) {
    return DWC_AllocEx(KIND_GAMESPY, (u32)size, BLOCK_ALIGN);
}

static inline void* DWCi_ReallocBlock(int kind, void* buffer, u32 size, int align) {
    void* newBuffer = DWC_AllocEx(kind, size, align);
    DWCBlockHeader* header;
    u32 oldSize;

    if (newBuffer == NULL) {
        return NULL;
    }

    if (buffer != NULL) {
        header = (DWCBlockHeader*)buffer - 1;
        oldSize = header->mSize;
        DWCi_Np_CPUCopyFast(newBuffer, buffer, oldSize > size ? size : oldSize);
        DWC_Free(kind, buffer, oldSize);
    }

    return newBuffer;
}

void* DWCi_GsRealloc(void* buffer, size_t size) {
    return DWCi_ReallocBlock(KIND_GAMESPY, buffer, (u32)size, BLOCK_ALIGN);
}

void DWCi_GsFree(void* buffer) {
    DWC_Free(KIND_GAMESPY, buffer, 0);
}

void* DWCi_GsMemalign(size_t align, size_t size) {
    return DWC_AllocEx(KIND_GAMESPY, (u32)size, align);
}
