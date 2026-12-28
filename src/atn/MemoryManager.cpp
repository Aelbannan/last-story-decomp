#include "atn/MemoryManager.h"

#include "atn/DLAllocator.h"
#include "atn/SmallAllocator.h"

namespace atn {

// Locks a mutex as long as it exists; does nothing without one. The name is descriptive.
class MutexLock {
public:
    explicit MutexLock(OSMutex* mutex) : mMutex(mutex) {
        if (mMutex != 0) {
            OSLockMutex(mMutex);
        }
    }
    ~MutexLock() {
        if (mMutex != 0) {
            OSUnlockMutex(mMutex);
        }
    }

private:
    OSMutex* mMutex;  // +0x00
};

// Block sizes in MEM1, 0x80732048.
static const SmallAllocator<8>::BlockSize sBlockSizes1[] = {
    {0x04, 0x100}, {0x08, 0x80}, {0x10, 0x200}, {0x20, 0x400}, {0x30, 0x100}, {0x40, 0x80}, {0x50, 0x40}, {0x60, 0x80},
};
// Block sizes in MEM2, 0x80732088.
static const SmallAllocator<6>::BlockSize sBlockSizes2[] = {
    {0x04, 1}, {0x08, 1}, {0x10, 1}, {0x20, 1}, {0x30, 1}, {0x40, 1},
};

// Functions of the allocators for the SDK. The names are descriptive.
static void* AllocMem1(MEMAllocator* allocator, u32 size) {
    return MemoryManager::Instance()->fn_800838B8(size, 0x20, MEMORY_TAG_0, "", "", 0);
}

static void FreeBlock(MEMAllocator* allocator, void* block) {
    MemoryManager::Instance()->Free(block);
}

static void* AllocMem2(MEMAllocator* allocator, u32 size) {
    return MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_0, "", "", 0, 0);
}

static MEMAllocatorFuncs sMem1Funcs = {AllocMem1, FreeBlock};  // 0x80778550
static MEMAllocatorFuncs sMem2Funcs = {AllocMem2, FreeBlock};  // 0x80778558

}  // namespace atn

// Memory of malloc in MSL.
extern "C" void* __sys_alloc(unsigned long size) {
    return atn::MemoryManager::Instance()->fn_800838AC(size, MEMORY_TAG_0, "", "", 0);
}

extern "C" void __sys_free(void* block) {
    atn::MemoryManager::Instance()->Free(block);
}

namespace atn {

MemoryManager* MemoryManager::Instance() {
    static MemoryManager instance;
    return &instance;
}

MemoryManager::MemoryManager() : mUnk00(0), mUnk04(0x20), mUnk38(sBlockSizes1), mUnkC8(sBlockSizes2), mUseMutex(0) {
    Init();
}

MemoryManager::~MemoryManager() {}

void MemoryManager::Init() {
    unsigned char* end = (unsigned char*)OSGetMEM1ArenaHi();
    unsigned char* begin = (unsigned char*)OSGetMEM1ArenaLo();
    unsigned int size = end - begin;
    mUnk198.Init(begin, 0x100000, "MatrixBuffers");
    mUnk138.Init(begin + 0x100000, size - 0x100000, "MEM1");

    end = (unsigned char*)OSGetMEM2ArenaHi();
    begin = (unsigned char*)OSGetMEM2ArenaLo();
    size = end - begin;
    // More than 64 MB: a console for development.
    if (size > 0x4000000) {
        unsigned int mem2Size = size - 0x4100000;
        mUnk150.Init(begin, mem2Size, "MEM2");
        begin += mem2Size;
        mUnk168.Init(begin + 0x200000, size - mem2Size - 0x200000, "Overflow");
        mUnk180.Init(begin, 0x200000, "Mindows");
    } else {
        mUnk150.Init(begin, size, "MEM2");
    }

    mMem1Allocator.funcs = &sMem1Funcs;
    mMem1Allocator.heap = 0;
    mMem1Allocator.heapParam1 = 0;
    mMem1Allocator.heapParam2 = 0;
    mUnk18.funcs = &sMem1Funcs;
    mUnk18.heap = 0;
    mUnk18.heapParam1 = 0;
    mUnk18.heapParam2 = 0;
    mMem2Allocator.funcs = &sMem2Funcs;
    mMem2Allocator.heap = 0;
    mMem2Allocator.heapParam1 = 0;
    mMem2Allocator.heapParam2 = 0;

    mUnk38.Init(mUnk138.Alloc(mUnk38.GetMemorySize(), 0x20, MEMORY_TAG_0, "SMA1"));
    mUnkC8.Init(mUnk150.Alloc(mUnkC8.GetMemorySize(), 0x20, MEMORY_TAG_0, "SMA2"));
}

// Follows the public decompilation of the European version (TheSoraHD/TheLastStoryDecomp, CC0).
unsigned char* MemoryManager::fn_800832AC(unsigned long size, unsigned long align, MemoryTag tag) {
    MutexLock lock(GetMutex());
    if (tag == MEMORY_TAG_13) {
        return mUnk168.Alloc(size, align, tag, "");
    }
    if (tag == MEMORY_TAG_14) {
        unsigned char* mindowsBlock = mUnk180.Alloc(size, align, tag, "");
        return mindowsBlock;
    }
    unsigned char* block;
    if (mUnk00 == 0 && size <= 0x60 && mUnk38.IsValid()) {
        block = mUnk38.Alloc(size, align, tag, "");
        if (block != 0) {
            return block;
        }
        if (size <= 0x40 && mUnkC8.IsValid()) {
            block = mUnkC8.Alloc(size, align, tag, "");
            if (block != 0) {
                return block;
            }
        }
    } else if (mUnk00 == 1 && size <= 0x40 && mUnkC8.IsValid()) {
        block = mUnkC8.Alloc(size, align, tag, "");
        if (block != 0) {
            return block;
        }
    }

    if (tag == MEMORY_TAG_9) {
        block = mUnk198.Alloc(size, align, tag, "");
    } else if (mUnk00 == 0) {
        block = mUnk138.Alloc(size, align, tag, "");
        if (block == 0) {
            block = mUnk150.Alloc(size, align, tag, "");
            if (block == 0) {
                block = mUnk168.Alloc(size, align, tag, "");
            }
        }
    } else {
        block = mUnk150.Alloc(size, align, tag, "");
        if (block == 0) {
            block = mUnk168.Alloc(size, align, tag, "");
        }
    }
    return block;
}

unsigned char* MemoryManager::fn_800838AC(unsigned long size, MemoryTag tag, const char* file, const char* func,
                                          int line) {
    return fn_800832AC(size, mUnk04, tag);
}

unsigned char* MemoryManager::fn_800838B8(unsigned long size, unsigned long align, MemoryTag tag, const char* file,
                                          const char* func, int line) {
    MutexLock lock(GetMutex());
    unsigned char* block;
    if (tag == MEMORY_TAG_9) {
        block = mUnk198.Alloc(size, align, tag, file);
    } else {
        block = mUnk138.Alloc(size, align, tag, file);
    }
    if (block == 0) {
        if (mUnk168.GetSize() != 0) {
            block = mUnk168.Alloc(size, align, tag, file);
        } else {
            block = mUnk150.Alloc(size, align, tag, file);
        }
    }
    return block;
}

unsigned char* MemoryManager::AllocFromMem2(unsigned long size, unsigned long align, MemoryTag tag, const char* file,
                                            const char* func, int line, int arg6) {
    unsigned char* block;
    {
        MutexLock lock(GetMutex());
        block = mUnk150.Alloc(size, align, tag, file);
        if (block == 0) {
            block = mUnk168.Alloc(size, align, tag, file);
        }
    }
    if (arg6 != 0 && block == 0) {
        return 0;
    }
    return block;
}

// Does the block belong to the allocator. Inlined in 0x80083AD4; the name is descriptive.
static bool IsOwner(const IAllocator& allocator, const unsigned char* block) {
    return block >= allocator.GetBegin() && block <= allocator.GetEnd();
}

void MemoryManager::Free(void* memory) {
    if (memory != 0) {
        MutexLock lock(GetMutex());
        unsigned char* block = (unsigned char*)memory;
        if (IsOwner(mUnk38, block)) {
            mUnk38.Free(block);
        } else if (IsOwner(mUnkC8, block)) {
            mUnkC8.Free(block);
        } else if (IsOwner(mUnk138, block)) {
            mUnk138.Free(block);
        } else if (IsOwner(mUnk198, block)) {
            mUnk198.Free(block);
        } else if (IsOwner(mUnk150, block)) {
            mUnk150.Free(block);
        } else if (IsOwner(mUnk168, block)) {
            mUnk168.Free(block);
        } else if (IsOwner(mUnk180, block)) {
            mUnk180.Free(block);
        }
    }
}

MemoryScope::MemoryScope(int a, int align) {
    MemoryManager::Instance()->fn_803C5FC4(a, align);
}

MemoryScope::~MemoryScope() {
    MemoryManager::Instance()->fn_803C5FD0();
}

}  // namespace atn

void* operator new(unsigned long size, MemoryTag tag, const char* file, const char* func, int line) {
    return atn::MemoryManager::Instance()->fn_800838AC(size, tag, file, func, line);
}

void* operator new(unsigned long size) {
    return atn::MemoryManager::Instance()->fn_800838AC(size, MEMORY_TAG_0, "", "", 0);
}

void operator delete(void* block) {
    atn::MemoryManager::Instance()->Free(block);
}

void* operator new[](unsigned long size, MemoryTag tag, const char* file, const char* func, int line) {
    return atn::MemoryManager::Instance()->fn_800838AC(size, tag, file, func, line);
}

void* operator new[](unsigned long size, unsigned long align, MemoryTag tag, const char* file, const char* func,
                     int line) {
    return atn::MemoryManager::Instance()->fn_800832AC(size, align, tag);
}

void* operator new[](unsigned long size) {
    return atn::MemoryManager::Instance()->fn_800838AC(size, MEMORY_TAG_0, "", "", 0);
}

void operator delete[](void* block) {
    atn::MemoryManager::Instance()->Free(block);
}
