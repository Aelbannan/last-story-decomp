#include "Event/Actor.h"

#include "atn/Crc.h"

#include "CharaTask.h"
#include "PlayerManager.h"
#include "atn/ModelChunk.h"

#include <stdlib.h>
#include <string.h>

class PlayerTask;

namespace atn {
class Material;
}

extern "C" {
void fn_8014F4FC(CharaTask* chara, int arg0, int arg1);
Event::ActorPuppeteerView* fn_8000DDA0(Event::CommonOwner* owner, PlayerTask* player);
CharaTask* fn_8000DE3C(Event::ActorPuppeteerView* puppeteer);
atn::Model* fn_8000DD0C(CharaTask* chara);
unsigned int fn_8000DD98(atn::Material* material);
void fn_8000DD14(atn::Color* color, const unsigned int* rgba);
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
    if (mName.length() == 0 || mName == lbl_8072F924 + 0x39) {
        mState = 6;
        return;
    }
    if (mName == lbl_8072F924 + 0x40) {
        mState = 7;
        mObject = fn_8000DDA0(owner, PlayerManager::GetInstance()->fn_8000D9F0());
        atn::ModelChunk* resource = fn_8000DD0C(fn_8000DE3C(mObject))->fn_8000DD04();
        if (resource == 0) {
            return;
        }
        for (int i = 0; i < resource->mMaterialCount; i++) {
            unsigned int hash = atn::crc32(resource->mMaterialNames[i]);
            unsigned int rgba = fn_8000DD98(fn_8000DD0C(fn_8000DE3C(mObject))->fn_800929C0(hash));
            atn::Color color;
            fn_8000DD14(&color, &rgba);
            mUnk158.push_back(color);
            mUnk170.push_back(color);
            int value = fn_8000DD0C(fn_8000DE3C(mObject))->fn_80093E90(hash);
            mUnk164.push_back(value);
            mUnk17C.push_back(value);
        }
        return;
    }
    int secondChar = mName[1];
    int firstChar = mName[0];
    unsigned short prefix = (firstChar << 8) | secondChar;
    char idText[0x20];
    char subIdText[0x20];
    memset(idText, 0, 0x20);
    memset(subIdText, 0, 0x20);
    char* dst = idText;
    int dstIndex = 0;
    for (int i = 2; i < mName.length(); i++) {
        if (mName[i] >= '0' && mName[i] <= '9') {
            dst[dstIndex++] = mName[i];
        } else if (mName[i] == '.') {
            dst[dstIndex] = 0;
            dst = subIdText;
            dstIndex = 0;
        } else if (mName[i] != '_') {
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
    mMotionActions[0] = 0;
    mMotionActions[1] = 0;
    mMotionActions[2] = 0;
}

CommonOwner* Actor::GetChara() {
    return mOwner;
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
            mObject->DeleteTask();
            mObject = 0;
        }
        break;
    case 3:
        if (flag != 0) {
            mObject->DeleteTask();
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
        if (mObject->mChara->IsLoadingArms() != 0) {
            return 0;
        }
        if (mObject->mChara->mUnkAC != 3) {
            return 0;
        }
        break;
    case 3:
        if (mObject->mModel->IsLoading() != 0) {
            return 0;
        }
        break;
    case 4:
        return 1;
    }
    return 1;
}
}  // namespace Event
