#include "EnemyQuarkSecond.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <boost/tokenizer.hpp>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Bullet.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EnemyQuarkStand.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "HomingBullet.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "EquipItemData.h"
#include "atn/ColliBase.h"
#include "atn/ColliCapsule.h"
#include "atn/ColliSphere.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/Keyboard.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gmk/SparkCube.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Keeps the model above the ground by the height of a node.
void fn_80099E9C(atn::Model* model, const char* node, float offset, const char* name);
void fn_8023A108(atn::EffectManager* manager, const atn::EfpFile* key, int group, int num);
void fn_8023A254(atn::EffectManager* manager, const atn::EfpFile* key, int group, float speed);
}

static inline float RandF(float min, float max) {
    return min + (max - min) * (rand() / 32767.0f);
}

// Has the motion reached a frame.
inline bool EnemyQuarkSecond::IsMotionFrame(float frame) const {
    bool result = false;
    if (mModel.GetMotionFrame(0) >= frame) {
        result = true;
    }
    return result;
}

// Is the motion between two frames.
inline bool EnemyQuarkSecond::IsMotionFrame(float start, float end) const {
    bool result = false;
    if (mModel.GetMotionFrame(0) >= start && mModel.GetMotionFrame(0) < end) {
        result = true;
    }
    return result;
}

EnemyQuarkSecond::EnemyQuarkSecond(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14B4(0), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0),
      mUnk14C8(false), mSonicSkill(0), mMode(0), mUnk155C(0), mUnk1560(0), mUnk1564(0), mUnk1628(false),
      mUnk1644(false), mUnk1648(0.0f), mUnk165C(0), mUnk1660(0), mUnk1664(0), mDownCount(150), mStundUpDamageCount(10),
      mUnk16AC(0), mUnk16B0(false), mUnk16B1(false), mUnk16B2(false), mUnk16B3(true), mUnk16B4(false), mUnk16C8(0),
      mGatheringBurstCount(15), mUnk16D0(1200), mThird(0), mDebugDisp(0), mShockExpandSonicWave(8.0f),
      mUnk1768(300.0f), mAttakedInStick(10), mSwordDirectionLine(150.0f), mSwordThrowTime(30) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_enemy_quark_second.csv");
    Event::String userData(point->mUserData);
    boost::tokenizer<boost::char_separator<char> > tokens(userData, boost::char_separator<char>(";"));
    for (boost::tokenizer<boost::char_separator<char> >::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        }
    }
    Event::String fileName(path + name);
    mUnk16B8.VFunc01(fileName.c_str());
    mUnk15A4.LoadRequest("ef_bs072f.efp");
    mUnk15B0.LoadRequest("ef_bs054d.efp");
    mUnk15BC.LoadRequest("ef_bs054a.efp");
    mUnk15C8.LoadRequest("ef_bs054e_01.eff");
    mUnk162C.LoadRequest("ef_bs058a.efp");
    mUnk1638.LoadRequest("ef_bs058c.efp");
    mUnk1668.LoadRequest("ef_bs051b.eff");
    mUnk1610.LoadRequest("ef_bu040a.efp");
    mUnk161C.LoadRequest("ef_bu040h.efp");
    mUnk1674.LoadRequest("ef_bd008d.efp");
    mUnk1680.LoadRequest("ef_bu047b.efp");
    mUnk168C.LoadRequest("ef_bu047c.efp");
    mUnk1698.LoadRequest("ef_bs079b.efp");
    GameTask::GetInstance()->SetGlobalFlag(101, 1, 0);
    GameTask::GetInstance()->SetGlobalFlag(104, 1, 0);
    mColliCapsule.SetEnable(false);
    mUnk1598.Set(0.0f, 0.0f, 0.0f);
    mUnk12AA_08 = 1;
    mUnk12A4_01 = 0;
}

void EnemyQuarkSecond::fn_80338D14(std::vector<int>& table, atn::Csv& csv) {
    while (int value = atn::atoi(csv.GetNextCell())) {
        table.push_back(value);
    }
}

bool EnemyQuarkSecond::Query() {
    if (!IsLoading() && !mUnk15A4.IsLoading() && !mUnk15B0.IsLoading() && !mUnk15BC.IsLoading() &&
        !mUnk15C8.IsLoading() && !mUnk1638.IsLoading() && !mUnk162C.IsLoading() && !mUnk1668.IsLoading() &&
        !mUnk16B8.IsLoading() && !mUnk1610.IsLoading() && !mUnk161C.IsLoading() && !mUnk1674.IsLoading() &&
        !mUnk1680.IsLoading() && !mUnk168C.IsLoading() && !mUnk1698.IsLoading() && IsChildTaskAllQueried()) {
        fn_80344780();
        AddUnk54C(0x200);
        fn_80288E30(0.03f);
        fn_80099E9C(&mModel, "hips", 4.3f, "em211");
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10015;
        mStatus.mUnk18 |= 0x40C208;
        mStatus.mUnk18 |= 0x3880400;
        mBarrierHpMax = mStatus.mUnkE8.mUnk84 / 5;
        GameScene* scene = GameTask::GetInstance() ? GameTask::GetInstance()->GetScene() : 0;
        if (mUnk16B8.GetBuffer() != 0 && scene != 0) {
            atn::Csv csv(mUnk16B8.GetBuffer(), mUnk16B8.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "ShockExpandSnicWave") == 0) {
                    mShockExpandSonicWave = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "AttackWaitTime") == 0) {
                    mAttackWaitTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "BarrierHp") == 0) {
                    mBarrierHpMax = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GatheringBurstCount") == 0) {
                    mGatheringBurstCount = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "DownCount") == 0) {
                    mDownCount = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "StundUpDamageCount") == 0) {
                    mStundUpDamageCount = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackedMaxInStick") == 0) {
                    mAttakedInStick = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "SwordDirectionLine") == 0) {
                    mSwordDirectionLine = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "SwordThrowTime") == 0) {
                    mSwordThrowTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ShortRange") == 0) {
                    mShortRange = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "MiddleRange") == 0) {
                    mMiddleRange = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "LongRange") == 0) {
                    mLongRange = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "ShortRangeTableMode1") == 0) {
                    fn_80338D14(mRangeTable[0][0], csv);
                } else if (strcmp(cell, "MiddleRangeTableMode1") == 0) {
                    fn_80338D14(mRangeTable[0][1], csv);
                } else if (strcmp(cell, "LongRangeTableMode1") == 0) {
                    fn_80338D14(mRangeTable[0][2], csv);
                } else if (strcmp(cell, "ShortRangeTableMode2") == 0) {
                    fn_80338D14(mRangeTable[1][0], csv);
                } else if (strcmp(cell, "MiddleRangeTableMode2") == 0) {
                    fn_80338D14(mRangeTable[1][1], csv);
                } else if (strcmp(cell, "LongRangeTableMode2") == 0) {
                    fn_80338D14(mRangeTable[1][2], csv);
                } else if (strcmp(cell, "ShortRangeTableMode3") == 0) {
                    fn_80338D14(mRangeTable[2][0], csv);
                } else if (strcmp(cell, "MiddleRangeTableMode3") == 0) {
                    fn_80338D14(mRangeTable[2][1], csv);
                } else if (strcmp(cell, "LongRangeTableMode3") == 0) {
                    fn_80338D14(mRangeTable[2][2], csv);
                } else if (strcmp(cell, "LaserSkillID") == 0) {
                    mLaserSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "PierceSkillID") == 0) {
                    mPierceSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SonicSkillID") == 0) {
                    mSonicSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SwordSkillID") == 0) {
                    mSwordSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "AttackSkill") == 0) {
                    mAttackSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "BurstSkill") == 0) {
                    mBurstSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "ThirdScriptId") == 0) {
                    mThird = static_cast<EnemyQuarkStand*>(
                        EnemyManager::GetInstance()->FindByField58(atoi(csv.GetNextCell())));
                } else if (strcmp(cell, "RainSkill") == 0) {
                    int i = 0;
                    while (int id = atn::atoi(csv.GetNextCell())) {
                        mRainSkill[i] = db::GetSkill(id);
                        i++;
                    }
                }
            } while (csv.NextLine());
        }
        mBarrierHp = mBarrierHpMax;
        mUnk14C4 = PlayerManager::GetInstance()->fn_8054A340(4);
        if (mSonicSkill != 0) {
            mStatus.SetSkillPack(3, SkillPack(mSonicSkill->mId));
        }
        return true;
    }
    return false;
}

void EnemyQuarkSecond::LoopExecute() {
    if (mUnk16B4) {
        if (mModel.GetMotionFrame(0) < 6.0f) {
            fn_8016E4C4(0);
            mUnk14B4 = 0;
        } else {
            if (!IsVisible()) {
                atn::EffectManager::GetInstance()->fn_800F7FA8(&mUnk1680, 0);
                atn::EffectManager::GetInstance()->PlayEfp(mUnk1680, &mModel, 1);
                fn_8023A108(atn::EffectManager::GetInstance(), &mUnk1680, 0, 6);
                fn_8023A254(atn::EffectManager::GetInstance(), &mUnk1680, 0, 0.5f);
            }
            mModel.SetMotionSpeed(0, 0.5f);
            fn_8016E4C4(1);
            if (mModel.GetMotionFrame(0) >= 54.0f && mUnk14B4 == 0) {
                GameTask::GetInstance()->GetCamera().SetShake(20, 0.0f, 10.0f);
                mProtectors[0]->SetUnk3DC_80(1);
                mUnk14B4++;
            }
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk16B4 = false;
            SetUnkJ(0);
            fn_80341EE4();
        }
        Update();
        fn_8033AB88();
        return;
    }
    if (mUnk1644) {
        fn_803441AC();
    }
    mUnk14B8++;
    mUnk14C0++;
    mUnk14B0 = mAIData.mTarget;
    fn_803449AC();
    if (mUnk14B0 == 0) {
        mAIData.mTarget = mUnk14B0 = PlayerManager::GetInstance()->fn_8000DCF4();
    }
    if (GameTask::GetInstance()->GetLocalFlag(140)) {
        if (mActionMode == 13) {
            SetControlMode(3);
            fn_8034441C(62, 1, 1.0f);
            mModel.SetMotionBlend(0, 1.0f);
            mUnk14B4 = 1;
            mUnk14B8 = 0;
        } else {
            SetControlMode(3);
            fn_80341EE4();
            fn_80341E14();
            fn_80344BB4();
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                 player = player->GetNext()) {
                if (player->GetUnk560() == 0x53 && player->IsUnkD()) {
                    player->fn_8015ECC4();
                }
            }
        }
        GameTask::GetInstance()->SetLocalFlag(140, 0);
        if (mUnk14BC == 1) {
            atn::EffectManager::GetInstance()->GroupClear(&mUnk1610, 0, 0);
            atn::EffectManager::GetInstance()->fn_800F7FA8(&mUnk1610, 0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk1610, &mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                                       atn::Vector3(0.0f, 0.0f, 0.0f), 4.0f);
            GameTask::GetInstance()->SetGlobalFlag(908, 1, 0);
            mUnk14C4->GetStatus()->fn_8012D180();
            mUnk14C4->GetStatus()->mUnk228 = 1.0f;
            mUnk14C4->GetModel()->fn_8009373C("op_eyepatch", 0);
        }
    }
    if (mStatus.fn_8029F3AC() < 0.5f) {
        mMode = 2;
    } else if (mStatus.fn_8029F3AC() < 0.8f) {
        mMode = 1;
    } else {
        mMode = 0;
    }
    if (mMode > 1) {
        mStatus.SetUnk2FC(1.2f);
    } else if (mMode > 0) {
        mStatus.SetUnk2FC(0.7f);
    } else {
        mStatus.SetUnk2FC(0.0f);
    }
    if (mUnk14BC == 1 && mUnk14C4->GetStatus()->mUnk228 >= 1.0f) {
        if (mUnk14C8) {
            if (mUnk14C4->GetUnk560() == 0x1E) {
                fn_8034472C(119, 1);
                mUnk14C8 = false;
            } else if (mUnk14C4->GetUnk560() != 0x1D) {
                fn_8034472C(117, 1);
                mUnk14C8 = false;
            }
        } else if (mUnk14C4->GetUnk560() == 0x1D && mUnk14C4->GetSkill()->mId == 6042) {
            mUnk14C8 = true;
        }
    }
    PlayerManager::GetInstance()->fn_8000DCF4();
    int isLook = 0;
    if (mAIData.mUnkC0 == 0 || mUnk14B0 == 0) {
        SetControlMode(3);
        SetUnk1454(1);
    } else {
        if (mUnk14B0 != 0) {
            switch (mActionMode) {
            case 6:
                fn_8033C490();
                break;
            case 7:
                fn_8033D040();
                break;
            case 8:
                fn_8033EF90();
                break;
            case 9:
                fn_8033D750();
                break;
            case 10:
                fn_8033E058();
                isLook = 1;
                break;
            case 12:
                fn_80340E54();
                break;
            case 13:
                fn_8034100C();
                break;
            case 17:
                fn_803412AC();
                break;
            case 14:
                fn_8033DB8C();
                break;
            case 15:
                fn_8033F7FC();
                isLook = 1;
                break;
            case 16:
                fn_803405C0();
                isLook = 1;
                break;
            case 11:
                fn_80341BEC();
                break;
            default:
                fn_8033C3D8();
                fn_8033A7A0();
                isLook = 1;
                break;
            }
        }
        if (mActionMode == 0) {
            if (mUnk14B0 != 0) {
                mSightControl.fn_80129978(mUnk14B0->GetModel(), "neck", lbl_807C7030, 0.3f);
            }
        } else {
            mSightControl.fn_80129A48(0.3f);
        }
        SetUnk1454(mActionMode < 6 || mActionMode > 10);
        MapTask* map = GameTask::GetInstance()->GetCurrentMap();
        int level = mPosition.y - PlayerManager::GetInstance()->fn_8000DCF4()->GetPosition().y > 20.0f ? 3 : 0;
        if (level != map->GetUnk0E0()) {
            map->fn_804A04AC(level, 15, -1, 0);
            map->SetUnk0E8(level);
        }
    }
    fn_8014C540();
    Update();
    fn_8033AB88();
    fn_80344454(100, 25.0f, 2 * (float)M_PI, isLook);
    if (mDebugDisp) {
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'L')) {
            fn_80342004();
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'D')) {
            fn_8034228C();
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'M')) {
            fn_803435B8();
        }
    }
}

void EnemyQuarkSecond::Damaged(AttackInfo& info, int a) {
    if (mUnk16B4) {
        return;
    }
    if (mActionMode == 16 && info.mSkill->mType == 1) {
        return;
    }
    if (mActionMode == 11) {
        return;
    }
    info.mUnk10 *= 0.0f;
    info.mUnk50 |= 0x10;
    info.mUnk40 = 0;
    switch (mUnk14BC) {
    case 1:
        if (info.mSkill->mId == 6042 || info.mSkill->mId == 10000) {
            info.mUnk0C |= 0x80;
            fn_8034472C(148, 1);
        } else {
            info.mUnk0C |= 0x8008;
            fn_8034472C(145, 1);
            if (info.mAttacker != 0 && info.mUnk44 == 0 && info.mAttacker->mCtrlMode == 6 &&
                (info.mAttacker->mUnk560 == 4 || info.mAttacker->mUnk560 == 5)) {
                info.mAttacker->StartGuarded(0);
            }
        }
        break;
    case 2:
        if (info.mAttacker == PlayerManager::GetInstance()->fn_8000DCF4() && info.mUnk44 == 0) {
            break;
        }
        return;
    }
    fn_80151448(info);
    DamagedSub(info);
}

// Falls down.
inline void EnemyQuarkSecond::StartDown() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 13;
    fn_8034441C(61, 0, 1.0f);
    fn_80344BB4();
    mUnk574.y = 0.0f;
    if (mUnk14BC == 2) {
        mUnk14A8_04 = 0;
    }
}

void EnemyQuarkSecond::DamagedSub(AttackInfo& info) {
    if (mActionMode == 13 && info.mAttacker != 0 && info.mAttacker->mType == 0) {
        mUnk16AC++;
    }
    switch (mUnk14BC) {
    case 0:
        mUnk16C8++;
        if (mStatus.mHP <= 0.0f) {
            mStatus.mHP = 1.0f;
            mStatus.ClearCondition(0x20);
            mUnk14BC = 2;
            StartDown();
        } else if (info.mSkill->mId == 6033) {
            StartDown();
        }
        break;
    case 2:
        if (mStatus.mHP <= 0.0f) {
            if (mActionMode != 17 || info.mSkill->mId != 226) {
                mStatus.mHP = 1.0f;
                mStatus.ClearCondition(0x20);
            } else {
                GameTask::GetInstance()->SetLocalFlag(206, 1);
                mModel.fn_8009373C("op_01_horn_l", 0);
                mModel.fn_8009373C("op_01_hornlight_l", 0);
            }
        }
        break;
    case 1:
        mStatus.mHP += info.mUnk64.mAmount;
        mStatus.ClearCondition(0x20);
        mBarrierHp -= info.mUnk64.mAmount;
        if (mBarrierHp <= 0 || info.mSkill->mId == 6042 || info.mSkill->mId == 10000) {
            mBarrierHp = 0;
            info.mUnk94 &= ~0x100;
            info.mUnk94 |= 2;
            mUnk14BC = 0;
            atn::EffectManager::GetInstance()->GroupClear(&mUnk1610, 0, 0);
            fn_80232B7C(0, 0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk161C, &mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                                       atn::Vector3(0.0f, 0.0f, 0.0f), 4.0f);
            atn::SE::Play("SE_SP007_003", mPosition, 1.0f, 0, -1);
            if (GameVoice::instance_ != 0) {
                GameVoice::instance_->fn_803EA77C(this, 6, 0, 1.0f, 10.0f);
            }
            StartDown();
        }
        break;
    }
}

void EnemyQuarkSecond::fn_8033A7A0() {
    if (mUnk14B0 == 0) {
        return;
    }
    PlayerManager::GetInstance()->fn_8000DCF4();
    atn::Vector3 position = mUnk14B0->GetPosition();
    float distance = (mPosition - position).fn_801C3910();
    int action = 0;
    if (mUnk14BC != 2) {
        if (mStatus.mUnk228 >= 1.0f) {
            action = 6;
        } else if (!mUnk1628 && mMode > 0) {
            action = 9;
        } else if (mUnk16B1) {
            mUnk16B1 = false;
            action = 8;
        } else if (mUnk16C8 >= mGatheringBurstCount) {
            action = 7;
        } else if (mUnk165C != 0) {
            if (mUnk1660 == 0) {
                mUnk1660 = 1;
                action = 5;
            } else {
                mUnk1660 = 0;
                action = 3;
            }
            mUnk165C = 0;
        } else if (mUnk14C0 > mAttackWaitTime) {
            if (fn_803446BC(mPosition)) {
                action = 3;
            } else if (distance <= mShortRange) {
                mUnk155C = MIN(mUnk155C, (int)mRangeTable[mMode][0].size() - 1);
                action = mRangeTable[mMode][0][mUnk155C];
                mUnk155C = (mUnk155C + 1) % mRangeTable[mMode][0].size();
            } else if (distance <= mMiddleRange) {
                mUnk1560 = MIN(mUnk1560, (int)mRangeTable[mMode][1].size() - 1);
                action = mRangeTable[mMode][1][mUnk1560];
                mUnk1560 = (mUnk1560 + 1) % mRangeTable[mMode][1].size();
            } else {
                mUnk1564 = MIN(mUnk1564, (int)mRangeTable[mMode][2].size() - 1);
                action = mRangeTable[mMode][2][mUnk1564];
                mUnk1564 = (mUnk1564 + 1) % mRangeTable[mMode][2].size();
            }
            mUnk1664++;
            if (mUnk1664 >= 3) {
                mUnk165C = 1;
                mUnk1664 = 0;
            }
        }
    }
    switch (action) {
    case 1:
        fn_80342BC8();
        break;
    case 2:
        fn_8034315C();
        break;
    case 6:
        fn_8034228C();
        break;
    case 4:
        fn_80342004();
        break;
    case 5:
        fn_80342674();
        break;
    case 7:
        fn_80342FB4();
        break;
    case 3:
        fn_803435B8();
        break;
    case 8:
        fn_80343B0C();
        break;
    case 9:
        fn_80344060();
        break;
    }
}

void EnemyQuarkSecond::fn_8033AB88() {
    atn::ColliCapsuleShape shape = mColliCapsule.mShape;
    shape.mStart = mUnk614 + fn_8014052C() * 10.0f;
    shape.mStart.y -= 10.0f;
    mColliCapsule.mShape = shape;
}

void EnemyQuarkSecond::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mPosition = mUnk614 + fn_8014052C() * 10.0f;
    sphere.mRadius = mUnk620;
    sphere.mPosition.y -= 10.0f;
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 18.0f;
    sphere.mPosition = mModel.GetNodeMatrix("spine")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 18.0f;
    sphere.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 1;
}

void EnemyQuarkSecond::UpdateDamageSphere() {
    if (mDamageSpheres.size() == 0) {
        return;
    }
    int i = 0;
    mDamageSpheres[i].mRadius = mUnk620;
    mDamageSpheres[i].mPosition = mUnk614 + fn_8014052C() * 10.0f;
    mDamageSpheres[i].mPosition.y -= 10.0f;
    i++;
    mDamageSpheres[i].mRadius = 10.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 18.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("spine")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 18.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
}

atn::Vector3 EnemyQuarkSecond::GetTargetPosition(int a) const {
    return mDamageSpheres[0].mPosition;
}

void EnemyQuarkSecond::fn_8033C000() {
    float speed = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        mPointMove.fn_80126214();
        rate *= 0.2f;
        atn::Vector3 move = mPointMove.mUnk58;
        if ((mUnk14B0->mPosition - mPosition).fn_8000D3A4() < 0.7f * mShortRange) {
            speed = 0.0f;
        } else {
            speed = move.fn_8000D3A4();
        }
        if (speed > 0.0001f) {
            rotation = atn::fn_80011034(move.GetNormalize());
        } else {
            rotation = mRotation;
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    mPosition.y = 0.0f;
    fn_8013CB68(speed, rotation, mMoveSpeed * rate, 0);
}

void EnemyQuarkSecond::ControlMotion() {
    if (mCtrlMode == 6) {
        return;
    }
    if (mUnk570 <= 0.0f) {
        mModel.SetMotionSpeed(0, 2.0f);
        mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
    } else {
        mModel.SetMotionSpeed(0, 2.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    }
}

void EnemyQuarkSecond::fn_8033C3D8() {
    if (mCtrlMode != 6) {
        if (mCtrlMode == 7) {
            if (mAIData.mPrevTarget != mUnk14B0) {
                SetControlMode(3);
                fn_80170A20(mUnk14B0, -1.0f, 0);
            }
        } else {
            SetControlMode(3);
            fn_80170A20(mUnk14B0, -1.0f, 0);
        }
    }
    mUnk6B8 = lbl_807C7030;
    mUnk574 = lbl_807C7030;
    fn_8033C000();
}

// Turns towards a position.
inline void EnemyQuarkSecond::Turn(const atn::Vector3& target) {
    float angle = atn::fn_80011034(target - mPosition).y;
    float difference = atn::NormalizeAngle(angle - mRotation.y);
    float length = difference < 0.0f ? -difference : difference;
    float limit = atn::math::DegreeToRadian(12.0f);
    if (length <= limit) {
        mRotation.y = angle;
    } else if (difference <= 0.0f) {
        mRotation.y -= limit;
    } else {
        mRotation.y += limit;
    }
}

// Turns towards a character.
inline void EnemyQuarkSecond::Turn(const CharaTask* target) {
    Turn(target->GetPosition());
}

void EnemyQuarkSecond::fn_8033C490() {
    if (mUnk14B4 == 0) {
        Turn(mUnk14B0);
        atn::Matrix3x4 matrix = atn::EulerMatrix(mRotation * 0.3f);
        if (mModel.GetMotionFrame(0) >= 70.0f) {
            mUnk14B4++;
            atn::EffectManager::GetInstance()->GroupClear(this, 1000, 1);
            fn_80232B7C(this, 1000);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk15BC, &mModel, lbl_807C7030, lbl_807C7030, 1.0f);
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) >= 75.0f) {
            mUnk14B4++;
            atn::Vector3 position(0.0f, 0.0f, 20.0f);
            position.fn_80011410(*mModel.GetNodeMatrix("head"));
            atn::Vector3 target = mUnk14B0->GetModel()->GetNodeMatrix("spine")->GetTranslation();
            mUnk15D4 = target - position;
            mUnk15D4.fn_800F7FF0();
            mUnk15E0.SetIdentity();
            mUnk15E0.Rotate(atn::fn_80011034(mUnk15D4));
            mUnk15E0.m[0][3] = position.x;
            mUnk15E0.m[1][3] = position.y;
            mUnk15E0.m[2][3] = position.z;
            fn_80232B7C(this, 1000);
            atn::EffectManager::GetInstance()->PlayEx(&mUnk15C8, -1, 5, &mUnk15E0, 0, 0, 1.0f, 0, 0, -1, 1);
            fn_80144710();
            BattleTask::GetInstance()->Throw(this, mLaserSkill, position, mUnk15D4, 0, 0, 0, 0.0f, 1.0f);
            atn::SE::Play("SE_EM211_009_2", 1.0f, 0, -1);
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80341EE4();
        atn::EffectManager::GetInstance()->GroupClear(this, 1000, 1);
    }
}

void EnemyQuarkSecond::fn_8033D040() {
    if (mUnk14B4 == 0) {
        fn_8033E8D4(1, mUnk1598 + atn::Vector3(0.0f, 0.0f, 1.0f), 90.0f);
        if (mModel.GetMotionNo(0) == 321) {
            mUnk14B4++;
            fn_8034441C(363, 0, 1.0f);
            fn_80232B7C(this, 1002);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk162C, &mModel, 1.0f);
            mUnk14B8 = 0;
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk14B8 >= mSonicSkill->mUnkC0) {
            mUnk14B4++;
            mModel.SetMotion(0, 365, 0.0f, 0, 0, 0.1f, 1);
            atn::EffectManager::GetInstance()->GroupClear(this, 1002, 0);
            fn_80232B7C(this, 1001);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk1638, &mModel, 1.0f);
        }
        mPosition.y = MIN(90.0f, 5.0f + mPosition.y);
        if (mModel.GetMotionNo(0) == 363 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 364, 1.0f, 1, 0, 0.1f, 1);
        }
    } else if (mUnk14B4 == 2) {
        mPosition.y = atn::Lerp(90.0f, 0.0f, MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 45.0f) / 4.0f)));
        GameTask* task = GameTask::GetInstance();
        if (mModel.GetMotionFrame(0) >= 49.0f) {
            atn::Vector3 start(0.0f, 0.0f, 90.0f);  // not used
            mUnk14B4++;
            task->SetShake(10, 7.0f, 8.0f);
            atn::Vector3 offset(0.0f, 0.0f, 65.0f);
            offset.fn_80011410(atn::EulerMatrix(mRotation));
            mUnk1644 = true;
            mUnk1658 = BattleTask::GetInstance()->GetHitId();
            mUnk164C = mPosition + offset;
            mUnk164C.y = 0.0f;
            mStatus.mUnk228 = 0.0f;
            atn::SE::Play("SE_EM211_010", 1.0f, 0, -1);
        }
    } else {
        mPosition.y = atn::Lerp(90.0f, 0.0f, MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 45.0f) / 4.0f)));
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_80341EE4();
            mPosition.y = 0.0f;
        }
    }
}

void EnemyQuarkSecond::fn_8033D750() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80341EE4();
        return;
    }
    if (mModel.GetMotionFrame(0) < 38.0f) {
        Turn(mUnk14B0);
    }
    if (mModel.GetMotionFrame(0) >= 47.0f && mModel.GetMotionFrame(0) < 49.0f) {
        BattleTask::GetInstance()->Attack(this, mAttackSkill, mUnk590, 0.0f, 30, -1);
    }
}

void EnemyQuarkSecond::fn_8033DB8C() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) >= 45.0f) {
            mUnk14B4++;
            BattleTask::GetInstance()->Explode(this, mBurstSkill, BattleTask::GetInstance()->GetHitId(), mPosition,
                                               mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
            atn::static_vector<CharaTask*, 32> targets;
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                 player = player->GetNext()) {
                if (player->IsUnkD() && !player->IsUnkJ() && !fn_8016F3D0(player, 1) && player->mAIData.mUnkC0 != 0) {
                    targets.push_back(player);
                }
            }
            int num = MAX(7, targets.size());
            int hitId = BattleTask::GetInstance()->GetHitId();
            for (int i = 0; i < num; i++) {
                atn::Vector3 direction = fn_8014052C() * atn::RotMatrix('y', i * (2 * (float)M_PI / num));
                direction.y += 0.4f;
                if (targets.size() != 0) {
                    HomingParam param;
                    param.mTarget = targets[i % targets.size()];
                    param.mUnk10 = 1.2566371f;
                    param.mUnk18 = 0.0f;
                    param.mHitId = hitId;
                    BattleTask::GetInstance()->Throw(this, db::GetSkill(mBurstSkill->mUnk6C), fn_801781B0(), direction,
                                                     &param, 0x2006, 0, 0.0f, 1.0f);
                }
            }
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80341EE4();
    }
}

// Sets where the attack moves to, on the ground.
inline void EnemyQuarkSecond::SetWay(atn::Vector3 target) {
    mUnk1568.mTarget = target;
    mUnk1568.mTarget.y = 0.0f;
    mUnk1568.mRotation = atn::fn_80011034(target - mPosition);
    mUnk1568.mDirection = target - mPosition;
    mUnk1568.mDirection.y = 0.0f;
    mUnk1568.mDirection.fn_800F7FF0();
    mUnk1568.mStart = mPosition;
    mUnk570 = 0.0f;
}

void EnemyQuarkSecond::fn_8033E058() {
    if (IsMotionFrame(mModel.GetMotionEndFrame(0) - 5.0f)) {
        fn_80341EE4();
        return;
    }
    if (IsMotionFrame(65.0f, 67.0f)) {
        mModel.SetMotionSpeed(0, 0.15f);
    } else {
        mModel.SetMotionSpeed(0, 2.0f);
    }
    fn_8023A254(atn::EffectManager::GetInstance(), &mUnk1698, 0, mModel.GetMotionSpeed(0));
    float rate = MAX(0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 58.0f) / 3.0f));
    mPosition = atn::Lerp(mUnk1568.mStart, mUnk1568.mTarget, rate);
    if (mModel.GetMotionFrame(0) <= 49.0f) {
        Turn(mUnk14B0);
        atn::Vector3 target = mUnk14B0->GetPosition();
        SetWay(target);
        atn::Vector3 offset(0.0f, 0.0f, 45.0f);
        offset.fn_80011410(atn::RotMatrix('y', mUnk1568.mRotation.y));
        mUnk1568.mTarget -= offset;
    }
    if (mModel.GetMotionFrame(0) >= 61.0f && mModel.GetMotionFrame(0) < 65.0f) {
        BattleTask::GetInstance()->Attack(this, mPierceSkill, mUnk590, 0.0f, 30, -1);
    }
}

void EnemyQuarkSecond::fn_8033E8D4(int isHorizontal, const atn::Vector3& target, float height) {
    float distance;
    if (isHorizontal) {
        distance = (mUnk1568.mTarget - mPosition).fn_801C3910();
    } else {
        distance = (mUnk1568.mTarget - mPosition).fn_8000D3A4();
    }
    float limit = MIN(10.0f, distance);
    if (mModel.GetMotionNo(0) == 319) {
        mModel.SetMotionSpeed(0, 2.0f);
        if (IsMotionFrame(mModel.GetMotionEndFrame(0) - 5.0f)) {
            mModel.SetMotion(0, 320, 0.0f, 0, 0, 0.1f, 1);
        }
        if (IsMotionFrame(15.0f)) {
            mUnk570 = MIN(limit, 0.5f + mUnk570);
        }
    } else if (mModel.GetMotionNo(0) == 320) {
        mModel.SetMotionSpeed(0, 1.0f);
        if (distance < 20.0f) {
            mModel.SetMotion(0, 321, 0.0f, 0, 0, 0.1f, 1);
        }
        mUnk570 = MIN(limit, 0.5f + mUnk570);
    } else if (mModel.GetMotionNo(0) == 321) {
        mModel.SetMotionSpeed(0, 2.0f);
        atn::Vector3 difference = mUnk1568.mTarget - mPosition;
        difference.y = 0.0f;
        mUnk570 = MIN(limit, 0.2f * distance);
        difference.fn_800F7FF0();
        if (difference.fn_801A03E8(mUnk1568.mDirection) < 0.0f) {
            mUnk570 = 0.0f;
        }
        if (IsMotionFrame(mModel.GetMotionEndFrame(0) - 8.0f)) {
            fn_80341EE4();
            return;
        }
    }
    if (mUnk570 > 0.5f) {
        Turn(target);
    }
    atn::Vector3 move = mUnk1568.mDirection * mUnk570;
    mPosition += move;
    mPosition.y += height / mModel.GetMotionEndFrame(0);
}

void EnemyQuarkSecond::fn_8033EF90() {
    if (mUnk14B4 == 0) {
        fn_8033E8D4(1, mUnk1598, 90.0f);
        if (mModel.GetMotionNo(0) == 321) {
            mModel.SetMotion(0, 363, 0.0f, 0, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
            mUnk14B8 = 0;
            mUnk14B4++;
            SetControlMode(6);
            mUnk560 = 0x1D;
            mPrevSkill = mSkill;
            mSkill = mSwordSkill;
            mUnkFB8 = mUnk14B8;
            mUnkFBC = mSwordSkill->mUnkC0;
        }
    } else if (mUnk14B4 == 1) {
        mUnkFB8 = mUnk14B8;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 364, 0.0f, 0, 0, 0.1f, 1);
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 2) {
        mUnkFB8 = mUnk14B8;
        if (mUnk14B8 >= mSwordSkill->mUnkC0) {
            SetControlMode(3);
            mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.05f, 1);
            mModel.SetMotionSpeed(0, 0.7f);
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 3) {
        if (mModel.GetMotionFrame(0) >= 35.0f) {
            atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);  // not used
            atn::static_vector<CharaTask*, 4> targets;
            if (mUnk14B0->mUnk12A4_10) {
                targets.push_back(mUnk14B0);
            } else {
                for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                     player = player->GetNext()) {
                    bool isTarget = false;
                    if (player->IsUnkA() && !player->IsUnkI() && !player->IsUnkC()) {
                        isTarget = true;
                    }
                    if (isTarget) {
                        targets.push_back(player);
                    }
                }
            }
            if (targets.size() != 0) {
                for (int i = 0; i < 5; i++) {
                    CharaTask* target = targets[i % targets.size()];
                    atn::Vector3 direction(0.0f, 1.0f, 0.0f);
                    atn::Vector3 rotation(0.0f, mRotation.y, (float)M_PI * ((i + 0.5f) / 5.0f) - (float)M_PI / 2.0f);
                    direction.fn_80011410(atn::EulerMatrix(rotation));
                    atn::Vector3 position = mModel.GetNodeMatrix("spine")->GetTranslation();
                    HomingParam param;
                    param.mTarget = target;
                    param.mUnk18 = 6.0f;
                    param.mUnk04 = 0.3f;
                    param.mUnk0C = 8.0f;
                    param.mUnk14 = 300.0f;
                    param.mUnk10 = 0.62831855f;
                    param.mHitId = BattleTask::GetInstance()->GetHitId();
                    BattleTask::GetInstance()->Throw(this, mSwordSkill, position, direction, &param, 0x104, 0, 0.0f,
                                                     1.0f);
                }
            }
            atn::SE::Play("SE_EM211_012", 1.0f, 0, -1);
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 4) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 321, 0.0f, 0, 0, 0.1f, 1);
            mUnk14B4++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80341EE4();
        mPosition.y = 0.0f;
    } else {
        mPosition.y -= 90.0f / mModel.GetMotionEndFrame(0);
        if (mPosition.y < 0.0f) {
            mPosition.y = 0.0f;
        }
    }
}

void EnemyQuarkSecond::fn_8033F7FC() {
    if (mUnk14B4 == 0) {
        fn_8033E8D4(1, mUnk1598, 90.0f);
        if (mModel.GetMotionNo(0) == 321) {
            mUnk14B4++;
            mModel.SetMotion(0, 363, 0.0f, 0, 0, 0.1f, 1);
            atn::Vector3 position = mPosition + fn_8014052C() * 35.0f;
            position.y += 30.0f;
            mUnk15E0 = atn::TransMatrix(position);
            mUnk15E0.Scale(0.1f, 0.1f, 0.1f);
            fn_80232B7C(this, 1007);
            atn::EffectManager::GetInstance()->PlayEx(&mUnk1668, -1, 5, &mUnk15E0, 0, 0, 1.0f, 0, 0, -1, 1);
            SetControlMode(6);
            mUnk560 = 0x1D;
            mPrevSkill = mSkill;
            mSkill = mSwordSkill;
            mUnkFB8 = mUnk14B8;
            mUnkFBC = mRainSkill[0]->mUnkC0;
        }
    } else if (mUnk14B4 == 1) {
        mUnkFB8 = mUnk14B8;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 364, 0.0f, 0, 0, 0.1f, 1);
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 2) {
        mUnkFB8 = mUnk14B8;
        if (mUnk14B8 >= mRainSkill[0]->mUnkC0) {
            mUnk14B4++;
            atn::EffectManager::GetInstance()->GroupClear(this, 1002, 1);
            mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
            atn::Vector3 position = mPosition + fn_8014052C() * 35.0f;
            position.y += 30.0f;
            mUnk15E0 = atn::TransMatrix(position);
            mUnk15E0.Scale(0.1f, 0.1f, 0.1f);
            fn_80232B7C(this, 1007);
            atn::EffectManager::GetInstance()->PlayEx(&mUnk1668, -1, 5, &mUnk15E0, 0, 0, 1.0f, 0, 0, -1, 1);
        }
    } else if (mUnk14B4 == 3) {
        SetControlMode(3);
        atn::Vector3 position = mPosition + fn_8014052C() * 35.0f;
        position.y += 30.0f;
        float scale = atn::Lerp(0.1f, 4.0f, mModel.GetMotionFrame(0) / 35.0f);
        if (mModel.GetMotionFrame(0) >= 35.0f) {
            scale = atn::Lerp(4.0f, 0.01f, (mModel.GetMotionFrame(0) - 35.0f) / 35.0f);
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                 player = player->GetNext()) {
                for (int i = 0; i < 3; i++) {
                    atn::Vector3 target = player->mPosition;
                    target += atn::Vector3(RandF(-20.0f, 20.0f), RandF(-20.0f, 20.0f), RandF(-20.0f, 20.0f));
                    atn::Vector3 direction = target - position;
                    direction.fn_800F7FF0();
                    BattleTask::GetInstance()->Throw(this, mRainSkill[rand() % 2],
                                                     position + direction * RandF(-10.0f, 20.0f), direction, 0,
                                                     0x1000000, 0, 0.0f, 1.0f);
                }
            }
            if (mModel.GetMotionFrame(0) >= 70.0f) {
                mUnk14B4++;
                atn::EffectManager::GetInstance()->GroupClear(this, 1007, 0);
            }
        }
        mUnk15E0 = atn::TransMatrix(position);
        mUnk15E0.Scale(scale, scale, scale);
    } else if (mUnk14B4 == 4) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 1.0f) {
            mUnk14B4++;
            atn::EffectManager::GetInstance()->GroupClear(this, 1007, 0);
            mModel.SetMotion(0, 321, 0.0f, 0, 0, 0.1f, 1);
        }
    } else {
        mPosition.y -= 90.0f / mModel.GetMotionEndFrame(0);
        if (mPosition.y < 0.0f) {
            mPosition.y = 0.0f;
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_80341EE4();
            mPosition.y = 0.0f;
        }
    }
}

void EnemyQuarkSecond::fn_803402C0(Bullet* bullet, const atn::Vector3& position) {
    bullet->AddFlags(0x200000);
    atn::Vector3 bulletPosition = bullet->GetPosition();
    atn::Vector3 difference = position - bulletPosition;
    float distance = difference.fn_8000D3A4();
    if (distance <= 5.0f) {
        if (!mUnk16D4.full()) {
            mUnk16D4.push_back(bullet->GetParam().mSkill);
        }
        bullet->vfunc1(1, 0);
        return;
    }
    difference.fn_800F7FF0();
    atn::Vector3 velocity = bullet->GetVelocity();
    float speed = velocity.fn_8000D3A4();
    if (bullet->GetUnk78() > 250.0f) {
        velocity.fn_800F7FF0();
        velocity = atn::Lerp(velocity, difference, MIN(1.0f, (bullet->GetUnk78() - 200.0f) / 400.0f));
    } else {
        difference *= 3.0f;
        velocity = velocity + difference;
    }
    velocity.fn_800F7FF0();
    velocity.x *= speed > distance ? distance : speed;
    velocity.y *= speed > distance ? distance : speed;
    velocity.z *= speed > distance ? distance : speed;
    bullet->SetVelocity(velocity);
}

void EnemyQuarkSecond::fn_803405C0() {
    if (mUnk14B4 == 0) {
        fn_8033E8D4(1, mUnk1598, 90.0f);
        if (mModel.GetMotionNo(0) == 321) {
            mUnk14B4++;
            mModel.SetMotion(0, 320, 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 0.7f);
            fn_80232B7C(this, 1002);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk162C, &mModel, 1.0f);
            mUnk14B8 = 0;
            mUnk16B2 = true;
            mUnk16B3 = false;
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk14B8 > mUnk16D0 || mUnk16D4.full()) {
            mUnk14B4++;
            atn::EffectManager::GetInstance()->GroupClear(this, 1002, 0);
            mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else {
            atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
            for (int i = 0; i < BattleTask::HOMING_BULLET_MAX; i++) {
                HomingBullet& bullet = BattleTask::GetInstance()->mHomingBullet[i];
                if (bullet.IsUsed()) {
                    fn_803402C0(&bullet, position);
                }
            }
            for (int i = 0; i < BattleTask::BULLET_MAX; i++) {
                Bullet& bullet = BattleTask::GetInstance()->mBullet[i];
                if (bullet.IsUsed()) {
                    fn_803402C0(&bullet, position);
                }
            }
        }
    } else if (mUnk14B4 == 2) {
        if (mModel.GetMotionFrame(0) >= 35.0f) {
            if (mModel.GetMotionFrame(0) >= 38.5f) {
                mUnk14B4++;
            }
            std::vector<PlayerTask*> targets;
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                 player = player->GetNext()) {
                targets.push_back(player);
            }
            atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
            for (unsigned int i = 0; i < mUnk16D4.size(); i++) {
                const db::Skill* skill = mUnk16D4[i];
                atn::Vector3 direction = targets[rand() % targets.size()]->mPosition - position;
                direction += atn::Vector3(RandF(-5.0f, 5.0f), RandF(-5.0f, 5.0f), RandF(-5.0f, 5.0f));
                direction.fn_800F7FF0();
                BattleTask::GetInstance()->Throw(this, skill, position, direction, 0, 0, 0, 0.0f, 1.0f);
            }
        }
    } else {
        mPosition.y -= 90.0f / mModel.GetMotionEndFrame(0);
        if (mPosition.y < 0.0f) {
            mPosition.y = 0.0f;
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_80341EE4();
            mPosition.y = 0.0f;
        }
    }
}

// Falls until the ground.
inline void EnemyQuarkSecond::Fall() {
    mUnk574.y += -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    mPosition.y += mUnk574.y;
    if (mPosition.y < 0.0f) {
        mPosition.y = 0.0f;
        mUnk574.y = 0.0f;
    }
}

void EnemyQuarkSecond::fn_80340E54() {
    Fall();
    if (mUnk14B8 >= 150 || mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80341EE4();
    }
}

void EnemyQuarkSecond::fn_8034100C() {
    Fall();
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_8034441C(62, 1, 1.0f);
            mUnk14B4 = 1;
            mUnk14B8 = 0;
            mUnk16AC = 0;
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk14BC != 2 && (mUnk14B8 >= mDownCount || mUnk16AC > mStundUpDamageCount)) {
            fn_8034441C(63, 0, 1.0f);
            mUnk14B4 = 2;
        }
    } else if (mUnk14B4 == 2) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_80341EE4();
        }
    }
}

void EnemyQuarkSecond::fn_803412AC() {
    Fall();
    GameTask* game = GameTask::GetInstance();
    GameCamera* camera = &game->mCamera;
    if (mUnk14B4 == 0) {
        mUnk14B0 = PlayerManager::GetInstance()->fn_8000DCF4();
        Turn(mUnk14B0);
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14B4++;
            if (!IsUnkI()) {
                mStatus.mHP = 0.0f;
                mStatus.SetCondition(0x20, 0);
                GameTask::GetInstance()->SetLocalFlag(206, 1);
                mModel.fn_8009373C("op_01_horn_l", 0);
                mModel.fn_8009373C("op_01_hornlight_l", 0);
            }
            mModel.SetMotion(0, 481, 0.0f, 0, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 0.5f);
            mProtectors[0]->SetUnk3DC_80(0);
            mPosition.Set(0.0f, 0.0f, 0.0f);
            mUnk14B8 = 0;
            mThird->mPosition = mPosition;
            mThird->mRotation = mRotation;
            mThird->mModel.SetMotionFrame(0, 0.0f);
            mThird->mModel.SetMotionSpeed(0, mModel.GetMotionSpeed(0));
            PlayerTask* player = PlayerManager::GetInstance()->fn_8000DCF4();
            BattleTask::GetInstance()->Explode(player, db::GetSkill(1920), BattleTask::GetInstance()->GetHitId(),
                                               mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
            fn_80232B7C(&mUnk168C, 0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk168C, &mModel, 1.0f);
            fn_8023A254(atn::EffectManager::GetInstance(), &mUnk168C, 0, 0.5f);
            atn::SE::Play("SE_DG040_106", 1.0f, 0, -1);
        }
    } else if (mUnk14B4 == 1 || mUnk14B4 == 2) {
        float rate = MAX(
            0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 10.0f) / (mModel.GetMotionEndFrame(0) - 15.0f)));
        float scale = atn::Lerp(0.4f, 1.0f, rate);
        mScale.x = scale;
        mScale.y = scale;
        mScale.z = scale;
        if (camera->mTarget == 0) {
            GameCamera::Param param = camera->mDefaultParam;
            camera->mTarget = this;
            param.mPitch = 0.08726646f;
            param.mAngleOfView = 0.7853982f;
            param.mLength = 15.0f;
            param.mOffsetY = 8.0f;
            camera->StartParamChange(param, 0.05f);
            atn::Vector3 position = mModel.GetNodeMatrix("spine1")->GetTranslation();
            game->mCamera.fn_8026610C(position, false, 0.0f);
        } else {
            camera->mTarget = this;
            camera->mAttention.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_80344BB4();
            GameTask::GetInstance()->SetLocalFlag(207, 1);
            mUnk14B8 = 0;
            mUnk14B4++;
            fn_801765D8();
        }
        if (mModel.GetMotionFrame(0) >= 108.0f && mUnk14B4 == 1) {
            game->SetShake(30, 0.0f, 10.0f);
            mUnk14B4++;
        }
        if (mModel.GetMotionFrame(0) >= 110.0f) {
            fn_8016E4C4(0);
        }
    } else if (camera->mTarget != 0) {
        camera->mTarget = 0;
        camera->mUnk46C.mState = 0;
        camera->mAttention.mEnable = false;
    }
}

void EnemyQuarkSecond::fn_80341BEC() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) >= 35.0f) {
            mUnk14B4++;
            mUnk14BC = 1;
            fn_80232B7C(&mUnk1610, 0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk1610, &mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                                       atn::Vector3(0.0f, 0.0f, 0.0f), 4.0f);
            atn::SE::Play("SE_SP007_001", mPosition, 1.0f, 0, -1);
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 1.0f) {
        fn_80341EE4();
    }
}

void EnemyQuarkSecond::fn_80341E14() {
    mUnk14B4 = 0;
    mUnk14B8 = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    atn::EffectManager::GetInstance()->GroupClear(this, 1000, 1);
    atn::EffectManager::GetInstance()->GroupClear(this, 1001, 0);
    atn::EffectManager::GetInstance()->GroupClear(this, 1002, 1);
    atn::EffectManager::GetInstance()->GroupClear(this, 1005, 0);
    atn::EffectManager::GetInstance()->GroupClear(this, 1007, 0);
    atn::EffectManager::GetInstance()->GroupClear(this, 1008, 0);
    atn::EffectManager::GetInstance()->GroupClear(this, 1009, 0);
}

void EnemyQuarkSecond::fn_80341EE4() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 0;
    fn_8034441C(2, 1, 1.0f);
}

void EnemyQuarkSecond::fn_80342004() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 6;
    fn_80232B7C(this, 1000);
    fn_8034441C(327, 0, 2.0f);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk15B0, &mModel, lbl_807C7030, lbl_807C7030, 1.0f);
    atn::Vector3 target = mUnk14B0->GetModel()->GetNodeMatrix("spine")->GetTranslation();
    atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
    mUnk15D4 = target - position;
    mUnk15D4.fn_800F7FF0();
    atn::SE::Play("SE_EM211_009_1", 1.0f, 0, -1);
}

void EnemyQuarkSecond::fn_8034228C() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 7;
    mUnk1648 = 0.0f;
    mUnk1644 = false;
    fn_8034441C(319, 0, 1.0f);
    atn::Vector3 target = mUnk1598;
    SetWay(target);
}

// The one of two points of the map that is farther from the player.
static inline atn::Vector3 GetFarPoint() {
    const gs::WarpPoint* point3 = GameTask::GetInstance()->GetScene()->FindPoint(3);
    const gs::WarpPoint* point4 = GameTask::GetInstance()->GetScene()->FindPoint(4);
    atn::Vector3 a = point3->mPosition;
    atn::Vector3 b = point4->mPosition;
    atn::Vector3 player = PlayerManager::GetInstance()->fn_8000DCF4()->mPosition;
    float distanceA = (a - player).fn_801C3910();
    float distanceB = (b - player).fn_801C3910();
    return distanceA < distanceB ? b : a;
}

void EnemyQuarkSecond::fn_80342674() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 8;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_8034441C(319, 0, 1.0f);
    atn::Vector3 target = GetFarPoint();
    SetWay(target);
}

void EnemyQuarkSecond::fn_80342BC8() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 9;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_8034441C(342, 0, 1.0f);
    atn::Vector3 target = mUnk14B0->GetPosition();
    SetWay(target);
}

void EnemyQuarkSecond::fn_80342FB4() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 14;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_8034441C(348, 0, 1.0f);
    mUnk16C8 = 0;
    fn_80232B7C(this, 1008);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk15A4, &mModel, 1.0f);
}

void EnemyQuarkSecond::fn_8034315C() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 10;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_8034441C(322, 0, 1.0f);
    atn::Vector3 target = mUnk14B0->GetPosition();
    SetWay(target);
    fn_80232B7C(this, 1009);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk1698, &mModel, 1.0f);
}

void EnemyQuarkSecond::fn_803435B8() {
    fn_80341E14();
    SetControlMode(3);
    SetControlMode(3);
    mActionMode = 15;
    fn_8034441C(319, 0, 1.0f);
    atn::Vector3 target = GetFarPoint();
    SetWay(target);
}

void EnemyQuarkSecond::fn_80343B0C() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 16;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_8034441C(319, 0, 1.0f);
    atn::Vector3 target = GetFarPoint();
    SetWay(target);
}

void EnemyQuarkSecond::fn_80344060() {
    fn_80341E14();
    SetControlMode(3);
    mActionMode = 11;
    fn_8034441C(333, 0, 1.0f);
    mUnk1628 = true;
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(this, 2, 0, 1.0f, 10.0f);
    }
}

// A circle of explosions that grows.
void EnemyQuarkSecond::fn_803441AC() {
    atn::Vector3 offset(0.0f, 0.0f, mUnk1648);
    float angle = mRotation.y;
    for (int i = 0; i < 180; i++) {
        angle += atn::math::DegreeToRadian(2.0f * i);
        angle = atn::NormalizeAngle(angle);
        offset.fn_80011410(atn::RotMatrix('y', angle));
        BattleTask::GetInstance()->Explode(this, mSonicSkill, mUnk1658, mUnk164C + offset,
                                           atn::Vector3(0.0f, angle, 0.0f), 3.0f, 0, 30, -1, -1, 1.0f);
        if (mDebugDisp) {
            atn::DrawHelper::instance_->DrawLineSphere(mUnk164C + offset, mSonicSkill->mUnk58, 1000.0f, 0xFF000000);
        }
    }
    if (mUnk1648 >= mUnk1768) {
        atn::EffectManager::GetInstance()->GroupClear(this, 1001, 0);
        mUnk1644 = false;
    }
    mUnk1648 += mShockExpandSonicWave;
}

void EnemyQuarkSecond::fn_8034441C(int motionNo, int loop, float speed) {
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, speed);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

void EnemyQuarkSecond::fn_80344454(int damage, float range, float angle, int isBreak) {
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mId != 48004 && gimmick->mId != 48001) {
            continue;
        }
        atn::Vector3 position = gimmick->Slot19();
        atn::Vector3 difference = position - mModel.GetNodeMatrix("spine")->GetTranslation();
        difference.y = 0.0f;
        float distance = difference.fn_801C3910();
        atn::ColliSphere* colli = static_cast<atn::ColliSphere*>(gimmick->Slot18());
        if (colli != 0) {
            distance -= colli->GetRadius();
        }
        if (distance <= range) {
            difference.fn_800F7FF0();
            atn::Vector3 direction = fn_8014052C();
            direction.y = 0.0f;
            if ((float)acos(difference.fn_801A03E8(direction)) <= 0.5f * angle && isBreak) {
                GimmickDamageParam param;
                memset(&param, 0, sizeof(param));
                param.mUnk00 = damage;
                param.mUnk28 = this;
                gimmick->Slot15(&param);
            }
        }
        if (distance <= 2.0f * range && gimmick->mState == 3) {
            static_cast<gmk::SparkCube*>(gimmick)->mUnk920 = 0.0f;
        }
    }
}

bool EnemyQuarkSecond::fn_803446BC(const atn::Vector3& position) const {
    return (position - mUnk1598).fn_801C3910() >= 380.0f;
}

void EnemyQuarkSecond::fn_8034472C(int flag, int value) {
    if (!GameTask::GetInstance()->GetLocalFlag(flag)) {
        GameTask::GetInstance()->SetLocalFlag(flag, value);
    }
}

void EnemyQuarkSecond::fn_80344780() {
    atn::MindowsFolder* folder = mUnk175C.CreateFolder("Quark");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddInt("AttackWaitTime", &mAttackWaitTime, 1, 999999, 1, 0, 0);
    folder->AddInt("GatheringBurstCount", &mGatheringBurstCount, 1, 999999, 1, 0, 0);
    folder->AddInt("DownCount", &mDownCount, 1, 999999, 1, 0, 0);
    folder->AddInt("StundUpDamageCount", &mStundUpDamageCount, 1, 999999, 1, 0, 0);
    folder->AddInt("AttakedInStick", &mAttakedInStick, 1, 999, 1, 0, 0);
    folder->AddFloat("ShortRange", &mShortRange, 0.0f, 9999.0f, 0.01f, 0, 0);
    folder->AddFloat("MiddleRange", &mMiddleRange, 0.0f, 9999.0f, 0.01f, 0, 0);
    folder->AddFloat("LongRange", &mLongRange, 0.0f, 9999.0f, 0.01f, 0, 0);
    folder->AddFloat("SwordDirectionLine", &mSwordDirectionLine, 0.0f, 1000.0f, 0.01f, 0, 0);
    folder->AddInt("SwordThrowTime", &mSwordThrowTime, 0, 999999, 1, 0, 0);
    folder->AddFloat("ShockExpandSonicWave", &mShockExpandSonicWave, 0.0f, 100.0f, 0.01f, 0, 0);
}

void EnemyQuarkSecond::fn_803449AC() {
    BattleTask::HateStruct* hate = BattleTask::GetInstance()->GetHateStruct(this);
    if (mUnk14C8 && !PlayerManager::GetInstance()->GetHead()->mUnk12A4_10) {
        for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
            int index = hate->fn_80108378(player);
            if (player == mUnk14C4) {
                hate->mUnk128[index] = 100.0f;
            } else {
                hate->mUnk128[index] = 0.0f;
            }
        }
    } else {
        for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
            hate->mUnk128[hate->fn_80108378(player)] = 1.0f;
        }
    }
}

int EnemyQuarkSecond::IsAttackingFrame() const {
    if (mUnk14B0 != 0) {
        switch (mActionMode) {
        case 6:
            return mModel.GetMotionFrame(0) >= 23.0f && mModel.GetMotionFrame(0) <= 24.0f;
        case 7:
            return mModel.GetMotionFrame(0) >= 43.0f && mModel.GetMotionFrame(0) <= 45.0f;
        case 9:
            return mModel.GetMotionFrame(0) >= 61.0f && mModel.GetMotionFrame(0) <= 63.0f;
        case 10:
            return mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) <= 9.0f;
        }
    }
    return false;
}

void EnemyQuarkSecond::fn_80344BB4() {
    GameTask* task = GameTask::GetInstance();
    if (task->mCamera.mTarget != 0) {
        task->mCamera.mTarget = 0;
        task->mCamera.mUnk46C.mState = 0;
        task->mCamera.mAttention.mEnable = false;
    }
}

int EnemyQuarkSecond::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                         const atn::Vector3& a, const atn::Vector3& b) const {
    return mUnk14BC == 1 ? 3 : 0;
}

int EnemyQuarkSecond::GetAttackedSpecialType(CharaTask* attacker) {
    if (mUnk14BC == 2 && attacker->mType == 0) {
        return 9;
    }
    return 0;
}

void EnemyQuarkSecond::StartAttackedSpecialType(int type, CharaTask* attacker) {
    atn::Vector3 direction = mPosition - attacker->mPosition;
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    if (type == 9) {
        fn_80341E14();
        SetControlMode(3);
        mActionMode = 17;
        fn_8034441C(482, 0, 1.0f);
        fn_80232B7C(0, 0);
        atn::EffectManager::GetInstance()->PlayEfp(mUnk1674, &mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                                   atn::Vector3(0.0f, 0.0f, 0.0f), 1.0f);
        mThird->fn_80354110();
    }
}

void EnemyQuarkSecond::fn_80344DF4() {
    mUnk16B4 = true;
    SetUnkJ(1);
    fn_8016E4C4(0);
    mProtectors[0]->SetUnk3DC_80(0);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotion(0, 366, 0.0f, 0, 1, 0.1f, 1);
    mModel.SetMotionSpeed(0, 0.05f);
}

// A place behind this enemy, or around it if a wall is there.
atn::Vector3 EnemyQuarkSecond::GetKagenuiTargetPosition(const CharaTask* a) const {
    atn::Vector3 position = mPosition;
    atn::Vector3 direction = mPosition - a->mPosition;
    if (direction.GetSquareLength() > 0.001f) {
        direction.fn_800F7FF0();
    } else {
        direction.Set(0.0f, 0.0f, 1.0f);
    }
    float distance = 25.0f;
    atn::Vector3 result = position - direction * distance;
    atn::ColliEntry entry;
    for (unsigned int i = 0; i < 8; i++) {
        atn::Vector3 offset = direction * atn::RotMatrix('y', (float)M_PI * i / 4.0f);
        atn::Vector3 start = position;
        start.y += 5.0f;
        atn::Vector3 end = start - offset * (5.0f + distance);
        if (!atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
            result = position - offset * distance;
            break;
        }
    }
    return result;
}

float EnemyQuarkSecond::GetKagenuiCameraAddScale() const {
    return 0.7f;
}

EnemyQuarkSecond::~EnemyQuarkSecond() {}
