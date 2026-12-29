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

// An address of the arenas as a number. Inferred: the registers of MemoryManager::Init need objects of one word here, plain
// pointers and numbers give others. Nothing else in the game proves the class, all names are descriptive.
class MemoryAddress {
public:
    explicit MemoryAddress(unsigned char* pointer) : mValue((unsigned int)pointer) {}
    explicit MemoryAddress(unsigned int value) : mValue(value) {}
    MemoryAddress operator+(unsigned int bytes) const { return MemoryAddress(mValue + bytes); }
    friend MemoryAddress operator-(MemoryAddress a, const MemoryAddress& b) { return MemoryAddress(a.mValue - b.mValue); }
    unsigned char* GetPointer() const { return (unsigned char*)mValue; }
    unsigned int GetValue() const { return mValue; }

private:
    unsigned int mValue;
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
    return MemoryManager::Instance()->Alloc(size, 0x20, MEMORY_TAG_0, "", "", 0);
}

static void FreeBlock(MEMAllocator* allocator, void* block) {
    MemoryManager::Instance()->Free(block);
}

static void* AllocMem2(MEMAllocator* allocator, u32 size) {
    return MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_0, "", "", 0, 0);
}

static MEMAllocatorFunc sMem1Funcs = {AllocMem1, FreeBlock};   // 0x80778550
static MEMAllocatorFunc sMem2Funcs = {AllocMem2, FreeBlock};   // 0x80778558

}  // namespace atn

// Memory of malloc in MSL.
extern "C" void* __sys_alloc(unsigned long size) {
    return atn::MemoryManager::Instance()->Alloc(size, MEMORY_TAG_0, "", "", 0);
}

extern "C" void __sys_free(void* block) {
    atn::MemoryManager::Instance()->Free(block);
}

namespace atn {

MemoryManager* MemoryManager::Instance() {
    static MemoryManager instance;
    return &instance;
}

MemoryManager::MemoryManager()
    : mMem2First(0), mDefaultAlign(0x20), mSma1(sBlockSizes1), mSma2(sBlockSizes2), mUseMutex(0) {
    Init();
}

MemoryManager::~MemoryManager() {}

void MemoryManager::Init() {
    MemoryAddress mem1End((unsigned char*)OSGetMEM1ArenaHi());
    MemoryAddress mem1Begin((unsigned char*)OSGetMEM1ArenaLo());
    unsigned int mem1Size = (mem1End - mem1Begin).GetValue();
    mMatrixBuffers.Init(mem1Begin.GetPointer(), 0x100000, "MatrixBuffers");
    MemoryAddress heapBegin = mem1Begin + 0x100000;
    mMem1.Init(heapBegin.GetPointer(), mem1Size - 0x100000, "MEM1");

    MemoryAddress mem2End((unsigned char*)OSGetMEM2ArenaHi());
    MemoryAddress mem2Begin((unsigned char*)OSGetMEM2ArenaLo());
    unsigned int mem2Size = (mem2End - mem2Begin).GetValue();
    // More than 64 MB: a console for development.
    if (mem2Size > 0x4000000) {
        unsigned int heapSize = mem2Size - 0x4100000;
        mMem2.Init(mem2Begin.GetPointer(), heapSize, "MEM2");
        MemoryAddress next(mem2Begin.GetValue() + heapSize);
        MemoryAddress overflow = next + 0x200000;
        mOverflow.Init(overflow.GetPointer(), mem2Size - heapSize - 0x200000, "Overflow");
        mMindows.Init(next.GetPointer(), 0x200000, "Mindows");
    } else {
        mMem2.Init(mem2Begin.GetPointer(), mem2Size, "MEM2");
    }

    mMem1Allocator.pFunc = &sMem1Funcs;
    mMem1Allocator.pHeap = 0;
    mMem1Allocator.heapParam1 = 0;
    mMem1Allocator.heapParam2 = 0;
    mMem1Allocator2.pFunc = &sMem1Funcs;
    mMem1Allocator2.pHeap = 0;
    mMem1Allocator2.heapParam1 = 0;
    mMem1Allocator2.heapParam2 = 0;
    mMem2Allocator.pFunc = &sMem2Funcs;
    mMem2Allocator.pHeap = 0;
    mMem2Allocator.heapParam1 = 0;
    mMem2Allocator.heapParam2 = 0;

    mSma1.Init(mMem1.Alloc(mSma1.GetMemorySize(), 0x20, MEMORY_TAG_0, "SMA1"));
    mSma2.Init(mMem2.Alloc(mSma2.GetMemorySize(), 0x20, MEMORY_TAG_0, "SMA2"));
}

// Follows the public decompilation of the European version (TheSoraHD/TheLastStoryDecomp, CC0).
unsigned char* MemoryManager::Alloc(unsigned long size, unsigned long align, MemoryTag tag) {
    MutexLock lock(GetMutex());
    if (tag == MEMORY_TAG_13) {
        return mOverflow.Alloc(size, align, tag, "");
    }
    if (tag == MEMORY_TAG_14) {
        unsigned char* mindowsBlock = mMindows.Alloc(size, align, tag, "");
        return mindowsBlock;
    }
    unsigned char* block;
    if (mMem2First == 0 && size <= 0x60 && mSma1.IsValid()) {
        block = mSma1.Alloc(size, align, tag, "");
        if (block != 0) {
            return block;
        }
        if (size <= 0x40 && mSma2.IsValid()) {
            block = mSma2.Alloc(size, align, tag, "");
            if (block != 0) {
                return block;
            }
        }
    } else if (mMem2First == 1 && size <= 0x40 && mSma2.IsValid()) {
        block = mSma2.Alloc(size, align, tag, "");
        if (block != 0) {
            return block;
        }
    }

    if (tag == MEMORY_TAG_9) {
        block = mMatrixBuffers.Alloc(size, align, tag, "");
    } else if (mMem2First == 0) {
        block = mMem1.Alloc(size, align, tag, "");
        if (block == 0) {
            block = mMem2.Alloc(size, align, tag, "");
            if (block == 0) {
                block = mOverflow.Alloc(size, align, tag, "");
            }
        }
    } else {
        block = mMem2.Alloc(size, align, tag, "");
        if (block == 0) {
            block = mOverflow.Alloc(size, align, tag, "");
        }
    }
    return block;
}

unsigned char* MemoryManager::Alloc(unsigned long size, MemoryTag tag, const char* file, const char* func,
                                    int line) {
    return Alloc(size, mDefaultAlign, tag);
}

unsigned char* MemoryManager::Alloc(unsigned long size, unsigned long align, MemoryTag tag, const char* file,
                                    const char* func, int line) {
    MutexLock lock(GetMutex());
    unsigned char* block;
    if (tag == MEMORY_TAG_9) {
        block = mMatrixBuffers.Alloc(size, align, tag, file);
    } else {
        block = mMem1.Alloc(size, align, tag, file);
    }
    if (block == 0) {
        if (mOverflow.GetSize() != 0) {
            block = mOverflow.Alloc(size, align, tag, file);
        } else {
            block = mMem2.Alloc(size, align, tag, file);
        }
    }
    return block;
}

unsigned char* MemoryManager::AllocFromMem2(unsigned long size, unsigned long align, MemoryTag tag, const char* file,
                                            const char* func, int line, int allowFail) {
    unsigned char* block;
    {
        MutexLock lock(GetMutex());
        block = mMem2.Alloc(size, align, tag, file);
        if (block == 0) {
            block = mOverflow.Alloc(size, align, tag, file);
        }
    }
    if (allowFail != 0 && block == 0) {
        return 0;
    }
    return block;
}

// Does the block belong to the allocator. Inlined in MemoryManager::Free; the name is descriptive.
static bool IsOwner(const IAllocator& allocator, const unsigned char* block) {
    return block >= allocator.GetBegin() && block <= allocator.GetEnd();
}

void MemoryManager::Free(void* memory) {
    if (memory != 0) {
        MutexLock lock(GetMutex());
        unsigned char* block = (unsigned char*)memory;
        if (IsOwner(mSma1, block)) {
            mSma1.Free(block);
        } else if (IsOwner(mSma2, block)) {
            mSma2.Free(block);
        } else if (IsOwner(mMem1, block)) {
            mMem1.Free(block);
        } else if (IsOwner(mMatrixBuffers, block)) {
            mMatrixBuffers.Free(block);
        } else if (IsOwner(mMem2, block)) {
            mMem2.Free(block);
        } else if (IsOwner(mOverflow, block)) {
            mOverflow.Free(block);
        } else if (IsOwner(mMindows, block)) {
            mMindows.Free(block);
        }
    }
}

MemoryScope::MemoryScope(int mem2First, int align) {
    MemoryManager::Instance()->SetAllocMode(mem2First, align);
}

MemoryScope::~MemoryScope() {
    MemoryManager::Instance()->ResetAllocMode();
}

}  // namespace atn

void* operator new(unsigned long size, MemoryTag tag, const char* file, const char* func, int line) {
    return atn::MemoryManager::Instance()->Alloc(size, tag, file, func, line);
}

void* operator new(unsigned long size) {
    return atn::MemoryManager::Instance()->Alloc(size, MEMORY_TAG_0, "", "", 0);
}

void operator delete(void* block) {
    atn::MemoryManager::Instance()->Free(block);
}

void* operator new[](unsigned long size, MemoryTag tag, const char* file, const char* func, int line) {
    return atn::MemoryManager::Instance()->Alloc(size, tag, file, func, line);
}

void* operator new[](unsigned long size, unsigned long align, MemoryTag tag, const char* file, const char* func,
                     int line) {
    return atn::MemoryManager::Instance()->Alloc(size, align, tag);
}

void* operator new[](unsigned long size) {
    return atn::MemoryManager::Instance()->Alloc(size, MEMORY_TAG_0, "", "", 0);
}

void operator delete[](void* block) {
    atn::MemoryManager::Instance()->Free(block);
}
