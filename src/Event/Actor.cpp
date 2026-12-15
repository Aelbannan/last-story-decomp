#include "Event/Actor.h"
extern "C" int strlen(const char* str);
extern "C" int memcmp(const char* lhs, const char* rhs, int length);

extern "C" void fn_8014F4FC(Event::ActorInner* inner, int field0, int field4);
extern "C" void fn_800D2338(Event::ActorObject* object);
extern "C" int fn_8014FAD0(Event::ActorInner* inner);
extern "C" int CheckEffectActive__3gmkFPQ23atn4Task(Event::ActorInner* inner);
extern "C" Event::ActorEquipContext* fn_8000D9E8();
extern "C" Event::ActorEquipContext* fn_8000D9F0(Event::ActorEquipContext* context);
extern "C" Event::ActorObject* fn_8000DDA0(Event::ActorField4* chara, Event::ActorEquipContext* context);
extern "C" Event::ActorEquipContext* fn_8000DE3C(Event::ActorObject* object);
extern "C" Event::ActorEquipContext* fn_8000DD0C(Event::ActorEquipContext* context);
extern "C" Event::ActorEquipObject* fn_8000DD04(Event::ActorEquipContext* context);
extern "C" int fn_800DC6B4(Event::ActorEquipContext* context);
extern "C" void fn_800929C0(Event::ActorEquipContext* context, int value);
extern "C" int fn_8000DD98();
extern "C" void fn_8000DD14(Event::ActorEquipValue* value, int* stored);
extern "C" void fn_8000DE44(Event::ActorEquipField* field, Event::ActorEquipValue* value);
extern "C" int fn_80093E90(Event::ActorEquipContext* context, int value);
extern "C" void fn_8000E18C(Event::ActorEquipField* field, int* stored);
extern "C" void fn_8000DB24(Event::Actor* actor, Event::ActorField4* chara, int mode, int value);
extern "C" void fn_8000E474(Event::Actor* actor, Event::ActorField4* chara, int mode, int value);
extern "C" void fn_8000E5D0(Event::Actor* actor, int value);
extern "C" void fn_8000E6B0(Event::Actor* actor, Event::ActorField4* chara, int value);
extern "C" void fn_8000E7B8(Event::Actor* actor, Event::ActorField4* chara, int value);
extern "C" int atoi(const char* str);
extern "C" char* memset(char* dst, int value, int count);
extern char lbl_8072F924[];

namespace Event {
void Actor::vfunc0() {
    ActorField4* chara = GetChara();
    if (mName.GetLength() == 0 || !mName.Equals(lbl_8072F924 + 0x39)) {
        mState = 6;
        return;
    }
    if (mName.Equals(lbl_8072F924 + 0x40)) {
        mState = 7;
        mObject = fn_8000DDA0(chara, fn_8000D9F0(fn_8000D9E8()));
        ActorEquipObject* equipObject = fn_8000DD04(fn_8000DD0C(fn_8000DE3C(mObject)));
        if (equipObject == 0) {
            return;
        }
        for (int i = 0; i < equipObject->mCount; i++) {
            int entryValue = fn_800DC6B4(equipObject->mEntries[i]);
            fn_800929C0(fn_8000DD0C(fn_8000DE3C(mObject)), entryValue);
            int storedValue = fn_8000DD98();
            ActorEquipValue equipValue;
            fn_8000DD14(&equipValue, &storedValue);
            fn_8000DE44(&mEquipField158, &equipValue);
            fn_8000DE44(&mEquipField170, &equipValue);
            int storedValue2 = fn_80093E90(fn_8000DD0C(fn_8000DE3C(mObject)), entryValue);
            fn_8000E18C(&mEquipField164, &storedValue2);
            fn_8000E18C(&mEquipField17C, &storedValue2);
        }
        return;
    }
    int firstChar = mName.GetAt(1)[0];
    int secondChar = mName.GetAt(0)[0];
    unsigned short prefix = (secondChar << 8) | firstChar;
    char firstBuffer[0x20];
    char secondBuffer[0x20];
    memset(firstBuffer, 0, 0x20);
    memset(secondBuffer, 0, 0x20);
    char* dst = firstBuffer;
    int dstIndex = 0;
    for (int i = 2; i < mName.GetLength(); i++) {
        if (mName.GetAt(i)[0] >= '0' && mName.GetAt(i)[0] <= '9') {
            dst[dstIndex++] = mName.GetAt(i)[0];
        } else if (mName.GetAt(i)[0] == '.') {
            dst[dstIndex] = 0;
            dst = secondBuffer;
            dstIndex = 0;
        } else if (mName.GetAt(i)[0] == '_') {
        } else {
            return;
        }
    }
    dst[dstIndex] = 0;
    int secondValue = atoi(firstBuffer);
    int firstValue = atoi(secondBuffer);
    (void)firstValue;
    if (prefix == 0x656D) {
        fn_8000DB24(this, chara, 2, secondValue);
    } else if (prefix == 0x6672) {
        fn_8000DB24(this, chara, 3, secondValue);
    } else if (prefix == 0x6E70) {
        fn_8000DB24(this, chara, 1, secondValue);
    } else if (prefix == 0x6576) {
        fn_8000E474(this, chara, 4, secondValue);
    } else if (prefix == 0x676D) {
        fn_8000E5D0(this, secondValue);
    } else if (prefix == 0x6D64) {
        fn_8000E6B0(this, chara, secondValue);
    } else if (prefix == 0x646D) {
        fn_8000E7B8(this, chara, secondValue);
    }
    mEquipValue0 = 0;
    mEquipValue1 = 0;
    mEquipValue2 = 0;
}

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

static const int& MinLengthValue(const int& a, const int& b) {
    return a < b ? a : b;
}

bool ActorNameString::Equals(const char* other) {
    int otherLength = strlen(other);
    int thisLength = GetLength();
    int minLength = MinLengthValue(thisLength, GetLength());
    int result = memcmp(GetAt(0), other, MinLengthValue(otherLength, minLength));
    if (result == 0) {
        if (minLength < otherLength) {
            result = -1;
        } else if (minLength > otherLength) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result == 0;
}

void Actor::vfunc1() {
    int flag = (mChara->mFlags >> 26) & 1;
    switch (mState) {
    case 7:
    case 1:
        if (flag != 0) {
            for (int i = 0; i < mEntryCount; i++) {
                ActorEquipEntry* entry = &mEntries[i];
                fn_8014F4FC(mObject->mInner, entry->mField0, entry->mField4);
            }
            fn_800D2338(mObject);
            mObject = 0;
        }
        break;
    case 3:
        if (flag != 0) {
            fn_800D2338(mObject);
            mObject = 0;
        }
        break;
    default:
        break;
    }
    mObject = 0;
    mState = 0;
}

int Actor::vfunc2() {
    if (mState == 6) {
        return 1;
    }
    if (mObject == 0) {
        return 1;
    }
    switch (mState) {
    case 7:
    case 1:
        if ((mObject->mInner->mFlags & 2) == 2) {
            if (fn_8014FAD0(mObject->mInner) == 0) {
                if (mObject->mInner->mFieldAC == 3) {
                    return 1;
                }
            }
        }
        return 0;
    case 3:
        if (CheckEffectActive__3gmkFPQ23atn4Task(mObject->mInner) != 0) {
            return 0;
        }
        return 1;
    case 4:
        return 1;
    default:
        return 1;
    }
}
}  // namespace Event
