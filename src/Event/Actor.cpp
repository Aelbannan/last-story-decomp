#include "Event/Actor.h"

#include "CharaTask.h"

#include <stdlib.h>
#include <string.h>

class PlayerManager;
class PlayerTask;

namespace atn {
class Material;
}

namespace Event {

// The model resource fields read here: +0x16C of atn::Model points to it.
struct ActorModelResourceView {
    unsigned char mUnk00[0x30];
    int mMaterialCount;                    // +0x30
    unsigned char mUnk34[0x1C];            // +0x34
    const char* mMaterialNames[1];         // +0x50, mMaterialCount entries
};

}  // namespace Event

extern "C" {
void fn_8014F4FC(CharaTask* chara, int arg0, int arg1);
void fn_800D2338(atn::Task* task);
int fn_8014FAD0(CharaTask* chara);
int CheckEffectActive__3gmkFPQ23atn4Task(atn::Model* model);
PlayerManager* fn_8000D9E8();
PlayerTask* fn_8000D9F0(PlayerManager* manager);
Event::ActorPuppeteerView* fn_8000DDA0(Event::CommonOwner* owner, PlayerTask* player);
CharaTask* fn_8000DE3C(Event::ActorPuppeteerView* puppeteer);
atn::Model* fn_8000DD0C(CharaTask* chara);
Event::ActorModelResourceView* fn_8000DD04(atn::Model* model);
int fn_800DC6B4(const char* text);
atn::Material* fn_800929C0(atn::Model* model, int hash);
unsigned int fn_8000DD98(atn::Material* material);
void fn_8000DD14(atn::Color* color, const unsigned int* rgba);
void fn_8000DE44(std::vector<atn::Color>* colors, const atn::Color* value);
int fn_80093E90(atn::Model* model, int hash);
void fn_8000E18C(std::vector<int>* values, const int* value);
void fn_8000DB24(Event::Actor* actor, Event::CommonOwner* owner, int type, int id);
void fn_8000E474(Event::Actor* actor, Event::CommonOwner* owner, int type, int id);
void fn_8000E5D0(Event::Actor* actor, int id, int subId);
void fn_8000E6B0(Event::Actor* actor, Event::CommonOwner* owner, int id);
void fn_8000E7B8(Event::Actor* actor, Event::CommonOwner* owner, int id);

extern char lbl_8072F924[];
}

namespace Event {
void Actor::vfunc0() {
    CommonOwner* owner = GetChara();
    if (mName.GetLength() == 0 || mName.Equals(lbl_8072F924 + 0x39)) {
        mState = 6;
        return;
    }
    if (mName.Equals(lbl_8072F924 + 0x40)) {
        mState = 7;
        mObject = fn_8000DDA0(owner, fn_8000D9F0(fn_8000D9E8()));
        ActorModelResourceView* resource = fn_8000DD04(fn_8000DD0C(fn_8000DE3C(mObject)));
        if (resource == 0) {
            return;
        }
        for (int i = 0; i < resource->mMaterialCount; i++) {
            int hash = fn_800DC6B4(resource->mMaterialNames[i]);
            unsigned int rgba = fn_8000DD98(fn_800929C0(fn_8000DD0C(fn_8000DE3C(mObject)), hash));
            atn::Color color;
            fn_8000DD14(&color, &rgba);
            fn_8000DE44(&mUnk158, &color);
            fn_8000DE44(&mUnk170, &color);
            int value = fn_80093E90(fn_8000DD0C(fn_8000DE3C(mObject)), hash);
            fn_8000E18C(&mUnk164, &value);
            fn_8000E18C(&mUnk17C, &value);
        }
        return;
    }
    int secondChar = mName.GetAt(1)[0];
    int firstChar = mName.GetAt(0)[0];
    unsigned short prefix = (firstChar << 8) | secondChar;
    char idText[0x20];
    char subIdText[0x20];
    memset(idText, 0, 0x20);
    memset(subIdText, 0, 0x20);
    char* dst = idText;
    int dstIndex = 0;
    for (int i = 2; i < mName.GetLength(); i++) {
        if (mName.GetAt(i)[0] >= '0' && mName.GetAt(i)[0] <= '9') {
            dst[dstIndex++] = mName.GetAt(i)[0];
        } else if (mName.GetAt(i)[0] == '.') {
            dst[dstIndex] = 0;
            dst = subIdText;
            dstIndex = 0;
        } else if (mName.GetAt(i)[0] != '_') {
            return;
        }
    }
    dst[dstIndex] = 0;
    int id = atoi(idText);
    int subId = atoi(subIdText);
    switch (prefix) {
    case 'em':
        fn_8000DB24(this, owner, 2, id);
        break;
    case 'fr':
        fn_8000DB24(this, owner, 3, id);
        break;
    case 'np':
        fn_8000DB24(this, owner, 1, id);
        break;
    case 'ev':
        fn_8000E474(this, owner, 4, id);
        break;
    case 'gm':
        fn_8000E5D0(this, id, subId);
        break;
    case 'md':
        fn_8000E6B0(this, owner, id);
        break;
    case 'dm':
        fn_8000E7B8(this, owner, id);
        break;
    }
    mUnkB8 = 0;
    mUnkBC = 0;
    mUnkC0 = 0;
}

CommonOwner* Actor::GetChara() {
    return mOwner;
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

static inline const unsigned int& MinLength(const unsigned int& a, const unsigned int& b) {
    return b < a ? b : a;
}

bool ActorNameString::Equals(const char* other) {
    unsigned int otherLength = strlen(other);
    unsigned int count = GetLength();
    const char* data;
    unsigned int thisLength;
    if (((unsigned int)mWord0 >> 31) == 0) {
        data = &mInlineA[1];
        thisLength = mLength & 0x7F;
    } else {
        data = mPtr;
        thisLength = mCapacity;
    }
    unsigned int length = MinLength(thisLength, count);
    int result = memcmp(data, other, MinLength(length, otherLength));
    if (result == 0) {
        if (length < otherLength) {
            result = -1;
        } else if (length == otherLength) {
            result = 0;
        } else {
            result = 1;
        }
    }
    return result == 0;
}

void Actor::vfunc1() {
    int flag = (mOwner->mFlags >> 26) & 1;
    switch (mState) {
    case 7:
    case 1:
        if (flag != 0) {
            for (int i = 0; i < (int)mEquipment.size(); i++) {
                fn_8014F4FC(mObject->mChara, mEquipment[i].mUnk00, mEquipment[i].mUnk04);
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
        if ((mObject->mChara->GetFlags() & 2) != 2) {
            return 0;
        }
        if (fn_8014FAD0(mObject->mChara) != 0) {
            return 0;
        }
        if (mObject->mChara->mUnkAC != 3) {
            return 0;
        }
        break;
    case 3:
        if (CheckEffectActive__3gmkFPQ23atn4Task(mObject->mModel) != 0) {
            return 0;
        }
        break;
    case 4:
        return 1;
    }
    return 1;
}
}  // namespace Event
