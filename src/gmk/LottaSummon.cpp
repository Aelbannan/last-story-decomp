#include "gmk/LottaSummon.h"
#include "MemoryTag.h"
#include "atn/EffectManager.h"

namespace gmk {

LottaSummon* LottaSummon::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) LottaSummon(parent, id, no);
    }
    return 0;
}

LottaSummon* LottaSummon::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        LottaSummon* gimmick = new (MEMORY_TAG_12, "", "", 0) LottaSummon(parent, point->mGimmickId, point->mNo);
        if (gimmick != 0) {
            gimmick->mPosition = point->mPosition;
            gimmick->mRotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
            gimmick->mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
            gimmick->mPoint = point;
        }
        return gimmick;
    }
    return 0;
}

LottaSummon::~LottaSummon() {
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
    }
}

bool LottaSummon::Query() {
    return CheckCommonState() == 0;
}

void LottaSummon::Slot8() {
    Slot9();

    ScriptParam param(2);
    if (mUnk58 == 1) {
        param.mState = 1;
    }
    ScriptTrigger(&param);
}

void LottaSummon::Draw() {}

bool LottaSummon::Slot5() {
    for (int i = 0; i < 5; i++) {
        if (mUnkF4[i].IsLoading()) {
            return true;
        }
    }
    return false;
}

void LottaSummon::Slot7() {}

void LottaSummon::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool LottaSummon::Slot22() {
    return mState == 2 && mUnk138 != 0 && mUnk13C != 0;
}

}  // namespace gmk
