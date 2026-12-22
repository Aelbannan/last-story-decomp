#include "gmk/PlayEffect.h"
#include "Config.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"

#include <string.h>

extern "C" char* fn_8005B9CC(atn::CsvTab*);
extern "C" int fn_8005BBF8(atn::CsvTab*);
extern "C" void fn_80232B7C(const atn::Task* key, int group);
extern "C" atn::SoundHandle fn_800C344C(const char*, float, const atn::Vector3*, int, int);

// SoundHandle::Stop(int, int) in the RSO.
extern "C" void Reset__Q23gmk13PlayEffectSubFii(atn::SoundHandle* handle, int fade, int arg2);
extern "C" void fn_800CB440(atn::SoundHandle* handle, const atn::SoundHandle* other);  // assignment

namespace gmk {

PlayEffect* PlayEffect::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) PlayEffect(parent, id, no);
    }
    return 0;
}

PlayEffect::~PlayEffect() {
    Reset__Q23gmk13PlayEffectSubFii(&mSound, 0, 0);
    if (mModel != 0) {
        delete mModel;
    }
}

bool PlayEffect::Query() {
    return !CheckCommonState();
}

void PlayEffect::LoopExecute() {
    if (mState == 0) {
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        Reset__Q23gmk13PlayEffectSubFii(&mSound, 10, 0);
        mFieldF4 = 0;
        Slot8();
    }

    if (mModel != 0) {
        Update(*mModel, 1);
    }
    switch (mState) {
    case 1:
        if (mFieldF4 != 0) {
            UpdateEffect(1);
        }
        break;
    case 2:
    case 3:
        if (mFieldF4 == 0) {
            UpdateEffect(0);
        }
        break;
    default:
        break;
    }
}

void PlayEffect::Draw() {
    if (Config::instance_->mUnk074 != 0) {
        fn_803EDCF4();
    }
}

bool PlayEffect::Slot5() {
    for (int i = 0; i < 2; i++) {
        if (mItems[i].mEff.IsLoading() || mItems[i].mEfp.IsLoading()) {
            return true;
        }
    }
    if (mModel != 0) {
        if (mModel->IsLoading()) {
            return true;
        }
    }
    return false;
}

void PlayEffect::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    char* token;

    do {
        token = fn_8005B9CC(&csv);
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                mModel = new (MEMORY_TAG_12, "", "", 0) atn::Model(8, 0x20);
                mModel->LoadRequest(fn_8005B9CC(&csv), 0);
                fn_803EC7A0(mModel, &csv);
            } else if (strcmp(token, "EFF") == 0) {
                for (int i = 0; i < 2; i++) {
                    if (strlen(fn_8005B9CC(&csv)) != 0) {
                        mItems[i].mEff.LoadRequest(csv.mBuffer1);
                    }
                }
            } else if (strcmp(token, "EFP") == 0) {
                for (int i = 0; i < 2; i++) {
                    if (strlen(fn_8005B9CC(&csv)) != 0) {
                        mItems[i].mEfp.LoadRequest(csv.mBuffer1);
                    }
                }
            } else if (strcmp(token, "SE") == 0) {
                for (int i = 0; i < 2; i++) {
                    mItems[i].mName = fn_8005B9CC(&csv);
                }
            } else if (strcmp(token, "FLAG") == 0) {
                token = fn_8005B9CC(&csv);
                while (token[0] != 0) {
                    if (strcmp(token, "EFF_REFLECT") == 0) {
                        mFlags16C |= 1;
                    }
                    token = fn_8005B9CC(&csv);
                }
            } else if (strcmp(token, "INIT") == 0) {
                mField170 = (strcmp(fn_8005B9CC(&csv), "ON") == 0) ? 3 : 1;
            }
        }
    } while (fn_8005BBF8(&csv));
}

void PlayEffect::Slot8() {
    Slot9();
    ScriptParam param;
    param.mState = (mUnk58 == 0) ? mField170 : 3;
    ScriptTrigger(&param);
}

int PlayEffect::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    int value = param->mState;
    mState = value;
    return value;
}

void PlayEffect::UpdateEffect(int mode) {
    atn::EffectManager::instance_->GroupClear(this, 0, 1);
    Reset__Q23gmk13PlayEffectSubFii(&mSound, 10, 0);
    PlayEffectElem* elem = &mItems[mode];
    if (mode == 0) {
        atn::EffectManager::instance_->mUnkB8 = 1;
    }
    fn_80232B7C(this, 0);
    if (elem->mEff.mField00 != 0) {
        if (mModel != 0) {
            atn::EffectManager::instance_->PlayEx(&elem->mEff, -1, 4, mModel, 0, 0, 1.0f, 0, 0, -1, 1);
        } else {
            atn::EffectManager::instance_->PlayEx(&elem->mEff, -1, 0, 0, &mPosition, &mRotation, 1.0f, 0, 0, -1, 1);
        }
    }
    if (mModel != 0) {
        atn::EffectManager::instance_->PlayEfp(elem->mEfp, mModel, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(elem->mEfp, mPosition, mRotation, 1.0f);
    }
    if ((mFlags16C & 1) == 1) {
        atn::EffectManager::instance_->GroupSetFlag(this, 0, 8);
    }
    if (mode == 0) {
        atn::EffectManager::instance_->mUnkB8 = 0;
    }
    atn::SoundHandle sound = fn_800C344C(elem->mName.c_str(), 1.0f, &mPosition, 0, -1);
    if (mode == 0) {
        fn_800CB440(&mSound, &sound);
    }
    mFieldF4 = (mode == 0);
}

void PlayEffect::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

} // namespace gmk
