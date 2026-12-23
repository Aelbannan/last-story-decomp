#include "Arms.h"

#include <stdio.h>
#include <string.h>

#include "BattleTask.h"
#include "CharaTask.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "ReplayBuffer.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Item.h"
#include "db/Skill.h"

extern "C" {
extern const atn::Matrix3x4 lbl_807C7060;  // identity
}

Arms::Arms(int category, int number, int c, CharaTask* owner, int e)
    : mCategory(category), mNumber(number), mUnk00C(c), mModel(0x505), mParentMtx(0), mRotation(0.0f, 0.0f, 0.0f),
      mScale(1.0f, 1.0f, 1.0f), mOwner(owner), mShotNodeNo(-1), mState(3), mUnk288(-1), mUnk28C(0), mEfpPlaying(0),
      mEffect(0) {
    mMtx.SetIdentity();
    mParam = fn_80206B14(mCategory, mNumber);
    mEffect = fn_802072AC(mCategory, mNumber);
    const char* model = mParam->mUnk8C.c_str();
    if ((int)strlen(model) != 0) {
        std::string name = atn::FileGetNameWithoutExtension(model);
        char path[256];
        sprintf(path, "/database/equipment/%s.chr", name.c_str());
        mFile.VFunc01(path);
        mState = 0;
    }
    for (int i = 0; i < 3; i++) {
        mSkills[i] = db::GetSkill(mParam->mUnkAC[i]);
    }
}

Arms::~Arms() {
    fn_80044E0C(0);
}

int Arms::VFunc01() {
    switch (mState) {
    case 0:
        if (mFile.IsLoading()) {
            return 1;
        }
        mState = 1;
        // fall through
    case 1:
        fn_8004439C();
        mFile.Release();
        mState = 2;
        // fall through
    case 2:
        if (mModel.IsLoading()) {
            return 1;
        }
        if (mEfp && mEfp->IsLoading()) {
            return 1;
        }
        mShotNodeNo = mModel.GetNodeNoByName("shot", 0);
        mState = 3;
        break;
    }
    return 0;
}

void Arms::fn_8004439C() {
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
            if (strcmp(material, "") == 0) {
                mModel.fn_80092F1C(name, 0, atn::atof(csv.GetNextCell()));
            } else {
                mModel.fn_80092F1C(name, material, atn::atof(csv.GetNextCell()));
            }
        } else if (strcmp(cell, "ROTATION") == 0) {
            mRotation.x = atn::atof(csv.GetNextCell());
            mRotation.y = atn::atof(csv.GetNextCell());
            mRotation.z = atn::atof(csv.GetNextCell());
            mRotation.Set((float)M_PI / 180.0f * mRotation.x, (float)M_PI / 180.0f * mRotation.y,
                          (float)M_PI / 180.0f * mRotation.z);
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
        sprintf(path, "%s.efp", mEffect->mName.c_str());
        mEfp->LoadRequest(path);
    }
}

// Rotation around z, then x, then y.
static inline atn::Matrix3x4 RotationMatrix(const atn::Vector3& rotation) {
    atn::Matrix3x4 result;
    result.SetIdentity();
    if (0.0f != rotation.y) {
        result = result * atn::RotMatrix('y', rotation.y);
    }
    if (0.0f != rotation.x) {
        result = result * atn::RotMatrix('x', rotation.x);
    }
    if (0.0f != rotation.z) {
        result = result * atn::RotMatrix('z', rotation.z);
    }
    return result;
}

static inline const atn::Matrix3x4* GetNodeMatrix(const atn::ModelBase& model, int nodeNo) {
    return nodeNo < 0 ? 0 : &model.mUnk008.mNodeMtx[nodeNo];
}

void Arms::VFunc02() {
    if (mState != 3) {
        VFunc01();
        return;
    }
    atn::Matrix3x4 matrix = mParentMtx != 0 ? *mParentMtx : lbl_807C7060;
    matrix = matrix * mMtx;
    matrix = matrix * RotationMatrix(mRotation);
    matrix = matrix * atn::ScaleMatrix(mScale);
    mModel.fn_80316E38(matrix);
    if (mModel.mLod[0].mChunk != 0) {
        mModel.fn_800902C0(0, atn::Model::MotionCallback());
    }
}

void Arms::VFunc03() {
    if (mState == 3 && mModel.mLod[0].mChunk != 0) {
        mModel.DrawRegister();
    }
}

atn::Vector3 Arms::fn_80044BD4() const {
    if (mShotNodeNo >= 0) {
        return GetNodeMatrix(mModel, mShotNodeNo)->GetTranslation();
    }
    return mModel.mUnk008.mMtx.GetTranslation();
}

const db::Skill* Arms::fn_80044C30(int index) const {
    return index < 0 ? 0 : mSkills[index];
}

int Arms::fn_80044C50(const CharaTask* chara) const {
    int result = 0;
    if (mEffect != 0) {
        db::wp::SP sp;
        sp.mUnk08 = mEffect->mUnk08;
        sp.mUnk0C = mEffect->mUnk0C;
        if (fn_80045510(sp, chara)) {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}

void Arms::fn_80044CCC() {
    if (mEfp && !mEfpPlaying && atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->mDirector.mUnk6C = 2;
        // The key is only compared; here it is the model, although the declaration says atn::Task.
        atn::eff::nbEffGroup((const atn::Task*)&mModel, 0);
        atn::EffectManager::instance_->PlayEfp(*mEfp, &mModel, 1.0f);
        atn::EffectManager::instance_->mDirector.mUnk6C = 0;
        mEfpPlaying = 1;
    }
}

void Arms::fn_80044E0C(unsigned int a) {
    if (mEfpPlaying && atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->mDirector.mUnk6C = 2;
        atn::EffectManager::instance_->GroupClear(&mModel, 0, a);
        atn::EffectManager::instance_->mDirector.mUnk6C = 0;
        mEfpPlaying = 0;
        if (GameTask::instance_ != 0 && GameTask::instance_->mReplayBuffer != 0) {
            GameTask::instance_->mReplayBuffer->fn_80570A78(*mEfp);
        }
    }
}

int Arms::fn_80044E98(int index, int a, const atn::Vector3& b, unsigned int flags, const CharaTask* attacker,
                      const CharaTask* target, const db::Skill* skill) const {
    if (mParam == 0) {
        return 0;
    }
    if (index < 0 || 2 <= index) {
        return 0;
    }
    if (target != 0 && (target->mUnk12A5_40 == 1 || (target->mStatus.mUnk18 & 1))) {
        if (mParam->mUnkC4[index].mUnk00 == 0x10) {
            return 0;
        }
    }
    return fn_80044FBC(mParam->mUnkC4[index], a, b, flags, attacker, target, skill) != 0;
}

int Arms::fn_80044F54(int index, const CharaTask* chara) const {
    if (mParam == 0) {
        return 0;
    }
    if (index < 0 || 2 <= index) {
        return 0;
    }
    return fn_80045510(mParam->mUnkC4[index], chara) != 0;
}

int fn_80044FBC(const db::wp::SP& sp, int a, const atn::Vector3& b, unsigned int flags, const CharaTask* attacker,
                const CharaTask* target, const db::Skill* skill) {
    if (attacker == 0 || target == 0) {
        return 0;
    }
    bool special = BattleTask::instance_ != 0 ? BattleTask::instance_->fn_8010D770(skill) : false;
    int mode = attacker->mCtrlMode;
    int subMode = attacker->mUnk560;
    switch (sp.mUnk08) {
    case 2:
        if ((attacker->fn_8014FCC4() && (a == 0 || special)) || (attacker->fn_8014FCE8() && (a == 1 || a == 2))) {
            return 1;
        }
        if (mode == 6 && (subMode == 11 || (subMode >= 75 && subMode <= 81))) {
            return 1;
        }
        if (skill != 0 && skill->mId == 1216) {
            return 1;
        }
        break;
    case 3:
        if (!attacker->fn_8014FCE8() && a == 2 &&
            !(mode == 6 && ((subMode >= 75 && subMode <= 81) || subMode == 11)) &&
            !(skill != 0 && skill->mId == 1216)) {
            return 1;
        }
        break;
    case 4:
        if (sp.mUnk0C > 0 && sp.mUnk0C == target->mParam->mUnk120) {
            return 1;
        }
        break;
    case 5: {
        db::wp::SP hit;
        db::wp::SP guard;
        hit.mUnk08 = 3;
        guard.mUnk08 = 23;
        if (fn_80044FBC(hit, a, b, flags, attacker, target, skill)) {
            break;
        }
        if (fn_80044FBC(guard, a, b, flags, attacker, target, skill)) {
            break;
        }
        if (sp.mUnk0C > 0 && sp.mUnk0C == target->mParam->mUnk122) {
            return 1;
        }
        if ((sp.mUnk0C == 2 && target->mParam->mUnk122 == 3) || (sp.mUnk0C == 3 && target->mParam->mUnk122 == 2)) {
            return 1;
        }
        break;
    }
    case 6: {
        db::wp::SP hit;
        db::wp::SP guard;
        hit.mUnk08 = 3;
        guard.mUnk08 = 23;
        if (fn_80044FBC(hit, a, b, flags, attacker, target, skill)) {
            break;
        }
        if (fn_80044FBC(guard, a, b, flags, attacker, target, skill)) {
            break;
        }
        if (sp.mUnk0C > 0) {
            if (sp.mUnk0C == target->mParam->mUnk121) {
                return 1;
            }
            if (sp.mUnk0C == 6 && target->mParam->mUnk121 == 8) {
                return 1;
            }
        }
        break;
    }
    case 7:
        switch (sp.mUnk0C) {
        case 1:
            if (target->mCtrlMode == 6 && target->mUnk560 == 29) {
                return 1;
            }
            break;
        case 2:
            if (target->mUnk12A7_20) {
                return 1;
            }
            break;
        }
        break;
    case 8:
        if (target->mUnkFE4 > 0) {
            const CharaTask* previous = target->mUnkFDC;
            if (previous != attacker) {
                if (sp.mUnk0C == 0) {
                    return 1;
                }
                if (previous != 0 && previous->fn_8014FCC4() &&
                    sp.mUnk0C == previous->mUnk648->mParam->mNumber - 300) {
                    return 1;
                }
            }
        }
        break;
    case 11:
        if (mode == 6 && (subMode == 6 || subMode == 7)) {
            return 1;
        }
        break;
    case 12:
        if (mode == 6 && subMode == 10) {
            return 1;
        }
        break;
    case 14:
        if (target->mParam->mUnk123 == 1) {
            return 1;
        }
        break;
    case 15:
        switch (sp.mUnk0C) {
        case 1:
            if ((target->mStatus.mUnk0C & 1) == 1) {
                return 1;
            }
            break;
        case 2:
            if ((target->mStatus.mUnk0C & 0x40) == 0x40) {
                return 1;
            }
            break;
        }
        break;
    case 16:
        if ((flags & 0x10) == 0x10) {
            return 1;
        }
        break;
    case 17:
        if ((flags & 0x80000000) == 0x80000000) {
            return 1;
        }
        break;
    case 19:
        return 1;
    case 20:
        if (sp.mUnk0C == target->fn_80179A34()) {
            return 1;
        }
        break;
    case 21:
        if (mode == 6 && subMode == 11) {
            return 1;
        }
        break;
    case 23:
        if (skill != 0 && ((skill->mId >= 506 && skill->mId <= 508) || (skill->mId >= 516 && skill->mId <= 518))) {
            return 1;
        }
        break;
    case 24:
        if (mode == 6 && subMode == 14 && attacker->mModel.mMotionSets[0].mMotionNo == 349) {
            return 1;
        }
        break;
    case 26:
        return 1;
    }
    return 0;
}

int fn_80045510(const db::wp::SP& sp, const CharaTask* chara) {
    if (chara == 0) {
        return 0;
    }
    switch (sp.mUnk08) {
    case 1:
        return 1;
    case 9:
        if (chara->mUnk12A7_20) {
            return 1;
        }
        break;
    case 10:
        if (chara->mStatus.mUnk228 >= 1.0f || chara->mStatus.mUnk2F4 > 0.0f) {
            return 1;
        }
        break;
    case 11:
        if (chara->mCtrlMode == 6 && chara->mUnk560 == 6) {
            return 1;
        }
        break;
    case 12:
        if (chara->mCtrlMode == 6 && chara->mUnk560 == 10) {
            return 1;
        }
        break;
    case 18:
        if (chara->mUnk12A4_10) {
            return 1;
        }
        break;
    case 21:
        if (chara->mCtrlMode == 6 && chara->mUnk560 == 11) {
            return 1;
        }
        break;
    case 22:
        if (GameTask::instance_ == 0 || GameTask::instance_->fn_80375184()) {
            return 1;
        }
        break;
    case 25:
        for (unsigned int i = 0; i < chara->mBufferedSkills.size(); i++) {
            const db::SkillBase* skill = chara->mBufferedSkills[i].GetSkillBase();
            if (skill != 0 && skill->mUnk98[1] >= 50) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

const db::wp::SP* Arms::fn_80045694(int condition, int conditionArg, int kind, int kindArg) const {
    const db::wp::SP* result = 0;
    if (condition >= 0) {
        result = 0;
        bool found = false;
        for (int i = 0; i < 2; i++) {
            const db::wp::SP* sp = &mParam->mUnkC4[i];
            if (sp->mUnk08 == condition && (conditionArg < 0 || sp->mUnk0C == conditionArg)) {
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
            const db::wp::SP* sp = &mParam->mUnkC4[i];
            if (sp->mUnk00 == kind && (kindArg < 0 || sp->mUnk04 == kindArg)) {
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
