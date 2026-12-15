// Auto-generated scaffold for Event::Action
// primary vtable: 0x80793AB8  (2 virtuals)
// base:    Event::Node
#pragma once
#ifndef SCAFFOLD_EVENT_ACTION
#define SCAFFOLD_EVENT_ACTION

#include "Event/Node.h"
#include "Event/PoseData.h"

namespace Event {
struct ActionEntry {
    int mType;
    int mValue;
};
struct ActionOwnedArrayCore {
    ActionEntry* mEntries;
    int mCount;
    ~ActionOwnedArrayCore() {
        if (mEntries != 0) {
            mCount = mCount - (int)(mCount - mCount + mCount);
            ::operator delete(mEntries);
        }
    }
};
struct ActionOwnedArrayMid {
    ActionOwnedArrayCore mCore;
};
struct ActionOwnedArray {
    ActionOwnedArrayMid mMid;
};
struct ActionOwnedPtr {
    PoseExtraOwner* mPtr;
    ~ActionOwnedPtr() {
        if (mPtr != 0) {
            mPtr->ReleaseExtra();
            mPtr = 0;
        }
    }
};
class Action : public Event::Node {
private:
    ActionOwnedPtr mOwned;
    unsigned char mReserved[0x18];
    ActionOwnedArray mFirst;
    int mReserved28;
    ActionOwnedArray mSecond;

public:
    virtual Action* vfunc0(int flag);
    virtual void vfunc1(int index, int value);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTION
