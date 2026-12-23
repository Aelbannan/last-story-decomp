#include "BattleCharaTask.h"

#include "Arms.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MP/Manager2.h"
#include "atn/Csv.h"
#include "atn/StringUtil.h"
#include "chr/ControlBase.h"
#include "db/CharaParam.h"

#include <boost/tokenizer.hpp>
#include <stdlib.h>

extern "C" int fn_8021446C(int a);

// Covers 0x800E2AF8-0x800EF3EC. The functions that are not written yet are left out.

BattleCharaTask::BattleCharaTask(atn::Task* parent, int type, int charaId)
    : CharaTask(parent, type, charaId), mUnk1424(0), mUnk1428(0), mUnk142C(0), mUnk1430(0), mUnk1434(0),
      mUnk1438(0), mUnk143C(0), mUnk1440(0), mUnk1450(0), mUnk1454(1), mUnk1458(1.0f), mUnk145C(0), mUnk1460(0),
      mUnk1464(0), mUnk146C(0), mUnk149C(0.0f), mUnk14A0(0), mUnk14A4(0), mUnk14A8_80(0), mUnk14A8_40(0),
      mUnk14A8_20(0), mUnk14A8_08(0), mUnk14A8_04(1), mUnk14A8_02(0), mUnk14A8_01(0) {
    if (mParam != 0) {
        for (int i = 0; i < 4; i++) {
            EquipArms(mParam->mUnkD4[i], mParam->mUnkD8[i], i);
        }
        if (charaId == 100101 && GameTask::instance_ != 0 && GameTask::instance_->mSceneNo == 405000) {
            mUnk12A9_02 = 1;
            EquipArms(1, fn_8021446C(4), -1);
        }
    }
    mUnk148C = mColliCapsule.GetStart();
    mUnk1498 = mColliCapsule.GetRadius();
    if (lbl_8087F610 != 0) {
        bool none = true;
        for (unsigned int i = 0; i < mArms.size(); i++) {
            if (mArms[i]->mCategory == 1) {
                none = false;
            }
        }
        if (none) {
            if (mCharaId == 700023) {
                EquipArms(1, 118, -1);
            } else {
                EquipArms(1, 581, -1);
            }
            mUnk12A9_02 = 1;
        }
    }
    if (mCharaId == 700017 || mCharaId == 700018) {
        mUnk12AB_20 = 1;
    }
}

BattleCharaTask::~BattleCharaTask() {
    if (mUnk1438 != 0 && GimmickManager::instance_ != 0) {
        mUnk1438->DeleteTask();
    }
}

bool BattleCharaTask::Query() {
    bool result = true;
    if (IsLoading()) {
        result = false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        result = false;
    }
    if (result) {
        mUnk14A8_01 = mType == 2 && mUnk146C == 0;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
            if ((mUnk137C & 0x400) == 0x400 && lbl_8087F610 == 0) {
                mUnk1438->Slot24(10020, 1);
            } else if (mCharaId == 200404 && GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(283) > 0) {
                mUnk1438->Slot24(10055, 1);
            }
        }
        if (mCharaId == 100701 || mCharaId == 100801 || mCharaId == 201353) {
            SkillPack skill;
            skill.mUnk00[0] = 6021;
            mStatus.mUnk2CC[3] = skill;
            mStatus.mUnk2FC = 2.0f;
        }
        if (fn_80179AB4() == 1 && fn_80179A34() / 10000 == 305) {
            mUnk54C |= 4;
            for (unsigned int i = 0; i < mDamageSpheres.size(); i++) {
                mDamageSpheres[i].mUnk00 |= 8;
            }
        }
    }
    return result;
}

void BattleCharaTask::DamagedSub(AttackInfo& info) {
    if (mType == 0) {
        if ((mStatus.mUnk0C & 0x20) == 0x20) {
            fn_80164DCC(1);
            if (mCtrlMode != 6 || (mUnk560 != 23 && mUnk560 != 59 && mUnk560 != 142)) {
                fn_8015E7A0(info.mUnk28 * 5.0f, -1, 0);
            }
            SetDead();
        }
    } else {
        vfunc56(info);
    }
}

void BattleCharaTask::SetDead() {
    CharaTask::SetDead();
    if (!mUnk12A5_01) {
        mUnk1434 = 30;
    }
    if (GameTask::instance_ != 0) {
        GameTask::instance_->fn_80375184();
    }
    mNextAction.mUnk00 = 0;
}

void BattleCharaTask::AnalyzePointUserData(const char* data, const GameScene* scene) {
    CharaTask::AnalyzePointUserData(data, scene);

    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    std::string text(data);
    Tokenizer tokens(text, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "pick=", 5) == 0) {
            std::string option(it->c_str());
            atn::Csv csv(option.c_str() + 5, option.length());
            mAIData.mPick.mState = 2;
            mAIData.mPick.mDetectRadius = atn::atof(csv.GetNextCell());
            mAIData.mPick.mWarnRadius = atn::atof(csv.GetNextCell());
            mAIData.mPick.mWarpPointId = atoi(csv.GetNextCell());
            mAIData.mPick.mSafeAreaId = atoi(csv.GetNextCell());
            mAIData.mPick.mSightRadius = atn::atof(csv.GetNextCell());
            mAIData.mPick.mUnsafeAreaId = atoi(csv.GetNextCell());
            SetUnk14A8_04(0);
        } else if (strncmp(it->c_str(), "magicPointId=", 13) == 0) {
            std::string option(it->c_str());
            atn::Csv csv(option.c_str() + 13, option.length());
            mUnk1464 = scene->FindPoint(atoi(csv.GetNextCell()));
        } else if (strncmp(it->c_str(), "movePointType=", 14) == 0) {
            std::string option(it->c_str());
            atn::Csv csv(option.c_str() + 14, option.length());
            mPointMove.SetUnkA0(atoi(csv.GetNextCell()));
        }
    }
}

bool BattleCharaTask::vfunc55() {
    if (mCtrlMode == 6 && mControl && mControl->VFunc18()) {
        return true;
    }
    return false;
}

bool BattleCharaTask::GetMagicApplyPosRot(atn::Vector3& position, atn::Vector3& rotation) {
    if (mUnk1464 != 0) {
        position = mUnk1464->mPosition;
        rotation.Set(0.0f, mUnk1464->mRotationY, 0.0f);
        return true;
    }
    return false;
}
