#pragma once
#ifndef ATN_MEMORYMANAGER_H
#define ATN_MEMORYMANAGER_H

#include "MemoryTag.h"

namespace atn {

// Heap owner behind operator new and delete. No member is known yet.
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
};

}  // namespace atn

#endif  // ATN_MEMORYMANAGER_H
