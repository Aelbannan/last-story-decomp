#ifndef GMK_RECYCLEBUFFER_H
#define GMK_RECYCLEBUFFER_H

#include "atn/Task.h"

namespace Event {
class PoseExtraOwner {
public:
    void ReleaseExtra();
};
} // namespace Event

template <typename T>
void DestroyEntries(T* entries);

template <typename T>
class RecycleBuffer : public atn::Task {
public:
    virtual ~RecycleBuffer() {
        mCount = 0;
        if (mBits != 0) {
            ((Event::PoseExtraOwner*)mBits)->ReleaseExtra();
            mBits = 0;
        }
        if (mEntries != 0) {
            DestroyEntries(mEntries);
            mEntries = 0;
        }
    }

    unsigned int mCount;      // +0x48
    unsigned char* mBits;   // +0x4C
    T* mEntries;            // +0x50
};

#endif // GMK_RECYCLEBUFFER_H
