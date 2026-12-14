#include "Event/Actor.h"
extern "C" int strlen(const char* str);

extern "C" int fn_8067E23C(const char* lhs, const char* rhs, int length);
extern "C" void fn_8014F4FC(Event::ActorInner* inner, int field0, int field4);
extern "C" void fn_800D2338(Event::ActorInner* inner);
extern "C" int fn_8014FAD0(Event::ActorInner* inner);
extern "C" int fn_8008B140(Event::ActorInner* inner);

namespace Event {
ActorField4* Actor::GetChara() {
    return mChara;
}

int ActorNameString::GetLength() {
    if (((unsigned int)mWord0 >> 31) == 0) {
        return mLength & 0x7F;
    }
    return mCapacity;
}

char* ActorNameString::GetAt(int index) {
    char* base = ((unsigned int)mWord0 >> 31) == 0 ? &mInlineA[1] : mPtr;
    return base + index;
}

bool ActorNameString::Equals(const char* other) {
    int otherLength = strlen(other);
    int thisLength = ((unsigned int)mWord0 >> 31) == 0 ? mLength & 0x7F : mCapacity;
    const char* thisData = ((unsigned int)mWord0 >> 31) == 0 ? &mInlineA[1] : mPtr;
    int minLength = thisLength < otherLength ? thisLength : otherLength;
    return fn_8067E23C(thisData, other, minLength) == 0 && thisLength == otherLength;
}

void Actor::vfunc0() {}

void Actor::vfunc1() {
    int flag = (mChara->mFlags >> 26) & 1;
    if (mState == 7 || mState == 1) {
        if (flag != 0) {
            ActorEquipEntry* entry = mEntries;
            for (int i = 0; i < mEntryCount; i++) {
                fn_8014F4FC(mObject->mInner, entry->mField0, entry->mField4);
                entry++;
            }
            fn_800D2338(mObject->mInner);
            mObject = 0;
        }
    } else if (mState == 3) {
        if (flag != 0) {
            fn_800D2338(mObject->mInner);
            mObject = 0;
        }
    }
    mObject = 0;
    mState = 0;
}

int Actor::vfunc2() {
    int result = 1;
    if (mState != 6 && mObject != 0) {
        if (mState == 7 || mState == 1) {
            ActorInner* inner = mObject->mInner;
            if ((inner->mFlags & 2) == 2 && fn_8014FAD0(inner) == 0) {
                result = inner->mFieldAC == 3 ? 1 : 0;
            } else {
                result = 0;
            }
        } else if (mState == 3) {
            result = fn_8008B140(mObject->mInner) == 0 ? 1 : 0;
        }
    }
    return result;
}
}  // namespace Event
