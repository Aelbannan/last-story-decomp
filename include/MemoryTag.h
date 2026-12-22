#ifndef MEMORYTAG_H
#define MEMORYTAG_H

// Heap category passed to the tagged operator new. The type name comes from
// __nw__FUl9MemoryTagPCcPCci in LastWorld_tools.rso; the enumerator names are unknown.
enum MemoryTag {
    MEMORY_TAG_1 = 1,
    MEMORY_TAG_4 = 4,
    MEMORY_TAG_12 = 12
};

void* operator new(unsigned long size, MemoryTag tag, const char* file, const char* func, int line);

#endif  // MEMORYTAG_H
