#include "chr/ControlDamage.h"

#include <boost/bind.hpp>

#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "MP/Manager2.h"
#include "atn/ColliBase.h"
#include "atn/Color.h"
#include "atn/File.h"
#include "atn/IRender.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/Scene.h"
#include "chr/ControlExtern.h"
#include "chr/FunctionPair.h"
#include "gmk/ScriptParam.h"
#include "revolution/mtx.h"

namespace chr {

static const char* const sHitSeNames[] = {"SE_BTCOM_016", "SE_BTCOM_017", "SE_BTCOM_018", 0};

// Motion numbers and values of CharaTask::mUnk560 that depend on a condition, names descriptive.
enum { MOTION_DAMAGE_A = 0x33, MOTION_DAMAGE_B = 0x34, MOTION_GUARDED_A = 0x1DD, MOTION_GUARDED_B = 0x1DE };
enum { ACTION_GUARDED = 0x15, ACTION_DAMAGE = 0x16 };

static inline const atn::Scene* GetModelScene(const atn::ModelBase& model) {
    const atn::Scene* scene = model.mScene;
    if (scene == 0) {
        scene = atn::RenderManager::instance_->mScene;
    }
    return scene;
}

ControlDamage::ControlDamage(CharaTask* owner, const atn::Vector3& direction, int motionNo) : ControlBase(owner) {
    mOwner->mUnk560 = 0x16;
    atn::Model& model = mOwner->mModel;
    atn::Vector3 normal = direction.GetNormalize();
    atn::Vector3 velocity(direction);
    velocity.y *= 0.3f;
    mOwner->fn_80198514(velocity);
    int fromBehind = 0;
    if (normal.fn_801A03E8(mOwner->fn_8014052C()) > cosf((float)M_PI / 6.0f)) {
        mUnk08 = atn::fn_80011034(normal);
        fromBehind = 1;
    } else {
        mUnk08 = atn::fn_80011034(-normal);
    }
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    if (fromBehind) {
        motionNo = 0x37;
    } else if (motionNo == -1) {
        if (direction.GetSquareLength() > 25.0f) {
            motionNo = 0x36;
        } else {
            motionNo = rand() % 2 == 0 ? MOTION_DAMAGE_A : MOTION_DAMAGE_B;
        }
    } else if (direction.GetSquareLength() > 25.0f) {
        if (motionNo == 0x33) {
            motionNo = 0x36;
        } else if (motionNo == 0x34) {
            motionNo = 0x36;
        }
    }
    if (model.GetMotion(motionNo) == 0) {
        motionNo = 0x33;
    }
    model.SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (lbl_8087F610 != 0) {
        model.SetMotionSpeed(0, 1.2f);
    }
    mUnk14 = 2.0f * model.GetMotionEndFrame(0);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 6, 0, 1.0f, 10.0f);
    }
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

ControlGuard::ControlGuard(CharaTask* owner, const atn::Vector3& direction, CharaTask* attacker, float b)
    : ControlBase(owner), mUnk14(attacker) {
    mOwner->mUnk560 = 0x14;
    atn::Model& model = mOwner->mModel;
    atn::Vector3 velocity = direction * b;
    velocity.y *= 0.0f;
    mOwner->fn_80198514(velocity);
    mOwner->fn_801446F0();
    if (direction.GetSquareLength() > 0.0001f) {
        mUnk08 = atn::fn_80011034((-direction).GetNormalize());
    } else {
        mUnk08 = mOwner->mRotation;
    }
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotion(0, mOwner->mUnk484[26], 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk18 = 2.0f * model.GetMotionEndFrame(0);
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

ControlAvoid::ControlAvoid(CharaTask* owner, const atn::Vector3& direction) : ControlBase(owner) {
    mOwner->mUnk560 = 0x40;
    atn::Model& model = mOwner->mModel;
    mOwner->fn_801446F0();
    if (direction.GetSquareLength() > 0.0001f) {
        mUnk08 = atn::fn_80011034((-direction).GetNormalize());
    } else {
        mUnk08 = mOwner->fn_8014052C();
    }
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0xC, 0, 1.0f, 10.0f);
    }
}

int ControlAvoid::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) {
        result = 1;
    }
    mOwner->fn_8013CB68(0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

ControlKnockdown::ControlKnockdown(CharaTask* owner, const atn::Vector3& direction, int motionNo, int b)
    : ControlBase(owner), mUnk14(0), mUnk18(0), mUnk1C(999999.0f), mUnk20(b), mUnk38(1), mUnk3C(1) {
    int fromUnk72 = 0;
    if (owner->mUnk560 == 0x72) {
        fromUnk72 = 1;
    }
    owner->mUnk560 = 0x17;
    atn::Model& model = mOwner->mModel;
    atn::Vector3 velocity(direction);
    velocity.y *= 0.3f;
    mOwner->fn_80198514(velocity);
    mUnk08 = atn::fn_80011034((-velocity).GetNormalize());
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    if (motionNo >= 0 && model.GetMotion(motionNo) == 0) {
        motionNo = -1;
    }
    if (motionNo < 0) {
        int no = rand() % 3;
        if (fromUnk72) {
            model.SetMotion(0, 0x30, 0.0f, 0, 0, 0.1f, 1);
        } else if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
            if (model.GetMotion(0x2E + no) != 0) {
                model.SetMotion(0, 0x2E + no, 0.0f, 0, 0, 0.1f, 1);
            } else {
                model.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
            }
        } else {
            if (model.GetMotion(0x39 + no) != 0) {  // the motion that is played is one before it
                model.SetMotion(0, 0x38 + no, 0.0f, 0, 0, 0.1f, 1);
            } else {
                model.SetMotion(0, 0x38, 0.0f, 0, 0, 0.1f, 1);
            }
        }
    } else {
        model.SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
        mUnk38 = 0;
    }
    if (mOwner->mCharaId == 200205) {
        model.SetMotionSpeed(0, 3.0f);
    } else {
        model.SetMotionSpeed(0, 1.0f);
    }
    if (model.mMotionSets[0].mMotionNo == 0x3A || model.mMotionSets[0].mMotionNo == 0x30) {
        mOwner->fn_80176DFC(1, 0, 0);
    }
    const atn::Motion* motion = model.GetMotion(model.mMotionSets[0].mMotionNo);
    if (motion != 0) {
        std::string name = atn::FileGetLeaf(motion->GetName());
        if (name == "na000_dma03a_00.motion") {
            mUnk1C = 20.0f;
        } else if (name == "na000_dma03a_01.motion") {
            mUnk1C = 40.0f;
        } else if (name == "na000_dma03a_03.motion") {
            mUnk1C = 35.0f;
        }
    }
    if (GameVoice::instance_ != 0 && !mOwner->mUnk12A7_04) {
        if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
            GameVoice::instance_->fn_803EA77C(owner, 0xA, 0, 1.0f, 10.0f);
            if (mOwner->mType == 0 && GameTask::instance_ != 0 && !GameTask::instance_->GetGlobalFlag(0xB6)) {
                GameTask::instance_->SetGlobalFlag(0xB6, 1, 0);
            }
        } else if (rand() % 2 == 0) {
            GameVoice::instance_->fn_803EA77C(owner, 8, 0, 1.0f, 10.0f);
        }
    }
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
            start.y += mOwner->mUnk614.mRadius;
            atn::Vector3 end(0.0f, 0.0f, 2.0f + mOwner->mUnk614.mRadius);
            atn::Matrix3x4 matrix;
            PSMTXRotRad(matrix.m, 'y', 3.1415927f + mUnk08.y);
            PSMTXMultVec(matrix.m, (const Vec*)&end, (Vec*)&end);
            end += start;
            atn::ColliEntry entry;
            atn::ColliList* list = lbl_8087EE98;
            if (list->fn_8004ED34(&entry, start, end, mOwner->fn_80179D44() | 0x80000000, 0, 0)) {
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
                        atn::SE::Play(sHitSeNames[1], owner->GetPosition(), 1.0f, 0, -1);
                    } else {
                        atn::SE::Play(sHitSeNames[2], owner->GetPosition(), 1.0f, 0, -1);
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
            if (list->fn_8004ED34(0, start, end, mOwner->fn_80179D44() | 0x80000000, 0, 0)) {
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
            if (list->fn_8004ED34(&entry, start, end, mOwner->fn_80179D44() | 0x80000000, 0, 0) &&
                entry.mTransform != 0) {
                int attrId = entry.mTransform->mField00;
                if ((attrId >= 20 && attrId <= 21) || (attrId >= 28 && attrId <= 29)) {
                    atn::Vector3 position(entry.mPosition);
                    if (GetModelScene(mOwner->mModel) != 0) {
                        position.y = -GetModelScene(mOwner->mModel)->mUnk154.mDistance *
                                         GetModelScene(mOwner->mModel)->mUnk154.mNormal.y + 0.01f;
                    }
                    BattleTask::instance_->fn_801070C8(0x7D7, 0, 0, 0, entry.mPosition, mOwner->mRotation, 1.0f,
                                                       atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                    BattleTask::instance_->fn_80107208(0x7D7, entry.mPosition, 1.0f);
                }
            }
        }
    }
    mOwner->fn_8013CB68(0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlKnockdown::fn_801AE41C() const {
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

ControlGetUp::ControlGetUp(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x1B;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    int motionNo = model.mMotionSets[0].mMotionNo;
    if (motionNo == 0x3D || motionNo == 0x1E0) {
        model.SetMotion(0, 0x3E, 0.0f, 0, 0, 0.1f, 1);
    } else if (motionNo == 0x3A || motionNo == 0x30 || motionNo == 0x171) {
        model.SetMotion(0, 0x3C, 1.0f, 0, 0, 0.1f, 1);
    } else {
        model.SetMotion(0, 0x3B, 0.0f, 0, 0, 0.1f, 1);
    }
    model.SetMotionSpeed(0, mOwner->IsPlayer() ? 1.3f : 1.0f);
    mOwner->fn_80198514(atn::Vector3(0.0f, 0.0f, 0.0f));
}

int ControlGetUp::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        result = 1;
        if (mOwner->mType == 0 && lbl_8087F610 != 0 && lbl_8087F610->mMode540 != 2) {
            lbl_8087F610->fn_804DA694();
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

boost::function<void()> ControlRevival::VFunc02() const {
    if (mOwner->mType != 0 && mOwner->mPrevCtrlMode != 7) {
        return FunctionPair(boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false),
                            boost::bind(&CharaTask::fn_8015ECC4, mOwner));
    }
    return boost::bind(&CharaTask::fn_8015ECC4, mOwner);
}

void ControlRevival::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

void ControlRevival::VFunc14() {
    mOwner->mModel.mMotionBuffers[mOwner->mUnk524].mTranslation.Set(0.0f, 0.0f, 0.0f);
}

ControlRevivalSkelton::ControlRevivalSkelton(CharaTask* owner, int time) : ControlBase(owner), mUnk08(time) {
    mOwner->mUnk560 = 0x1C;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotion(0, 0x14A, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionFrame(0, model.GetMotionEndFrame(0));
    model.SetMotionSpeed(0, -1.0f);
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

ControlFallDead::ControlFallDead(CharaTask* owner, const atn::Vector3& a) : ControlBase(owner) {
    mOwner->mUnk560 = 0x3B;
    atn::Model& model = mOwner->mModel;
    mUnk0C = 45;
    mUnk10.Set(0.0f, 0.0f, 1.0f);
    mUnk10.fn_80011410(atn::RotMatrixY(a.y));
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    if (fabsf(atn::NormalizeAngle(a.y - mOwner->mRotation.y)) < (float)M_PI / 2.0f) {
        model.SetMotion(0, 0x1D3, 0.0f, 0, 0, 0.1f, 1);
        mOwner->mRotation = a;
    } else {
        model.SetMotion(0, 0x1D4, 0.0f, 0, 0, 0.1f, 1);
        atn::Vector3 rotation(a);
        rotation.y = atn::NormalizeAngle((float)M_PI + rotation.y);
        mOwner->SetRotation(rotation);
    }
    model.SetMotionSpeed(0, 1.0f);
    mUnk08 = 0;
    mUnk1C = mOwner->mColliCapsule.GetEnd();
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0xA, 0xF, 1.0f, 10.0f);
    }
}

int ControlFallDead::VFunc01() {
    int landed = 0;
    atn::Model& model = mOwner->mModel;
    if (mUnk08 != 2) {
        atn::Vector3 start(mOwner->mColliCapsule.GetEnd());
        atn::Vector3 end(start);
        end.y -= mOwner->mColliCapsule.mShape.mRadius;
        end.y += mOwner->mUnk574.y;
        atn::ColliEntry entry;
        atn::ColliList* list = lbl_8087EE98;
        if (list->fn_8004ED34(&entry, start, end, mOwner->fn_80179D44() | 0x80000000, 0, 0) &&
            (mOwner->mUnk54C & 0x400) == 0x400 && entry.mTransform != 0 && entry.mTransform->mField00 == 0x1A) {
            mOwner->fn_8015495C(0, 1, 1, 1);
            return 1;
        }
    }
    if (mUnk08 == 0) {
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 1.0f) {
            model.SetMotionSpeed(0, 0.0f);
            atn::Vector3 velocity(mOwner->GetUnk574());
            velocity.y = mOwner->mColliCapsule.GetEnd().y - mUnk1C.y;
            mOwner->SetUnk574(velocity);
            mUnk08 = 1;
        }
        atn::Vector3 position(mOwner->mPosition);
        position += mUnk10 * 0.2f;
        position.y += -34.0f / model.GetMotionEndFrame(0);
        mOwner->SetPosition(position);
    } else if (mUnk08 == 1) {
        mUnk0C--;
        if (landed || mUnk0C <= 0) {
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_800FDE60(0, mOwner, atn::Vector3(0.0f, -1.0f, 0.0f));
            }
            model.SetMotion(0, 0x1D6, 0.0f, 0, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
            mUnk08 = 2;
        } else {
            atn::Vector3 position(mOwner->GetPosition());
            position.y += mOwner->mUnk574.y;
            mOwner->SetPosition(position);
        }
    } else {
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            return 1;
        }
        mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 1);
    }
    if (mUnk08 != 2) {
        atn::Vector3 from(mUnk1C);
        atn::Vector3 to(mOwner->mColliCapsule.GetEnd());
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_8010A308(from, to, mOwner->mUnk5B0);
        }
    }
    mUnk1C = mOwner->mColliCapsule.GetEnd();
    return 0;
}

int ControlFallDead::fn_801AF81C() const {
    int result = 0;
    const atn::Model& model = mOwner->mModel;
    if (mUnk08 == 2 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

ControlGuarded::ControlGuarded(CharaTask* owner, int a) : ControlBase(owner), mUnk08(a) {
    owner->mUnk560 = a ? ACTION_DAMAGE : ACTION_GUARDED;
    atn::Model& model = mOwner->mModel;
    mOwner->fn_801446F0();
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotion(0, a ? MOTION_GUARDED_A : MOTION_GUARDED_B, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (mOwner->mType != 2) {
        atn::SE::Play(sHitSeNames[0], mOwner->mPosition, 1.0f, 0, -1);
    }
}

int ControlGuarded::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    if (mUnk08 == 0 && model.GetMotionFrame(0) < 25.0f) {
        atn::Vector3 back = -mOwner->fn_8014052C();
        mOwner->fn_80198514(back * 0.33f);
    }
    mOwner->fn_8013CB68(0.0f, mOwner->mRotation, mOwner->mMoveSpeed, 0);
    return result;
}

ControlDamageLastOne::ControlDamageLastOne(CharaTask* owner, const atn::Vector3& direction, int type)
    : ControlBase(owner), mUnk20(type) {
    mOwner->mUnk560 = 0x8E;
    atn::Model& model = mOwner->mModel;
    atn::Vector3 normal = direction.GetNormalize();
    atn::Vector3 velocity(direction);
    velocity.y *= 0.3f;
    mOwner->fn_80198514(velocity);
    mUnk14 = atn::fn_80011034(-normal);
    mOwner->fn_8016DA4C();
    if (mOwner->mUnk12A4_10 && GameTask::instance_ != 0) {
        GameTask::instance_->fn_803750E4(0xB5);
    }
    mOwner->fn_80164DCC(1);
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    if (mOwner->GetUnk12A7_20()) {
        mOwner->SetUnk12A7_20(0);
    }
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    switch (mUnk20) {
    case 9:
    case 10:
    case 12:
        model.SetMotion(0, 0x171, 0.0f, 0, 1, 0.1f, 1);
        break;
    case 11:
        model.SetMotion(0, 0x172, 0.0f, 0, 1, 0.1f, 1);
        mUnk08.Set(-10.0f, 0.0f, -25.0f);
        mUnk08.fn_80011410(atn::RotMatrixY(mUnk14.y));
        float scale = 0.04f;
        mUnk08 *= scale;
        break;
    }
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 6, 0, 1.0f, 10.0f);
    }
}

int ControlDamageLastOne::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (fn_801B0260()) {
        return 1;
    }
    switch (mUnk20) {
    case 10:
    case 12:
        if (model.mMotionSets[0].mMotionNo == 0x171) {
            model.SetMotionSpeed(0, 0.8f);
            if (model.GetMotionFrame(0) >= 12.0f) {
                model.SetMotion(0, 0x1DD, 0.0f, 0, 1, 0.1f, 1);
                model.SetMotionSpeed(0, 1.0f);
            }
        } else if (model.mMotionSets[0].mMotionNo == 0x1DD) {
            if (model.GetMotionFrame(0) >= 23.0f) {
                model.SetMotion(0, 0x30, 0.0f, 0, 1, 0.2f, 1);
                atn::Vector3 velocity = mOwner->fn_8014052C().fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
                velocity = -mOwner->fn_8014052C() * 6.0f - velocity * 2.0f;
                mOwner->fn_80198514(velocity);
            }
        }
        break;
    case 11:
        if (model.GetMotionFrame(0) > 30.0f && model.GetMotionFrame(0) < 54.0f) {
            mOwner->fn_80198514(mUnk08);
            mOwner->SetUnk574(atn::Vector3(0.0f, 0.0f, 0.0f));
        }
        break;
    }
    mOwner->fn_8013CB68(0.0f, mUnk14, mOwner->mMoveSpeed, 0);
    return 0;
}

int ControlDamageLastOne::fn_801B0260() const {
    atn::Model& model = mOwner->mModel;
    if (mUnk20 == 10 || mUnk20 == 12) {
        int result = 0;
        if (model.mMotionSets[0].mMotionNo == 0x30 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            result = 1;
        }
        return result;
    }
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

boost::function<void()> ControlDamageLastOne::VFunc02() const {
    return boost::bind(&CharaTask::fn_8015ECC4, mOwner);
}

}  // namespace chr
