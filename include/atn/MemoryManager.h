#pragma once
#ifndef ATN_MEMORYMANAGER_H
#define ATN_MEMORYMANAGER_H

namespace atn {

// Heap owner behind operator new and delete. No member is known yet.
class MemoryManager {
public:
    static MemoryManager* Instance();  // 0x800827E0
    void Free(void* block);            // 0x80083AD4
};

}  // namespace atn

#endif  // ATN_MEMORYMANAGER_H
