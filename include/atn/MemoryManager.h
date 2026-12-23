#pragma once
#ifndef ATN_MEMORYMANAGER_H
#define ATN_MEMORYMANAGER_H

#include "MemoryTag.h"

namespace atn {

// Heap owner behind operator new and delete. Only the first two members are known.
class MemoryManager {
public:
    static MemoryManager* Instance();  // 0x800827E0
    void Free(void* block);            // 0x80083AD4
    // The return type of the two allocators is not known, void* is likely.
    // 0x800839EC. The file, function and line are empty in the game; the last argument is not known.
    unsigned char* AllocFromMem2(unsigned long size, unsigned long align, MemoryTag tag, const char* file, const char* func,
                                 int line, int arg6);
    // Allocates from the normal heap and then from the spare one (+0x168). The name is unknown.
    unsigned char* fn_800838B8(unsigned long size, unsigned long align, MemoryTag tag, const char* file,
                               const char* func, int line);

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

private:
    int mUnk00;  // +0x00
    int mUnk04;  // +0x04, 0x20 if nothing else is set
};

}  // namespace atn

#endif  // ATN_MEMORYMANAGER_H
