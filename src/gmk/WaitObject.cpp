#include "gmk/WaitObject.h"
#include "MemoryTag.h"

namespace gmk {

WaitObject* WaitObject::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) WaitObject(parent, id, no);
    }
    return 0;
}

WaitObject* WaitObject::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        WaitObject* gimmick = new (MEMORY_TAG_12, "", "", 0) WaitObject(parent, point->mGimmickId, point->mNo);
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

WaitObject::WaitObject(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mColli(0),
      mUnk634(0),
      mUnk7F8(0),
      mUnk7FC(0.0f, 0.0f, 0.0f),
      mUnk808(0.0f, 0.0f, 0.0f),
      mPoint(0) {
    mState = 0;
    mUnkE8 = 6;
    mUnkEC = 0;
}

void WaitObject::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

bool WaitObject::Slot22() {
    if (mState == 0) {
        return false;
    }
    for (unsigned int i = 0; i < mUnk634; i++) {
        const Unk638& row = mUnk638[i];
        if (row.mState == mState && row.mType == 4) {
            return true;
        }
    }
    return false;
}

atn::ColliBase* WaitObject::Slot18() {
    for (unsigned int i = 0; i < mUnk634; i++) {
        const Unk638& row = mUnk638[i];
        if (row.mState == mState && row.mType == 5 && mUnk51C[mState].mColli != 0) {
            return mUnk51C[mState].mColli;
        }
    }
    return 0;
}

int WaitObject::Slot21() {
    return Slot20() > 0.0f;
}

atn::Model* WaitObject::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
