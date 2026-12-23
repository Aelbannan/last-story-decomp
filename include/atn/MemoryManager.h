#pragma once
#ifndef ATN_MEMORYMANAGER_H
#define ATN_MEMORYMANAGER_H

#include "MemoryTag.h"
#include "atn/DLAllocator.h"

namespace atn {

// Heap owner behind operator new and delete. Only the members used so far are listed.
class MemoryManager {
public:
    static MemoryManager* Instance();  // 0x800827E0
    void Free(void* block);            // 0x80083AD4
    // The return type of the two allocators is not known, void* is likely.
    // 0x800839EC. The file, function and line are empty in the game; the last argument is not known.
    unsigned char* AllocFromMem2(unsigned long size, unsigned long align, MemoryTag tag, const char* file, const char* func,
                                 int line, int arg6);
    // 0x800838AC: calls 0x800832AC with the alignment of +0x04.
    unsigned char* fn_800838AC(unsigned long size, MemoryTag tag, const char* file, const char* func, int line);
    // Allocates from the normal heap and then from the spare one (+0x168). The name is unknown.
    unsigned char* fn_800838B8(unsigned long size, unsigned long align, MemoryTag tag, const char* file,
                               const char* func, int line);

    // Inlined in 0x8036BC40, the names are descriptive.
    unsigned int GetMem1Size() { return mUnk138.GetEnd() - mUnk138.GetBegin() + 4; }
    unsigned int GetMem2Size() { return mUnk150.GetEnd() - mUnk150.GetBegin() + 4; }
    unsigned int GetDebugSize() { return mUnk168.GetEnd() - mUnk168.GetBegin() + 4; }

    // Sets the two values that the array operator new gives to 0x800838B8 (0x800846FC), 0x803C5FC4; called around the
    // allocation of many small arrays. The names are not known.
    void fn_803C5FC4(int a, int align) {
        mUnk00 = a;
        mUnk04 = align;
    }
    // Sets them back, 0x803C5FD0.
    void fn_803C5FD0() {
        mUnk00 = 0;
        mUnk04 = 0x20;
    }

    int mUnk00;  // +0x00
    int mUnk04;  // +0x04, 0x20 if nothing else is set
    unsigned char mUnk08[0x130];   // +0x008, unknown
    DLAllocator mUnk138;           // +0x138, "MEM1" together with +0x150 (0x8036BC40)
    DLAllocator mUnk150;           // +0x150, "MEM2"
    DLAllocator mUnk168;           // +0x168, "MEMDBG", the spare heap
};

// Sets the two values for the time it exists. Used in 0x800BD9C0; the name is descriptive.
class MemoryScope {
public:
    MemoryScope(int a, int align);  // 0x80083F50
    ~MemoryScope();                 // 0x80084110
};

}  // namespace atn

#endif  // ATN_MEMORYMANAGER_H
