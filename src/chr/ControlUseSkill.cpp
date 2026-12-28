#include "chr/ControlUseSkill.h"

#include "ApplySkill.h"
#include "BattleTask.h"
#include "GameTask.h"
#include "atn/MatrixUtil.h"
#include "db/Skill.h"

namespace chr {

ControlUseSkill::ControlUseSkill(CharaTask* owner, const db::Skill* skill, CharaTask* target, int motionNo,
                                 const char* node, float frame)
    : ControlBase(owner), mUnk08(skill), mUnk10(motionNo), mUnk14(frame), mUnk18(0) {
    owner->mUnk560 = 0x25;
    atn::Model& model = mOwner->mModel;
    if (mUnk10 < 0) {
        mUnk10 = 0x6A;
    }
    if (mUnk14 < 0.0f) {
        mUnk14 = 24.0f;
    }
    if (node != 0) {
        mUnk18 = model.GetNodeMatrix(node);
    }
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, mUnk10, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (skill != 0 && skill->mUnk02 == 4) {
        mUnk0C = mOwner;
    } else {
        mUnk0C = target;
    }
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
}

int ControlUseSkill::VFunc01() {
    atn::Vector3 rotation;
    atn::Model& model = mOwner->mModel;
    int result = 0;
    atn::Vector3 direction(mUnk0C->GetPosition() - mOwner->GetPosition());
    if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
        rotation = atn::fn_80011034(direction.GetNormalize());
    } else {
        rotation = mOwner->mRotation;
    }
    float frame = model.GetMotionFrame(0);
    if (atn::fn_80011220(frame - mUnk14) < FLT_EPSILON) {
        const db::Skill* skill = mUnk08;
        if (skill != 0) {
            if (skill->mUnk02 == 2 || skill->mUnk02 == 6 || skill->mUnk02 == 1) {
                atn::Vector3 start(mOwner->mPosition + atn::Vector3(0.0f, 10.0f, 0.0f));
                if (mUnk18 != 0) {
                    start = atn::GetTranslation(*mUnk18);
                }
                atn::Vector3 dir(direction);
                if (!(atn::fn_80011220(dir.GetSquareLength()) < FLT_EPSILON)) {
                    dir.fn_800F7FF0();
                }
                BattleTask::instance_->Throw(mOwner, skill, start, dir, 0, 0, 0, 0.0f, 1.0f);
            } else if (skill->mType == 0) {
                BattleTask::instance_->Attack(0, 0, mOwner, skill, BattleTask::instance_->GetHitId(), 0.0f, 30, -1);
            } else if ((skill->mUnkAC & 0x100000) == 0x100000) {
                Battle::ApplyResult damage;
                Battle::ApplySkillChara(&damage, skill, mOwner, mOwner, 0, Battle::gNullFactor, 0, 0);
            } else {
                BattleTask* battle = BattleTask::instance_;
                battle->fn_800FB4B0(mOwner, skill, battle->GetHitId(), mOwner->mPosition, 0, 30, -1, 1);
            }
            if (GameTask::instance_ != 0 && GameTask::instance_->IsBattle()) {
                if (skill->mId == mOwner->mStatus.mUnk2CC[3].mUnk00[0]) {
                    if (mOwner->mType == 2) {
                        BattleTask::instance_->fn_801092C8(12, mOwner, skill->mId, 0);
                    } else {
                        BattleTask::instance_->fn_801092C8(13, mOwner, skill->mId, 0);
                    }
                }
            }
            if ((skill->mUnkAC & 0x40000) == 0x40000) {
                mOwner->mStatus.mUnk228 = 0.0f;
            } else if (mOwner->mType == 0) {
                mOwner->mStatus.mUnk08 = 0.0f;
            }
        }
    } else if (frame >= model.GetMotionEndFrame(0)) {
        CharaTask* owner = mOwner;
        if (owner->mAIData.mUnkDC != 0 && (owner->IsUnkG() || owner->IsUnkL())) {
            owner->mAIData.mUnkE0_4000 = 1;
        }
        result = 1;
    }
    mOwner->ControlActionSub(0.0f, rotation, 1.0f, 0);
    return result;
}

}  // namespace chr
