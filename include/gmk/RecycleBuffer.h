#ifndef GMK_RECYCLEBUFFER_H
#define GMK_RECYCLEBUFFER_H

#include <string.h>

#include "GameCamera.h"
#include "MemoryTag.h"
#include "atn/Task.h"

// Fixed number of objects that are lent out and given back. The class name is in the type information, the names of the
// methods are descriptive.
template <typename T>
class RecycleBuffer : public atn::Task {
public:
    explicit RecycleBuffer(atn::Task* parent) : atn::Task(parent), mCount(0), mBits(0), mEntries(0) {}
    virtual ~RecycleBuffer() { Clear(); }  // 0x8044E0A8

    void Clear() {
        mCount = 0;
        if (mBits != 0) {
            delete[] mBits;
            mBits = 0;
        }
        if (mEntries != 0) {
            delete[] mEntries;
            mEntries = 0;
        }
    }

    // Inlined in 0x8044D9BC.
    void Create(unsigned int count) {
        if (mCount == count) {
            return;
        }
        Clear();
        mCount = count;
        mBits = new (MEMORY_TAG_1, "", "", 0) unsigned char[MAX(mCount / 8, 1)];
        memset(mBits, 0, MAX(mCount / 8, 1));
        mEntries = new (MEMORY_TAG_1, "", "", 0) T[mCount];
    }

    // Place of an object in mBits; the registers of 0x8044F14C and 0x8044E418 need these two calls.
    unsigned char& GetByte(unsigned int no) const { return mBits[no / 8]; }
    static int GetMask(unsigned int no) { return 1 << (no % 8); }

    // Lends out a free object, the last one if there is none. Inlined in 0x8044E418.
    T* Get() {
        if (mCount == 0) {
            return 0;
        }
        for (unsigned int i = 0; i < mCount; i++) {
            if ((GetByte(i) & GetMask(i)) != GetMask(i)) {
                GetByte(i) |= GetMask(i);
                return &mEntries[i];
            }
        }
        return &mEntries[mCount - 1];
    }

    // Inlined in 0x8044D710.
    void Release(T* entry) {
        for (unsigned int i = 0; i < mCount; i++) {
            if (&mEntries[i] == entry) {
                GetByte(i) &= ~GetMask(i);
                break;
            }
        }
    }

    unsigned int mCount;   // +0x48
    unsigned char* mBits;  // +0x4C, one bit for each object, set while it is lent out
    T* mEntries;           // +0x50
};

#endif // GMK_RECYCLEBUFFER_H
