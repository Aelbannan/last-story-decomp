#include "Event/Action.h"

namespace Event {
Action* Action::vfunc0(int flag) {
    if (this != 0) {
        ActionOwnedArray* second = &mSecond;
        second->Release();
        ActionOwnedArray* first = &mFirst;
        first->Release();
        mOwned.Release();
    }
    if (flag > 0) {
        dtor_80084684((ActionEntry*)this);
    }
    return this;
}

void Action::vfunc1(int index, int value) {
    ActionEntry* entry = index >= 0 && index < mSecond.mCount ? &mSecond.mEntries[index] : 0;
    entry->mValue = value;
}
}  // namespace Event
