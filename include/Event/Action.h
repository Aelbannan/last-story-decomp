// Auto-generated scaffold for Event::Action
// primary vtable: 0x80793AB8  (2 virtuals)
// base:    Event::Node
#pragma once
#ifndef SCAFFOLD_EVENT_ACTION
#define SCAFFOLD_EVENT_ACTION

#include "Event/Node.h"

namespace Event {
struct ActionEntry {
    int mType;
    int mValue;
};
extern "C" void dtor_80084684(ActionEntry* entries);
extern "C" void fn_80084C24(ActionEntry* entry);
struct ActionOwnedArray {
    ActionEntry* mEntries;
    int mCount;
    void Release() {
        if (this != 0 && mEntries != 0) {
            mCount = 0;
            dtor_80084684(mEntries);
        }
    }
};
struct ActionOwnedPtr {
    ActionEntry* mPtr;
    void Release() {
        if (this != 0 && mPtr != 0) {
            fn_80084C24(mPtr);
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
