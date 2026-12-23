#include "gmk/SavePoint.h"
#include "MemoryTag.h"
#include "atn/EffectManager.h"

namespace gmk {

SavePoint* SavePoint::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) SavePoint(parent, id, no);
    }
    return 0;
}

SavePoint* SavePoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        SavePoint* gimmick =
            new (MEMORY_TAG_12, "", "", 0) SavePoint(parent, point->mGimmickId + point->mIntParams[0], point->mNo);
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

SavePoint::~SavePoint() {
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
    }
}

bool SavePoint::Query() {
    return CheckCommonState() == 0;
}

bool SavePoint::Slot22() {
    return mState >= 1 && mUnk33C != 0;
}

bool SavePoint::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    for (int i = 0; i < 3; i++) {
        if (mUnk308[i].IsLoading()) {
            return true;
        }
    }
    return false;
}

void SavePoint::Slot7() {}

void SavePoint::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

}  // namespace gmk
