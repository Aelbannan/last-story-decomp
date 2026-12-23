#include "atn/DLAllocator.h"

extern "C" void fn_8022ADB8(atn::DLHeap*);
extern "C" atn::DLHeap* fn_8022AB18(unsigned char*, unsigned int, int);
extern "C" unsigned char* fn_8022B848(atn::DLHeap*, unsigned long, unsigned long);
extern "C" void fn_8022B114(atn::DLHeap*, unsigned char*);
extern "C" void fn_8022B84C(char*, atn::DLHeap*);

namespace atn {

DLAllocator::DLAllocator() : mBegin(0), mSize(0), mField0C(0), mField10(0), mHeap(0) {}

DLAllocator::~DLAllocator() {
    if (mHeap != 0) {
        fn_8022ADB8(mHeap);
    }
}

void DLAllocator::Init(unsigned char* begin, unsigned int size, const char* name) {
    mBegin = begin;
    mSize = size;
    mHeap = fn_8022AB18(begin, size, 1);
}

unsigned char* DLAllocator::Alloc(unsigned long size, unsigned long align, MemoryTag tag, const char* name) {
    if (mBegin != 0) {
        return fn_8022B848(mHeap, align, size);
    }
    return 0;
}

void DLAllocator::Free(unsigned char* block) {
    if (mHeap != 0) {
        fn_8022B114(mHeap, block);
    }
}

unsigned char* DLAllocator::GetEnd() const {
    return mBegin + mSize;
}

unsigned char* DLAllocator::GetBegin() const {
    return mBegin;
}

unsigned int DLAllocator::GetField10() {
    if (mBegin != 0) {
        return mField10;
    }
    return 0;
}

unsigned int DLAllocator::GetSize() {
    return mSize;
}

void DLAllocator::GetInfo() {
    if (mHeap != 0) {
        char buf[0x28];
        fn_8022B84C(buf, mHeap);
    }
}

}  // namespace atn
