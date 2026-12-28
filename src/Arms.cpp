#include "Arms.h"

#include <stdio.h>
#include <string.h>

#include "BattleTask.h"
#include "CharaTask.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "ReplayBuffer.h"
#include "atn/MathConstant.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Item.h"
#include "db/Skill.h"

Arms::Arms(int category, int number, int c, CharaTask* owner, int unused)
    : mCategory(category), mNumber(number), mUnk00C(c), mModel(0x505), mParentMtx(0), mRotation(0.0f, 0.0f, 0.0f),
      mScale(1.0f, 1.0f, 1.0f), mOwner(owner), mShotNodeNo(-1), mState(STATE_READY), mUseNum(-1), mIsUseLimited(0),
      mEfpPlaying(0),
      mEffect(0) {
    mMtx.SetIdentity();
    mParam = GetArmsParam(mCategory, mNumber);
    mEffect = GetWeaponEffect(mCategory, mNumber);
    if (!mParam->mFileName.empty()) {
        std::string name = atn::FileGetNameWithoutExtension(mParam->mFileName.c_str());
        char path[256];
        sprintf(path, "/database/equipment/%s.chr", name.c_str());
        mFile.LoadRequest(path);
        mState = STATE_FILE;
    }
    for (int i = 0; i < 3; i++) {
        mSkills[i] = db::GetSkill(mParam->mSkillIds[i]);
    }
}

Arms::~Arms() {
    StopEfp(0);
}

int Arms::IsLoading() {
    switch (mState) {
    case STATE_FILE:
        if (mFile.IsLoading()) {
            return 1;
        }
        mState = STATE_PARSE;
        // fall through
    case STATE_PARSE:
        ReadChrFile();
        mFile.Release();
        mState = STATE_MODEL;
        // fall through
    case STATE_MODEL:
        if (mModel.IsLoading()) {
            return 1;
        }
        if (mEfp && mEfp.get()->IsLoading()) {
            return 1;
        }
        mShotNodeNo = mModel.GetNodeNoByName("shot", 0);
        mState = STATE_READY;
        break;
    }
    return 0;
}

void Arms::ReadChrFile() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    char name[256];
    char material[256];
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "MODEL") == 0) {
            strcpy(name, csv.GetNextCell());
            strcpy(material, csv.GetNextCell());
            if (strcmp(material, "") == 0) {
                mModel.LoadRequest(name, 0);
            } else {
                mModel.LoadRequest(name, material);
            }
        } else if (strcmp(cell, "MODEL_LOD") == 0) {
            strcpy(name, csv.GetNextCell());
            // BUG: material is not set yet when MODEL_LOD stands in front of MODEL.
            if (strcmp(material, "") == 0) {
                mModel.AddLod(name, 0, atn::atof(csv.GetNextCell()));
            } else {
                mModel.AddLod(name, material, atn::atof(csv.GetNextCell()));
            }
        } else if (strcmp(cell, "ROTATION") == 0) {
            mRotation.x = atn::atof(csv.GetNextCell());
            mRotation.y = atn::atof(csv.GetNextCell());
            mRotation.z = atn::atof(csv.GetNextCell());
            mRotation.x = atn::math::DegreeToRadian(mRotation.x);
            mRotation.y = atn::math::DegreeToRadian(mRotation.y);
            mRotation.z = atn::math::DegreeToRadian(mRotation.z);
        } else if (strcmp(cell, "SCALE") == 0) {
            mScale.x = atn::atof(csv.GetNextCell());
            mScale.y = atn::atof(csv.GetNextCell());
            mScale.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "EFP") == 0) {
            mEfp.reset(new (MEMORY_TAG_1, "", "", 0) atn::EfpFile);
            mEfp->LoadRequest(csv.GetNextCell());
        }
    } while (csv.NextLine());

    if (mEfp.get() == 0 && mEffect != 0) {
        mEfp.reset(new (MEMORY_TAG_1, "", "", 0) atn::EfpFile);
        char path[256];
        sprintf(path, "%s.efp\0", mEffect->mName.c_str());
        mEfp->LoadRequest(path);
    }
}

void Arms::UpdateMatrix() {
    if (mState != STATE_READY) {
        IsLoading();
        return;
    }
    atn::Matrix3x4 matrix = mParentMtx != 0 ? *mParentMtx : MTX34_IDENTITY;
    matrix = matrix * mMtx;
    matrix.RotateYXZ(mRotation);
    matrix.Scale(mScale);
    mModel.SetMatrix(matrix);
    if (mModel.mLod[0].mChunk != 0) {
        mModel.CalcMatrixStack(0, 0);
    }
}

void Arms::DrawRegister() {
    if (mState == STATE_READY && mModel.mLod[0].mChunk != 0) {
        mModel.DrawRegister();
    }
}

atn::Vector3 Arms::GetShotPosition() const {
    if (mShotNodeNo >= 0) {
        return mModel.GetNodeMatrix(mShotNodeNo)->GetTranslation();
    }
    return mModel.mPose.mMtx.GetTranslation();
}

const db::Skill* Arms::GetSkill(int index) const {
    return index < 0 ? 0 : mSkills[index];
}

int Arms::IsEffectActive(const CharaTask* chara) const {
    int result = 0;
    if (mEffect != 0) {
        db::wp::SP sp;
        sp.mCondition = mEffect->mCondition;
        sp.mArgument = mEffect->mArgument;
        if (CheckSPCharaCondition(sp, chara)) {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}

void Arms::PlayEfp() {
    if (mEfp && !mEfpPlaying && atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->mDirector.mKind = 2;
        // The key is only compared; here it is the model, although the declaration says atn::Task.
        atn::eff::nbEffGroup(&mModel, 0);
        atn::EffectManager::instance_->PlayEfp(*mEfp, &mModel, 1.0f);
        atn::EffectManager::instance_->mDirector.mKind = 0;
        mEfpPlaying = 1;
    }
}

void Arms::StopEfp(unsigned int stop) {
    if (mEfpPlaying && atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->mDirector.mKind = 2;
        atn::EffectManager::instance_->GroupClear(&mModel, 0, stop);
        atn::EffectManager::instance_->mDirector.mKind = 0;
        mEfpPlaying = 0;
        if (GameTask::instance_ != 0 && GameTask::instance_->mReplayBuffer != 0) {
            GameTask::instance_->mReplayBuffer->RemoveEffects(*mEfp);
        }
    }
}

int Arms::CheckSPHit(int index, int kind, const atn::Vector3& position, unsigned int flags, const CharaTask* attacker,
                     const CharaTask* target, const db::Skill* skill) const {
    if (mParam == 0) {
        return 0;
    }
    if (index < 0 || 2 <= index) {
        return 0;
    }
    if (target != 0 && (target->mBoss == 1 || (target->mStatus.mImmuneCondition & CharaStatus::COND_POISON))) {
        if (mParam->mSPs[index].mType == 0x10) {
            return 0;
        }
    }
    return CheckSPHitCondition(mParam->mSPs[index], kind, position, flags, attacker, target, skill) != 0;
}

int Arms::CheckSPChara(int index, const CharaTask* chara) const {
    if (mParam == 0) {
        return 0;
    }
    if (index < 0 || 2 <= index) {
        return 0;
    }
    return CheckSPCharaCondition(mParam->mSPs[index], chara) != 0;
}

int CheckSPHitCondition(const db::wp::SP& sp, int kind, const atn::Vector3& position, unsigned int flags,
                        const CharaTask* attacker, const CharaTask* target, const db::Skill* skill) {
    if (attacker == 0 || target == 0) {
        return 0;
    }
    bool special = BattleTask::Order() != 0 ? BattleTask::Order()->fn_8010D770(skill) : false;
    int mode = attacker->GetCtrlMode();
    int subMode = attacker->GetCtrlModeSub();
    switch (sp.mCondition) {
    case 2:
        if ((attacker->HasSwordArms() && (kind == 0 || special)) ||
            (attacker->HasCrossbow() && (kind == 1 || kind == 2))) {
            return 1;
        }
        if (mode == CharaTask::CONTROL_MODE_PROGRAM &&
            (subMode == CharaTask::CTRL_SUB_WALL_SLASH ||
             (subMode >= CharaTask::CTRL_SUB_THRUST && subMode <= CharaTask::CTRL_SUB_THRUST_FOR_GHOUL))) {
            return 1;
        }
        if (skill != 0 && skill->mId == 1216) {
            return 1;
        }
        break;
    case 3:
        if (!attacker->HasCrossbow() && kind == 2 &&
            !(mode == CharaTask::CONTROL_MODE_PROGRAM &&
              ((subMode >= CharaTask::CTRL_SUB_THRUST && subMode <= CharaTask::CTRL_SUB_THRUST_FOR_GHOUL) ||
               subMode == CharaTask::CTRL_SUB_WALL_SLASH)) &&
            !(skill != 0 && skill->mId == 1216)) {
            return 1;
        }
        break;
    case 4:
        if (sp.mArgument > 0 && sp.mArgument == target->GetParam()->mAttribute) {
            return 1;
        }
        break;
    case 5: {
        db::wp::SP hit;
        db::wp::SP guard;
        hit.mCondition = 3;
        guard.mCondition = 23;
        if (CheckSPHitCondition(hit, kind, position, flags, attacker, target, skill)) {
            break;
        }
        if (CheckSPHitCondition(guard, kind, position, flags, attacker, target, skill)) {
            break;
        }
        if (sp.mArgument > 0 && sp.mArgument == target->GetParam()->mJob) {
            return 1;
        }
        if ((sp.mArgument == 2 && target->GetParam()->mJob == CharaParam::JOB_HEAL) ||
            (sp.mArgument == 3 && target->GetParam()->mJob == CharaParam::JOB_MAGIC)) {
            return 1;
        }
        break;
    }
    case 6: {
        db::wp::SP hit;
        db::wp::SP guard;
        hit.mCondition = 3;
        guard.mCondition = 23;
        if (CheckSPHitCondition(hit, kind, position, flags, attacker, target, skill)) {
            break;
        }
        if (CheckSPHitCondition(guard, kind, position, flags, attacker, target, skill)) {
            break;
        }
        if (sp.mArgument > 0) {
            if (sp.mArgument == target->GetParam()->mRace) {
                return 1;
            }
            if (sp.mArgument == 6 && target->GetParam()->mRace == 8) {
                return 1;
            }
        }
        break;
    }
    case 7:
        switch (sp.mArgument) {
        case 1:
            if (target->GetCtrlMode() == CharaTask::CONTROL_MODE_PROGRAM &&
                target->GetCtrlModeSub() == CharaTask::CTRL_SUB_CHANT) {
                return 1;
            }
            break;
        case 2:
            if (target->mGuard) {
                return 1;
            }
            break;
        }
        break;
    case 8:
        if (target->mComboCount > 0) {
            const CharaTask* previous = target->mComboAttacker;
            if (previous != attacker) {
                if (sp.mArgument == 0) {
                    return 1;
                }
                if (previous != 0 && previous->HasSwordArms() &&
                    sp.mArgument == previous->mMainArms->mParam->mNumber - 300) {
                    return 1;
                }
            }
        }
        break;
    case 11:
        if (mode == CharaTask::CONTROL_MODE_PROGRAM &&
            (subMode == CharaTask::CTRL_SUB_DASH_ATTACK || subMode == CharaTask::CTRL_SUB_JUMP_ATTACK)) {
            return 1;
        }
        break;
    case 12:
        if (mode == CharaTask::CONTROL_MODE_PROGRAM && subMode == CharaTask::CTRL_SUB_GUARD_COUNTER) {
            return 1;
        }
        break;
    case 14:
        if (target->mParam->mSex == 1) {
            return 1;
        }
        break;
    case 15:
        switch (sp.mArgument) {
        case 1:
            if ((target->mStatus.mCondition & CharaStatus::COND_POISON) == CharaStatus::COND_POISON) {
                return 1;
            }
            break;
        case 2:
            if ((target->mStatus.mCondition & CharaStatus::COND_STONE) == CharaStatus::COND_STONE) {
                return 1;
            }
            break;
        }
        break;
    case 16:
        if ((flags & AttackInfo::FLAG_BACK) == AttackInfo::FLAG_BACK) {
            return 1;
        }
        break;
    case 17:
        if ((flags & AttackInfo::FLAG_HEAD_SHOT) == AttackInfo::FLAG_HEAD_SHOT) {
            return 1;
        }
        break;
    case 19:
        return 1;
    case 20:
        if (sp.mArgument == target->GetIdNameNumber()) {
            return 1;
        }
        break;
    case 21:
        if (mode == CharaTask::CONTROL_MODE_PROGRAM && subMode == CharaTask::CTRL_SUB_WALL_SLASH) {
            return 1;
        }
        break;
    case 23:
        if (skill != 0 && ((skill->mId >= 506 && skill->mId <= 508) || (skill->mId >= 516 && skill->mId <= 518))) {
            return 1;
        }
        break;
    case 24:
        if (mode == CharaTask::CONTROL_MODE_PROGRAM && subMode == CharaTask::CTRL_SUB_CHARGE_ATTACK &&
            attacker->mModel.mMotionSets[0].mMotionNo == 349) {
            return 1;
        }
        break;
    case 26:
        return 1;
    }
    return 0;
}

int CheckSPCharaCondition(const db::wp::SP& sp, const CharaTask* chara) {
    if (chara == 0) {
        return 0;
    }
    switch (sp.mCondition) {
    case 1:
        return 1;
    case 9:
        if (chara->mGuard) {
            return 1;
        }
        break;
    case 10:
        if (chara->mStatus.mTension >= 1.0f || chara->mStatus.HasTensionTime()) {
            return 1;
        }
        break;
    case 11:
        if (chara->mCtrlMode == CharaTask::CONTROL_MODE_PROGRAM &&
            chara->mCtrlModeSub == CharaTask::CTRL_SUB_DASH_ATTACK) {
            return 1;
        }
        break;
    case 12:
        if (chara->mCtrlMode == CharaTask::CONTROL_MODE_PROGRAM &&
            chara->mCtrlModeSub == CharaTask::CTRL_SUB_GUARD_COUNTER) {
            return 1;
        }
        break;
    case 18:
        if (chara->mAttractHate) {
            return 1;
        }
        break;
    case 21:
        if (chara->mCtrlMode == CharaTask::CONTROL_MODE_PROGRAM &&
            chara->mCtrlModeSub == CharaTask::CTRL_SUB_WALL_SLASH) {
            return 1;
        }
        break;
    case 22:
        if (GameTask::instance_ == 0 || GameTask::instance_->IsBattle()) {
            return 1;
        }
        break;
    case 25:
        for (unsigned int i = 0; i < chara->mBufferedSkills.size(); i++) {
            const CharaTask::BufferedSkill& buffered = chara->mBufferedSkills[i];
            const db::SkillBase* skill = buffered.mSkill;
            if (buffered.mSourceSkill != 0) {
                skill = buffered.mSourceSkill;
            }
            if (skill != 0 && skill->mParamRates[1] >= 50) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

const db::wp::SP* Arms::FindSP(int condition, int conditionArg, int kind, int kindArg) const {
    const db::wp::SP* result = 0;
    if (condition >= 0) {
        result = 0;
        bool found = false;
        for (int i = 0; i < 2; i++) {
            const db::wp::SP* sp = &mParam->mSPs[i];
            if (sp->mCondition == condition && (conditionArg < 0 || sp->mArgument == conditionArg)) {
                result = sp;
                found = true;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    if (kind >= 0) {
        result = 0;
        bool found = false;
        for (int i = 0; i < 2; i++) {
            const db::wp::SP* sp = &mParam->mSPs[i];
            if (sp->mType == kind && (kindArg < 0 || sp->mValue == kindArg)) {
                result = sp;
                found = true;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return result;
}

void Arms::VFunc04(const atn::Vector3& a, const atn::Vector3& b, int c, int skillId) {}
