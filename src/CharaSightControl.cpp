#include "CharaSightControl.h"

#include "CharaTask.h"
#include "atn/ModelBase.h"

// 0x8012980C
CharaSightControl::CharaSightControl()
    : mOwner(0),
      mType(0),
      mUnk08(0),
      mOffset(0.0f, 0.0f, 0.0f),
      mUnk18(0.0f, 0.0f, 0.0f),
      mUnk24(0.6283185f, 0.7853982f, 0.0f),
      mUnk30(0),
      mUnk34(0),
      mUnk35(0),
      mUnk36(1),
      mSpeed(0.3f),
      mEyeType(0),
      mUnk50(0),
      mEyeOffset(0.0f, 0.0f, 0.0f),
      mEyeSpeed(0.3f) {
    mUnk3C = 0.0f;
    mUnk40 = 0.0f;
    mUnk44 = 0.0f;
    mUnk48 = 0.0f;
    for (int i = 0; i < 2; i++) {
        mUnk60[i].Set(0.0f, 0.0f, 0.0f);
    }
}

// 0x801298AC
CharaSightControl::~CharaSightControl() {}

// 0x801298EC
void CharaSightControl::fn_801298EC(CharaTask* owner) {
    mOwner = owner;
    mUnk30 = owner->mModel.GetNodeNoByName("neck", 0);
}

// 0x80129930
void CharaSightControl::fn_80129930(const atn::Vector3& offset, float speed) {
    mOffset = offset;
    mType = 2;
    mSpeed = speed;
}

// 0x80129954
void CharaSightControl::fn_80129954(const atn::Vector3& offset, float speed) {
    mOffset = offset;
    mType = 3;
    mSpeed = speed;
}

// 0x80129978
void CharaSightControl::fn_80129978(atn::ModelBase* model, const char* node, const atn::Vector3& offset, float speed) {
    if (node != 0) {
        mUnk08 = model->GetNodeMatrix(node);
        mOffset = offset;
        mType = 1;
        mSpeed = speed;
    } else {
        mUnk08 = &model->mUnk008.mMtx;
        mOffset = offset;
        mType = 1;
        mSpeed = speed;
    }
}

// 0x80129A48
void CharaSightControl::fn_80129A48(float speed) {
    mUnk08 = 0;
    mOffset.Set(0.0f, 0.0f, 0.0f);
    mType = 0;
    mSpeed = speed;
}

// 0x8012ABD0
void CharaSightControl::fn_8012ABD0(const atn::Vector3& offset, float speed) {
    mEyeOffset = offset;
    mEyeType = 3;
    mSpeed = speed;
}

// 0x8012ABF4
void CharaSightControl::SetEyeTargetPoint(const atn::Vector3& offset, float speed) {
    mEyeOffset = offset;
    mEyeType = 2;
    mEyeSpeed = speed;
}

// 0x8012AC18
void CharaSightControl::fn_8012AC18(const atn::Matrix3x4* matrix, const atn::Vector3& offset, float speed) {
    mUnk50 = matrix;
    mEyeOffset = offset;
    mEyeType = 1;
    mEyeSpeed = speed;
}

// 0x8012AC40
void CharaSightControl::ClearEyeTarget(float speed) {
    mUnk50 = 0;
    mEyeOffset.Set(0.0f, 0.0f, 0.0f);
    mEyeType = 0;
    mEyeSpeed = speed;
}
