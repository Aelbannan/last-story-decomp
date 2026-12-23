#include "chr/ControlDamage.h"

#include <boost/bind.hpp>

#include "GimmickCommon.h"
#include "MP/Manager2.h"
#include "atn/ColliBase.h"
#include "atn/Color.h"
#include "atn/IRender.h"
#include "atn/RenderConfig.h"
#include "atn/Scene.h"
#include "chr/ControlExtern.h"
#include "gmk/ScriptParam.h"
#include "revolution/mtx.h"

extern "C" {
void fn_801070C8(BattleTask* battle, int effect, int, int, int, const atn::Vector3* position,
                 const atn::Vector3* rotation, float scale, const atn::Color& color);
void fn_80107208(BattleTask* battle, int sound, const atn::Vector3* position, float volume);
}

namespace chr {

static const char* const sHitSeNames[] = {"SE_BTCOM_016", "SE_BTCOM_017", "SE_BTCOM_018", 0};

static inline const atn::Scene* GetModelScene(const atn::ModelBase& model) {
    const atn::Scene* scene = model.mScene;
    if (scene == 0) {
        scene = atn::RenderManager::instance_->mScene;
    }
    return scene;
}

int ControlDamage::VFunc01() {
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk14 = mUnk14 - step;
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if ((model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) || mUnk14 <= 0.0f) {
        result = 1;
    }
    mOwner->fn_8013CB68(0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlGuard::VFunc01() {
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk18 = mUnk18 - step;
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if ((model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) || mUnk18 <= 0.0f) {
        result = 1;
    }
    mOwner->fn_8013CB68(0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlAvoid::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) {
        result = 1;
    }
    mOwner->fn_8013CB68(0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlKnockdown::VFunc01() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (fn_801AE41C()) {
        mOwner->fn_80176DFC(0, 0, 0);
        result = 1;
    }
    switch (mUnk18) {
    case 0:
        if (model.GetMotionFrame(0) > mUnk1C) {
            CharaTask* owner = mOwner;
            owner->mUnk6B8 = atn::Vector3(0.0f, 0.0f, 0.0f);
        }
        if (mUnk38 != 0 && model.GetMotion(0x3D) != 0) {
            atn::Vector3 start(mOwner->mPosition);
            start.y += mOwner->mUnk620;
            atn::Vector3 end(0.0f, 0.0f, 2.0f + mOwner->mUnk620);
            atn::Matrix3x4 matrix;
            PSMTXRotRad(matrix.m, 'y', 3.1415927f + mUnk08.y);
            PSMTXMultVec(matrix.m, (const Vec*)&end, (Vec*)&end);
            end += start;
            atn::ColliEntry entry;
            atn::ColliList* list = lbl_8087EE98;
            if (fn_8004ED34(list, &entry, &start, &end, mOwner->fn_80179D44() | 0x80000000, 0, 0)) {
                if ((entry.mOwner->GetFlags() & 8) == 8 && mUnk20 != 0) {
                    GimmickCommon* gimmick = static_cast<GimmickCommon*>(entry.mOwner->GetOwner());
                    if (gimmick->mKind == 1 && gimmick->Slot21() != 0) {
                        gmk::ScriptParam param;
                        param.mState = 4;
                        gimmick->ScriptTrigger(&param);
                    }
                }
                if ((entry.mUnk3C & 4u) != 4) {
                    model.SetMotion(0, 0x3F, 0.0f, 0, 0, 0.1f, 1);
                    mUnk14 = 0;
                    mUnk18 = 1;
                    CharaTask* owner = mOwner;
                    if (owner->mUnk5B0 < 10.0f) {
                        atn::SE::Play(sHitSeNames[1], owner->mPosition, 1.0f, 0, -1);
                    } else {
                        atn::SE::Play(sHitSeNames[2], owner->mPosition, 1.0f, 0, -1);
                    }
                }
            }
        }
        mUnk14++;
        break;
    case 1:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            model.SetMotion(0, 0x40, 0.0f, 1, 0, 0.1f, 1);
            mUnk18 = 2;
        } else {
            CharaTask* owner = mOwner;
            atn::Vector3 velocity(owner->mUnk574);
            velocity.y = 0.0f;
            owner->mUnk574 = velocity;
        }
        break;
    case 2:
        if (mOwner->mUnk574.y > -0.1f) {
            atn::Vector3 start(mOwner->mPosition);
            atn::Vector3 end(mOwner->mPosition);
            start.y += 3.0f;
            end.y -= 3.0f;
            atn::ColliList* list = lbl_8087EE98;
            if (fn_8004ED34(list, 0, &start, &end, mOwner->fn_80179D44() | 0x80000000, 0, 0)) {
                model.SetMotion(0, 0x3D, 0.0f, 1, 0, 0.1f, 1);
                mUnk14 = 0;
                mUnk18 = 3;
            }
        }
        mUnk14++;
        break;
    case 3:
        mUnk14++;
        break;
    }
    if (mUnk3C != 0) {
        int motionNo = model.mMotionSets[0].mMotionNo;
        float frame = model.GetMotionFrame(0);
        int landed = 0;
        if (motionNo == 0x2E || motionNo == 0x38) {
            if (frame >= 12.0f) {
                landed = 1;
            }
        } else if (motionNo == 0x2F || motionNo == 0x39) {
            if (frame >= 26.0f) {
                landed = 1;
            }
        } else if (motionNo == 0x30 || motionNo == 0x3A) {
            if (frame >= 26.0f) {
                landed = 1;
            }
        }
        if (landed) {
            mUnk3C = 0;
            atn::Vector3 start(mOwner->mPosition);
            atn::Vector3 end(start);
            const atn::Matrix3x4* node = mOwner->mModel.GetNodeMatrix("spine1");
            if (node == 0) {
                node = mOwner->mModel.GetNodeMatrix("hips");
            }
            if (node != 0) {
                start = node->GetTranslation();
                end = start;
                end.y -= 5.0f;
            } else {
                start.y += 3.0f;
                end.y -= 3.0f;
            }
            atn::ColliEntry entry;
            atn::ColliList* list = lbl_8087EE98;
            if (fn_8004ED34(list, &entry, &start, &end, mOwner->fn_80179D44() | 0x80000000, 0, 0) &&
                entry.mTransform != 0) {
                int attrId = entry.mTransform->mField00;
                if ((attrId >= 20 && attrId <= 21) || (attrId >= 28 && attrId <= 29)) {
                    atn::Vector3 position(entry.mPosition);
                    if (GetModelScene(mOwner->mModel) != 0) {
                        position.y = -GetModelScene(mOwner->mModel)->mUnk154.w *
                                         GetModelScene(mOwner->mModel)->mUnk154.y + 0.01f;
                    }
                    fn_801070C8(BattleTask::instance_, 0x7D7, 0, 0, 0, &entry.mPosition, &mOwner->mRotation, 1.0f,
                                atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                    fn_80107208(BattleTask::instance_, 0x7D7, &entry.mPosition, 1.0f);
                }
            }
        }
    }
    mOwner->fn_8013CB68(0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlKnockdown::fn_801AE41C() {
    if (mUnk14 > 0x5A) {
        return 1;
    }
    atn::Model& model = mOwner->mModel;
    switch (mUnk18) {
    case 0: {
        int result = 0;
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) {
            result = 1;
        }
        return result;
    }
    case 3:
        return mUnk14 > 0xF;
    }
    return 0;
}

boost::function<void()> ControlKnockdown::VFunc02() const {
    if (mUnk24) {
        return mUnk24;
    }
    return boost::bind(&CharaTask::fn_8015ECC4, mOwner);
}

void ControlKnockdown::VFunc05() {
    if (mOwner->IsUnkD()) {
        mOwner->mColliCapsule.SetFlags(1);
    }
    mOwner->fn_80176DFC(0, 0, 0);
}

int ControlGetUp::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        result = 1;
        if (mOwner->mType == 0 && lbl_8087F610 != 0 && lbl_8087F610->mMode540 != 2) {
            fn_804DA694(lbl_8087F610);
        }
    }
    mOwner->fn_8013CB68(0.0f, mOwner->mRotation, mOwner->mMoveSpeed, 0);
    return result;
}

ControlRevival::ControlRevival(CharaTask* owner, int time) : ControlBase(owner), mUnk08(time) {
    mOwner->mUnk560 = 0x1C;
    mOwner->mModel.SetMotionSpeed(0, 0.0f);
}

int ControlRevival::VFunc01() {
    int result = 0;
    if (--mUnk08 < 0) {
        mOwner->mColliCapsule.SetFlags(1);
        mOwner->fn_8015495C(0, 1, 1, 1);
        result = 1;
    }
    return result;
}

void ControlRevival::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

void ControlRevival::VFunc14() {
    mOwner->mModel.mMotionBuffers[mOwner->mUnk524].mTranslation.Set(0.0f, 0.0f, 0.0f);
}

int ControlRevivalSkelton::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) <= 0.0f) {
        mOwner->mColliCapsule.SetFlags(1);
        mOwner->fn_8015495C(0, 1, 1, 1);
        result = 1;
    }
    return result;
}

boost::function<void()> ControlRevivalSkelton::VFunc02() const {
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

void ControlRevivalSkelton::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

int ControlFallDead::fn_801AF81C() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (mUnk08 == 2 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

int ControlDamageLastOne::fn_801B0260() {
    atn::Model& model = mOwner->mModel;
    switch (mUnk20) {
    case 10:
    case 12: {
        int result = 0;
        if (model.mMotionSets[0].mMotionNo == 0x30 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            result = 1;
        }
        return result;
    }
    }
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlKnockdown::~ControlKnockdown() {}

ControlFallDead::~ControlFallDead() {}

ControlGuarded::~ControlGuarded() {}

ControlDamageLastOne::~ControlDamageLastOne() {}

}  // namespace chr
