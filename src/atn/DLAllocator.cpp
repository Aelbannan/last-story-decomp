#include "atn/DLAllocator.h"

extern "C" void fn_8022ADB8(atn::DLHeap*);
extern "C" atn::DLHeap* fn_8022AB18(char*, unsigned int, int);
extern "C" char* fn_8022B848(atn::DLHeap*, int, int);
extern "C" atn::DLHeap* fn_8022B114(atn::DLHeap*);
extern "C" void fn_8022B84C(char*, atn::DLHeap*);

namespace atn {

DLAllocator::~DLAllocator() {
    if (mHeap != 0) {
        fn_8022ADB8(mHeap);
    }
}

void DLAllocator::Init(char* begin, unsigned int size) {
    mBegin = begin;
    mSize = size;
    mHeap = fn_8022AB18(begin, size, 1);
}

char* DLAllocator::Alloc(int size, int align) {
    if (mBegin != 0) {
        return fn_8022B848(mHeap, align, size);
    }
    return 0;
}

DLHeap* DLAllocator::GetFreeSize() {
    if (mHeap != 0) {
        return fn_8022B114(mHeap);
    }
    return mHeap;
}

char* DLAllocator::GetEnd() {
    return mBegin + mSize;
}

char* DLAllocator::GetBegin() {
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
