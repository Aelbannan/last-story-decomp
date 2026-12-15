#include "Event/Action.h"

namespace Event {
Action* Action::vfunc0(int flag) {
    if (this != 0) {
        mSecond.~ActionOwnedArray();
        mFirst.~ActionOwnedArray();
        if (this != 0) {
            mOwned.~ActionOwnedPtr();
        }
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

void Action::vfunc1(int index, int value) {
    ActionOwnedArrayCore* second = &mSecond.mMid.mCore;
    ActionEntry* entry = index >= 0 && index < second->mCount ? &second->mEntries[index] : 0;
    entry->mValue = value;
}
}  // namespace Event
