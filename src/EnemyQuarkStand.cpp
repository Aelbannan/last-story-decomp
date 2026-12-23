#include "EnemyQuarkStand.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <boost/bind.hpp>
#include <boost/tokenizer.hpp>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Bullet.h"
#include "Config.h"
#include "GameTask.h"
#include "GimmickManager.h"
#include "HomingBullet.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "Event/CommonData.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/ColliCapsule.h"
#include "atn/ColliSphere.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/Keyboard.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "chr/ControlBase.h"
#include "chr/ControlDamage.h"
#include "chr/ControlExtern.h"
#include "chr/ControlStickByQuark.h"
#include "db/EquipParam.h"
#include "db/Skill.h"
#include "gmk/SparkCube.h"
#include "gs/NpcSetPoint.h"

// Camera animation inside an xsca file; the real type is unknown.
struct XscaCamera {
    unsigned char mUnk00[0x14];  // +0x00, unknown
    float mEndFrame;             // +0x14, read at 0x8034E6C8; the name is descriptive
};


// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80063D3C(atn::DrawHelper* helper, const atn::Vector3& position, unsigned int color, float radius, float height);
// Keeps the model above the ground by the height of a node.
void fn_80099E9C(atn::Model* model, const char* node, float offset, const char* name);
const atn::EffFile* fn_800EFD04(int id);  // effect of a bullet
int fn_800EFDA0(int id);
float fn_8010B250(BattleTask* battle, int a, int b);
void fn_80192FB4(chr::ControlBase* control);
void fn_8023A108(atn::EffectManager* manager, const atn::EfpFile* key, int group, int num);
void fn_8023A254(atn::EffectManager* manager, const atn::EfpFile* key, int group, float speed);
void fn_80276AE4(atn::EffectManager* manager, const atn::EfpFile& efp, const atn::ModelBase* model,
                 const atn::Vector3& position, const atn::Vector3& rotation, float scale, int a, int b, int c);
atn::Keyboard* fn_802A49BC();
int fn_802A4968(atn::Keyboard* keyboard, int port, int code);  // is the key down since this frame
void fn_80392D2C(GameCamera* camera, const atn::Camera* start, float step);  // starts at another camera

void fn_800CF45C(atn::SoundManager* manager, int frame, int a);
void fn_803E3384(GameUI* ui);  // takes over the button help and clears it
void fn_803EAF60(GameVoice* voice, int a);
void fn_803EBAC8(GameVoice* voice, int a, int b);
// Adds an item to the inventory.

// Camera animation: the object of a file by its number and the values of its curves at a frame.
XscaCamera* fn_805BDCC0(atn::XscaData* data, unsigned int index);
void fn_805BF414(XscaCamera* anim, atn::Vector3* result, int x, int y, int z, float frame);
float fn_805BF208(XscaCamera* anim, int curve, float frame);
}

static inline float RandF(float min, float max) {
    return min + (max - min) * (rand() / 32767.0f);
}

static inline atn::Vector3 Cross(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 result;
    PSVECCrossProduct((const Vec*)&a, (const Vec*)&b, (Vec*)&result);
    return result;
}

// Has the motion reached a frame.
inline bool EnemyQuarkStand::IsMotionFrame(float frame) const {
    bool result = false;
    if (mModel.GetMotionFrame(0) >= frame) {
        result = true;
    }
    return result;
}

EnemyQuarkStand::EnemyQuarkStand(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14B4(0), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mManamia(0),
      mSonicSkill(0), mHoneSlashSkill(0), mMode(0), mUnk15D0(0), mUnk15D4(0), mUnk15D8(0), mUnk16D8(false),
      mUnk16DC(0.0f), mUnk17E4(0), mUnk17E8(0), mUnk17F0(0), mDownCount(150), mStundUpDamageCount(10), mUnk1804(0),
      mUnk1808(false), mUnk1809(false), mUnk180A(false), mUnk180B(false), mUnk1814(0), mGatheringBurstCount(15),
      mUnk1CB8(0), mUnk1CBC(0), mDebugDisp(0), mShockExpandSonicWave(8.0f), mUnk1CCC(300.0f), mAttakedInStick(10),
      mSwordDirectionLine(150.0f), mSwordThrowTime(30) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_enemy_quark_stand.csv");
    Event::String userData(point->mUserData);
    boost::tokenizer<boost::char_separator<char> > tokens(userData, boost::char_separator<char>(";"));
    for (boost::tokenizer<boost::char_separator<char> >::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        }
    }
    Event::String fileName(path + name);
    mUnk180C.VFunc01(fileName.c_str());
    mUnk1624.LoadRequest("ef_bs072f.efp");
    mUnk1630.LoadRequest("ef_bs070d.efp");
    mUnk163C.LoadRequest("ef_bs070a.efp");
    mUnk1648.LoadRequest("ef_bs070e_01.eff");
    mUnk16C0.LoadRequest("ef_bs058a.efp");
    mUnk16CC.LoadRequest("ef_bs058c.efp");
    mUnk17D8.LoadRequest("ef_bs051b.eff");
    mUnk1618.LoadRequest("ef_bd008b.efp");
    mUnk1690.LoadRequest("ef_bd009a.efp");
    mUnk169C.LoadRequest("ef_bd009b.efp");
    mUnk16A8.LoadRequest("ef_bs078c.efp");
    mUnk16B4.LoadRequest("ef_bs080a.efp");
    mUnk1CAC.LoadRequest("ef_bs049e.efp");
    mUnk1704.VFunc01("/camera/battle/cm000_em211_00.xsca");
    mUnk170C.VFunc01("/camera/battle/cm000_em211_01.xsca");
    mUnk17F4 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_direction_l.d2a", 0);
    mUnk17F4->SetTaskPause(1);
    mUnk17F8 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_direction_r.d2a", 0);
    mUnk17F8->SetTaskPause(1);
    GameTask::GetInstance()->SetGlobalFlag(101, 1, 0);
    GameTask::GetInstance()->SetGlobalFlag(104, 1, 0);
    mColliCapsule.SetEnable(false);
    mUnk160C.Set(0.0f, 0.0f, 0.0f);
    mUnk12AA_08 = 1;
    mUnk12A4_01 = 0;
}

EnemyQuarkStand::Unk14C8::Unk14C8()
    : mUnk00(0), mUnk04(0), mUnk0C(), mUnk30(0), mUnk34(0), mUnk38(0), mUnk3C(0.0f), mUnk40(0), mUnk44(0.0f),
      mUnk48() {}

// Reads numbers up to the first 0.
void EnemyQuarkStand::fn_803458EC(std::vector<int>& table, atn::Csv& csv) {
    while (int value = atn::atoi(csv.GetNextCell())) {
        table.push_back(value);
    }
}

bool EnemyQuarkStand::Query() {
    if (!IsLoading() && !mUnk1624.IsLoading() && !mUnk1630.IsLoading() && !mUnk163C.IsLoading() &&
        !mUnk1648.IsLoading() && !mUnk16CC.IsLoading() && !mUnk16C0.IsLoading() && !mUnk17D8.IsLoading() &&
        !mUnk1704.IsLoading() && !mUnk170C.IsLoading() && !mUnk180C.IsLoading() && !mUnk1618.IsLoading() &&
        !mUnk1690.IsLoading() && !mUnk169C.IsLoading() && !mUnk16A8.IsLoading() && !mUnk16B4.IsLoading() &&
        !mUnk1CAC.IsLoading() && IsChildTaskAllQueried()) {
        fn_80353370();
        AddUnk54C(0x200);
        fn_80288E30(0.03f);
        fn_80099E9C(&mModel, "hips", 4.3f, "em211");
        mUnk17F4->SetTaskPause(0);
        mUnk17F4->FreezeTask();
        mUnk17F8->SetTaskPause(0);
        mUnk17F8->FreezeTask();
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10015;
        mStatus.mUnk18 |= 0x40C208;
        mStatus.mUnk18 |= 0x3880400;
        GameScene* scene = GameTask::GetInstance() ? GameTask::GetInstance()->GetScene() : 0;
        if (mUnk180C.GetBuffer() != 0 && scene != 0) {
            atn::Csv csv(mUnk180C.GetBuffer(), mUnk180C.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "Manamia") == 0) {
                    int id = atn::atoi(csv.GetNextCell());
                    mManamia = PlayerManager::GetInstance()->FindByField58(id);
                } else if (strcmp(cell, "ShockExpandSnicWave") == 0) {
                    mShockExpandSonicWave = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "AttackWaitTime") == 0) {
                    mAttackWaitTime = atn::atoi(csv.GetNextCell());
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
                    fn_803458EC(mRangeTable[0][0], csv);
                } else if (strcmp(cell, "MiddleRangeTableMode1") == 0) {
                    fn_803458EC(mRangeTable[0][1], csv);
                } else if (strcmp(cell, "LongRangeTableMode1") == 0) {
                    fn_803458EC(mRangeTable[0][2], csv);
                } else if (strcmp(cell, "ShortRangeTableMode2") == 0) {
                    fn_803458EC(mRangeTable[1][0], csv);
                } else if (strcmp(cell, "MiddleRangeTableMode2") == 0) {
                    fn_803458EC(mRangeTable[1][1], csv);
                } else if (strcmp(cell, "LongRangeTableMode2") == 0) {
                    fn_803458EC(mRangeTable[1][2], csv);
                } else if (strcmp(cell, "ShortRangeTableMode3") == 0) {
                    fn_803458EC(mRangeTable[2][0], csv);
                } else if (strcmp(cell, "MiddleRangeTableMode3") == 0) {
                    fn_803458EC(mRangeTable[2][1], csv);
                } else if (strcmp(cell, "LongRangeTableMode3") == 0) {
                    fn_803458EC(mRangeTable[2][2], csv);
                } else if (strcmp(cell, "LaserSkillID") == 0) {
                    mLaserSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "LaserExplodeSkillID") == 0) {
                    mLaserExplodeSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "TackleSkillID") == 0) {
                    mTackleSkill[0] = db::GetSkill(atoi(csv.GetNextCell()));
                    mTackleSkill[1] = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SonicSkillID") == 0) {
                    mSonicSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "HomingSkillID") == 0) {
                    mHomingSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "AttackSkill") == 0) {
                    mAttackSkill[0] = db::GetSkill(atoi(csv.GetNextCell()));
                    mAttackSkill[1] = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "StickSkill") == 0) {
                    mStickSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "HoneSlashSkill") == 0) {
                    mHoneSlashSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "BurstSkill") == 0) {
                    mBurstSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "ThunderSkill") == 0) {
                    mThunderSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "RainSkill") == 0) {
                    int i = 0;
                    while (int id = atn::atoi(csv.GetNextCell())) {
                        mRainSkill[i] = db::GetSkill(id);
                        i++;
                    }
                }
            } while (csv.NextLine());
        }
        if (mSonicSkill != 0) {
            mStatus.SetSkillPack(3, SkillPack(mSonicSkill->mId));
        }
        return true;
    }
    return false;
}

void EnemyQuarkStand::LoopExecute() {
    if (mUnk1809) {
        if (mModel.GetMotionFrame(0) >= 110.0f) {
            fn_8016E4C4(1);
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk1809 = false;
                SetUnkJ(0);
                fn_8034F41C();
            }
        }
        Update();
        fn_803470F0();
        return;
    }
    if (mUnk16D8) {
        fn_8035223C();
    }
    fn_803524E4();
    fn_803526A8();
    mUnk500.x = 0.01f;
    mUnk500.y = 0.01f;
    mUnk500.z = 1.0f;
    mUnk14B8++;
    mUnk14C0++;
    mUnk14B0 = mAIData.mTarget;
    fn_8035359C();
    if (mUnk14B0 == 0) {
        mAIData.mTarget = mUnk14B0 = PlayerManager::GetInstance()->fn_8000DCF4();
    }
    fn_80352EA4();
    if (GameTask::GetInstance()->GetLocalFlag(140)) {
        if (mActionMode == 15) {
            SetControlMode(3);
            fn_803524AC(62, 1, 1.0f);
            mModel.SetMotionBlend(0, 1.0f);
            mUnk14B4 = 1;
            mUnk14B8 = 0;
        } else {
            SetControlMode(3);
            fn_8034F41C();
            fn_8034F384();
            fn_80353EE4();
            fn_80353F0C();
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                 player = player->GetNext()) {
                if (player->GetUnk560() == 0x53 && player->IsUnkD()) {
                    player->fn_8015ECC4();
                }
            }
        }
        GameTask::GetInstance()->SetLocalFlag(140, 0);
    }
    if (mStatus.GetHPRate() < 0.5f) {
        mMode = 2;
    } else if (mStatus.GetHPRate() < 0.8f) {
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
    PlayerTask* leader = PlayerManager::GetInstance()->fn_8000DCF4();
    if (!mUnk1808 && leader->GetPosition().y >= 25.0f) {
        mUnk1808 = true;
    }
    int isLook = 0;
    if (mAIData.mUnkC0 == 0 || mUnk14B0 == 0) {
        if (mActionMode == 13) {
            fn_8034DE90();
        } else {
            SetControlMode(3);
            SetUnk1454(1);
        }
    } else {
        if (mUnk14B0 != 0) {
            switch (mActionMode) {
            case 6:
                fn_80348FF4();
                break;
            case 7:
                fn_803494AC();
                break;
            case 8:
                fn_80349BA0();
                break;
            case 9:
                fn_8034A194();
                break;
            case 10:
                fn_8034A644();
                break;
            case 11:
                fn_8034AE48();
                isLook = 1;
                break;
            case 12:
                fn_8034B8CC();
                isLook = 1;
                break;
            case 13:
                fn_8034DE90();
                break;
            case 14:
                fn_8034E898();
                break;
            case 15:
                fn_8034EA50();
                break;
            case 16:
                fn_8034ECE8();
                break;
            case 18:
                fn_8034C714();
                isLook = 1;
                break;
            case 19:
                fn_8034CF48();
                isLook = 1;
                break;
            case 20:
                fn_8034DA0C();
                isLook = 1;
                break;
            default:
                fn_80348568();
                fn_80346D8C();
                isLook = 1;
                break;
            }
        }
        SetUnk1454(mActionMode < 6 || mActionMode > 13);
        MapTask* map = GameTask::GetInstance()->GetCurrentMap();
        int level = mPosition.y - PlayerManager::GetInstance()->fn_8000DCF4()->GetPosition().y > 20.0f ? 3 : 1;
        if (level != map->GetUnk0E0()) {
            map->fn_804A04AC(level, 15, -1, 0);
            map->SetUnk0E8(level);
        }
    }
    fn_8014C540();
    Update();
    fn_803470F0();
    fn_80352C3C(100, 45.0f, 2 * (float)M_PI, isLook);
    if (mActionMode == 12 && mUnk14B4 == 1 && mUnk17E4 != 0 && !mUnk17EC) {
        mUnk17E4->fn_80144710();
        mUnk17E4->GetModel()->fn_8000D430(atn::Model::MotionCallback());
        mUnk17E4->fn_80148B38(10.0f);
    }
    if (mDebugDisp) {
        if (fn_802A4968(fn_802A49BC(), 0, 'L')) {
            fn_8034F53C();
        }
        if (fn_802A4968(fn_802A49BC(), 0, 'D')) {
            fn_8034F788();
        }
        if (fn_802A4968(fn_802A49BC(), 0, 'M')) {
            fn_80350F64();
        }
        if (fn_802A4968(fn_802A49BC(), 0, 'H')) {
            fn_803520D8();
            mStatus.mHP = 1.0f;
        }
    }
}

void EnemyQuarkStand::Damaged(AttackInfo& info, int a) {
    if (mUnk1809) {
        return;
    }
    info.mUnk10 *= 0.0f;
    info.mUnk50 |= 0x10;
    if (mUnk14BC == 1) {
        return;
    }
    info.mUnk40 = 0;
    fn_80151448(info);
    DamagedSub(info);
}

void EnemyQuarkStand::DamagedSub(AttackInfo& info) {
    if (mActionMode == 15) {
        if (info.mAttacker != 0 && info.mAttacker->mType == 0) {
            mUnk1804++;
        }
    } else if (mActionMode == 12) {
        mUnk17E8++;
    }
    switch (mUnk14BC) {
    case 0:
        mUnk1814++;
        if (mStatus.mHP <= 0.0f) {
            mUnk14BC = 1;
            fn_80353EE4();
            mStatus.mHP = 1.0f;
            mStatus.ClearCondition(0x20);
            fn_8034F384();
            SetControlMode(3);
            mActionMode = 16;
            fn_803524AC(56, 0, 0.25f);
            mUnk14BC = 1;
            if (!GameTask::GetInstance()->GetLocalFlag(201)) {
                GameTask::GetInstance()->SetLocalFlag(201, 1);
            }
            GameTask::GetInstance()->SetGlobalFlag(905, 1, 0);
            mUnk14A8_04 = 0;
            atn::SE::Play("SE_DG040_109", 1.0f, 0, -1);
        } else if (info.mSkill->mId == 6033) {
            fn_8034F384();
            SetControlMode(3);
            mActionMode = 15;
            fn_803524AC(61, 0, 1.0f);
            fn_80353EE4();
            fn_80353F0C();
            mUnk574.y = 0.0f;
        }
        break;
    case 1:
        if (mStatus.mHP < 1.0f) {
            mStatus.mHP = 1.0f;
            mStatus.ClearCondition(0x20);
        }
        break;
    }
}

// Distance of a position from mUnk160C without the height.
inline float EnemyQuarkStand::GetCenterDistance(const atn::Vector3& position) const {
    return (position - mUnk160C).fn_801C3910();
}

// Chooses the next action.
void EnemyQuarkStand::fn_80346D8C() {
    if (mUnk14B0 == 0) {
        return;
    }
    atn::Vector3 position = mUnk14B0->GetPosition();
    float distance = (mPosition - position).fn_801C3910();
    int action = 0;
    if (mUnk17E4 != 0) {
        action = 12;
    } else if (mUnk14C0 >= mAttackWaitTime && rand() % 8 == 0) {
        if (GetCenterDistance(mPosition) >= 380.0f) {
            action = rand() % 2 == 0 ? 4 : 6;
        } else if (distance <= mShortRange) {
            mUnk15D0 = MIN(mUnk15D0, (int)mRangeTable[mMode][0].size() - 1);
            action = mRangeTable[mMode][0][mUnk15D0];
            mUnk15D0 = (mUnk15D0 + 1) % mRangeTable[mMode][0].size();
        } else if (distance <= mMiddleRange) {
            mUnk15D4 = MIN(mUnk15D4, (int)mRangeTable[mMode][1].size() - 1);
            action = mRangeTable[mMode][1][mUnk15D4];
            mUnk15D4 = (mUnk15D4 + 1) % mRangeTable[mMode][1].size();
        } else {
            mUnk15D8 = MIN(mUnk15D8, (int)mRangeTable[mMode][2].size() - 1);
            action = mRangeTable[mMode][2][mUnk15D8];
            mUnk15D8 = (mUnk15D8 + 1) % mRangeTable[mMode][2].size();
        }
    }
    fn_8034701C(action);
}

void EnemyQuarkStand::fn_8034701C(int action) {
    switch (action) {
    case 1:
        fn_80350070();
        break;
    case 2:
        fn_80350464();
        break;
    case 3:
        fn_8035083C();
        break;
    case 10:
        fn_8034F788();
        break;
    case 5:
        fn_8034F53C();
        break;
    case 6:
        fn_8034FB50();
        break;
    case 12:
        fn_80351480(1);
        break;
    case 4:
        fn_80350F64();
        break;
    case 7:
        if (!mUnk180A) {
            fn_80351480(0);
        }
        break;
    case 8:
        if (!mUnk180A) {
            fn_80351480(1);
        }
        break;
    case 9:
        fn_803519C4();
        break;
    }
    mUnk180A = mActionMode == 19;
}

// Moves the collision capsule in front of the character.
void EnemyQuarkStand::fn_803470F0() {
    atn::ColliCapsuleShape shape = mColliCapsule.mShape;
    shape.mStart = mUnk614 + fn_8014052C() * 10.0f;
    shape.mStart.y -= 10.0f;
    mColliCapsule.mShape = shape;
}

void EnemyQuarkStand::InitDamageSphere() {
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

void EnemyQuarkStand::UpdateDamageSphere() {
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

atn::Vector3 EnemyQuarkStand::GetTargetPosition(int a) const {
    return mDamageSpheres[0].mPosition;
}

// Walks to the target.
void EnemyQuarkStand::fn_80348568() {
    atn::Vector3 difference = mUnk14B0->GetPosition() - mPosition;
    difference.y = 0.0f;
    float distance = difference.fn_8000D3A4();
    int isFar = 1;
    if (distance < mShortRange && distance > 0.0f) {
        difference.fn_800F7FF0();
        if (difference.fn_801A03E8(fn_8014052C()) > 0.25881904f) {
            isFar = 0;
        }
    }
    if (isFar || mModel.GetMotionNo(0) == 20) {
        fn_80352938(0.1f);
        fn_803524AC(20, 1, 1.0f);
        mPosition += fn_8014052C() * 0.3f;
    } else {
        mUnk14C0++;
    }
}

// Direction and matrix of the laser, which starts at a position.
void EnemyQuarkStand::fn_803489F4(const atn::Vector3& position) {
    float distance = atn::Lerp(100.0f, 500.0f, MAX(0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 60.0f) / 20.0f)));
    atn::Vector3 target = mPosition + fn_8014052C() * distance;
    mUnk1654 = target - position;
    float scale = MAX(1.0f, mUnk1654.fn_8000D3A4() / 250.0f);
    mUnk1654.fn_800F7FF0();
    mUnk1660.SetIdentity();
    mUnk1660.Rotate(atn::fn_80011034(mUnk1654));
    mUnk1660.Scale(scale, scale, scale);
    mUnk1660.m[0][3] = position.x;
    mUnk1660.m[1][3] = position.y;
    mUnk1660.m[2][3] = position.z;
}

// Laser.
void EnemyQuarkStand::fn_80348FF4() {
    if (mUnk14B4 == 0) {
        fn_80352938(0.7f);
        if (mModel.GetMotionFrame(0) >= 56.0f) {
            fn_800F7FA0()->GroupClear(this, 1000, 1);
            fn_800F7FA0()->fn_800F7FA8(this, 1000);
            fn_80276AE4(fn_800F7FA0(), mUnk163C, &mModel, lbl_807C7030, lbl_807C7030, 1.0f, -1, -1, 1);
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) >= 58.9f) {
            atn::Vector3 position(0.0f, 0.0f, 20.0f);
            position.fn_80011410(*mModel.GetNodeMatrix("head"));
            fn_803489F4(position);
            fn_800F7FA0()->fn_800F7FA8(this, 1000);
            fn_800F7FA0()->PlayEx(&mUnk1648, -1, 5, &mUnk1660, 0, 0, 1.0f, 0, 0, -1, 1);
            atn::SE::Play("SE_EM211_009_2", 1.0f, 0, -1);
            mUnk1A24 = 0;
            mUnk1A20 = BattleTask::GetInstance()->GetHitId();
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 2) {
        if (mModel.GetMotionFrame(0) <= 80.1f) {
            atn::Vector3 position(0.0f, 0.0f, 20.0f);
            position.fn_80011410(*mModel.GetNodeMatrix("head"));
            fn_803489F4(position);
            Bullet* bullet = BattleTask::GetInstance()->fn_801010A0();
            if (bullet != 0) {
                BulletParam param;
                param.mUnk00 = fn_8010B250(BattleTask::GetInstance(), mLaserSkill->mUnk3C, 0);
                param.mEff = fn_800EFD04(mLaserSkill->mUnkB0);
                param.mUnk08 = fn_800EFDA0(mLaserSkill->mUnkB0);
                param.mSkill = mLaserSkill;
                param.mUnk10 = 0;
                param.mUnk14 = 0.0f;
                bullet->fn_8010EE78(param, position, mUnk1654, this, mUnk590, 0, -1.0f);
            }
            float distance =
                atn::Lerp(100.0f, 500.0f, MAX(0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 60.0f) / 20.0f)));
            atn::Vector3 target = mPosition + fn_8014052C() * distance;
            if (!mUnk181C.full()) {
                Unk1820 point;
                point.mUnk00 = 25.0f;
                point.mUnk04 = target;
                mUnk181C.push_back(point);
            }
        } else {
            fn_800F7FA0()->GroupClear(this, 1000, 1);
            mUnk14B4++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

// Jumps and comes down with a shock wave.
void EnemyQuarkStand::fn_803494AC() {
    if (mUnk14B4 == 0) {
        fn_8034C060(1);
        mPosition.y = MIN(90.0f, 5.0f + mPosition.y);
        if (mModel.GetMotionNo(0) == 321) {
            mUnk14B4++;
            fn_803524AC(363, 0, 1.0f);
            fn_80232B7C(this, 1002);
            atn::EffectManager::instance_->PlayEfp(mUnk16C0, &mModel, 1.0f);
            mUnk14B8 = 0;
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk14B8 >= mSonicSkill->mUnkC0) {
            mUnk14B4++;
            mModel.SetMotion(0, 365, 0.0f, 0, 0, 0.1f, 1);
            atn::EffectManager::instance_->GroupClear(this, 1002, 0);
            fn_80232B7C(this, 1001);
            atn::EffectManager::instance_->PlayEfp(mUnk16CC, &mModel, 1.0f);
        }
        mPosition.y = MIN(90.0f, 5.0f + mPosition.y);
        if (mModel.GetMotionNo(0) == 363 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 364, 1.0f, 1, 0, 0.1f, 1);
        }
    } else if (mUnk14B4 == 2) {
        mPosition.y = atn::Lerp(90.0f, 0.0f, MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 45.0f) / 4.0f)));
        GameTask* task = GameTask::instance_;
        if (mModel.GetMotionFrame(0) >= 49.0f) {
            atn::Vector3 start(0.0f, 0.0f, 90.0f);  // not used
            mUnk14B4++;
            task->SetShake(10, 7.0f, 8.0f);
            atn::Vector3 offset(0.0f, 0.0f, 65.0f);
            offset.fn_80011410(atn::EulerMatrix(mRotation));
            mUnk16D8 = true;
            mUnk16EC = BattleTask::GetInstance()->GetHitId();
            mUnk16E0 = mPosition + offset;
            mUnk16E0.y = 0.0f;
            mStatus.mUnk228 = 0.0f;
            atn::SE::Play("SE_EM211_010", 1.0f, 0, -1);
        }
    } else {
        mPosition.y = atn::Lerp(90.0f, 0.0f, MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 45.0f) / 4.0f)));
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_8034F41C();
            mPosition.y = 0.0f;
        }
    }
}

// Fires homing bullets at every player.
void EnemyQuarkStand::fn_80349BA0() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) >= 35.0f) {
            atn::static_vector<CharaTask*, 8> targets;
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
            for (int i = 0; i < 8; i++) {
                CharaTask* target = targets[i % targets.size()];
                atn::Vector3 direction(0.0f, 1.0f, 0.0f);
                atn::Vector3 rotation(0.0f, mRotation.y, (float)M_PI * ((i + 0.5f) / 8.0f) - (float)M_PI / 2.0f);
                direction.fn_80011410(atn::EulerMatrixYXZ(rotation));
                atn::Vector3 position = mModel.GetNodeMatrix("spine")->GetTranslation();
                HomingParam param;
                param.mTarget = target;
                param.mUnk18 = 12.0f;
                param.mUnk04 = 0.3f;
                param.mUnk0C = 8.0f;
                param.mUnk14 = 300.0f;
                param.mUnk10 = 0.62831855f;
                param.mHitId = BattleTask::GetInstance()->GetHitId();
                BattleTask::GetInstance()->Throw(this, mHomingSkill, position, direction, &param, 0x104, 0, 0.0f, 1.0f);
            }
            atn::SE::Play("SE_EM211_012", 1.0f, 0, -1);
            mUnk14B4++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

void EnemyQuarkStand::fn_8034A194() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) < 15.0f) {
            fn_80352938(1.0f);
        }
        if (mModel.GetMotionFrame(0) >= 21.0f) {
            BattleTask::GetInstance()->Attack(this, mAttackSkill[1], BattleTask::GetInstance()->GetHitId(), 0.0f, 30,
                                              -1);
            GameTask::GetInstance()->SetShake(10, 1.0f, 1.0f);
            mUnk14B4++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

void EnemyQuarkStand::fn_8034A644() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) < 25.0f) {
            fn_80352938(1.0f);
        }
        if (mModel.GetMotionFrame(0) >= 33.0f) {
            BattleTask::GetInstance()->Attack(this, mAttackSkill[0], BattleTask::GetInstance()->GetHitId(), 0.0f, 30,
                                              -1);
            GameTask::GetInstance()->SetShake(10, 2.0f, 3.0f);
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) > 40.0f && mModel.GetMotionFrame(0) < 50.0f) {
            fn_80352938(1.0f);
        }
        if (mModel.GetMotionFrame(0) >= 61.0f) {
            BattleTask::GetInstance()->Attack(this, mAttackSkill[1], BattleTask::GetInstance()->GetHitId(), 0.0f, 30,
                                              -1);
            GameTask::GetInstance()->SetShake(10, 2.0f, 3.0f);
            mUnk14B4++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

// Sets where the attack moves to, on the ground.
inline void EnemyQuarkStand::SetWay(atn::Vector3 target) {
    mUnk15DC.mTarget = target;
    mUnk15DC.mTarget.y = 0.0f;
    mUnk15DC.mRotation = atn::fn_80011034(target - mPosition);
    mUnk15DC.mDirection = target - mPosition;
    mUnk15DC.mDirection.y = 0.0f;
    mUnk15DC.mDirection.fn_800F7FF0();
    mUnk15DC.mStart = mPosition;
    mUnk570 = 0.0f;
}

// Tackle.
void EnemyQuarkStand::fn_8034AE48() {
    if (mUnk14B4 == 0) {
        fn_80352938(1.0f);
        if (mModel.GetMotionFrame(0) >= 24.0f) {
            atn::Vector3 target = mUnk14B0->GetPosition();
            SetWay(target);
            atn::Vector3 offset(0.0f, 0.0f, 50.0f);
            offset.fn_80011410(atn::RotMatrix('y', mUnk15DC.mRotation.y));
            mUnk15DC.mTarget -= offset;
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 1) {
        float rate = MAX(0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 24.0f) / 6.0f));
        mPosition = atn::Lerp(mUnk15DC.mStart, mUnk15DC.mTarget, rate);
        if (mModel.GetMotionFrame(0) >= 30.0f) {
            BattleTask::GetInstance()->Attack(this, mTackleSkill[0], BattleTask::GetInstance()->GetHitId(), 0.0f, 30,
                                              -1);
            GameTask::GetInstance()->SetShake(10, 1.0f, 1.0f);
            mUnk15DC.mStart = mPosition;
            mUnk15DC.mTarget += fn_8014052C() * 10.0f;
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 2) {
        float rate = MAX(0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 30.0f) / 9.0f));
        mPosition = atn::Lerp(mUnk15DC.mStart, mUnk15DC.mTarget, rate);
        if (mModel.GetMotionFrame(0) >= 39.0f) {
            BattleTask::GetInstance()->Attack(this, mTackleSkill[1], BattleTask::GetInstance()->GetHitId(), 0.0f, 30,
                                              -1);
            GameTask::GetInstance()->SetShake(10, 1.0f, 1.0f);
            mUnk14B4++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

// Strikes the player on the sword.
void EnemyQuarkStand::fn_8034B8CC() {
    GameTask* game = GameTask::GetInstance();
    GameCamera* camera = &game->mCamera;
    if (mUnk14B4 == 0) {
        if (mUnk17E4 == 0) {
            fn_8034F41C();
        } else if (mModel.GetMotionFrame(0) >= 27.0f) {
            if (!(mUnk17E4->mCtrlMode == 6 && mUnk17E4->mUnk560 == 0x53)) {
                mUnk17E4->fn_8016C7D8(this);
            }
            fn_80192FB4(mUnk17E4->mControl.get());
            mUnk14B4++;
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk17E4 != 0 && mUnk17E4->mType == 0) {
            if (camera->mTarget == 0) {
                GameCamera::Param param = camera->mDefaultParam;
                param.mPitch = 0.2617994f;
                param.mAngleOfView = 0.9599311f;
                param.mLength = 25.0f;
                param.mOffsetY = 10.0f;
                camera->mTarget = this;
                camera->StartParamChange(param, 0.05f);
                atn::Vector3 position = mModel.GetNodeMatrix("rightarm")->GetTranslation();
                game->mCamera.fn_8026610C(position, false, 0.0f);
                mUnk180B = true;
            } else {
                camera->mTarget = this;
                camera->mAttention.mPosition = mModel.GetNodeMatrix("rightarm")->GetTranslation();
                mUnk180B = true;
            }
        }
        mModel.SetMotionSpeed(0, mModel.GetMotionFrame(0) < 60.0f ? 0.5f : 1.0f);
        fn_8023A254(atn::EffectManager::instance_, &mUnk16A8, 0, mModel.GetMotionSpeed(0));
        if (mModel.GetMotionFrame(0) >= 88.0f) {
            GameTask::GetInstance()->SetShake(10, 4.0f, 5.0f);
            if (mUnk17E4 != 0 && !mUnk17EC) {
                BattleTask::GetInstance()->Explode(this, mStickSkill, BattleTask::GetInstance()->GetHitId(),
                                               mUnk17E4->GetPosition() - fn_8014052C() * 0.5f, mRotation, 0.0f, 0, 30,
                                               -1, -1, 1.0f);
            }
            mUnk14B4++;
        }
    } else {
        fn_80353EE4();
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_8034F41C();
            fn_80353F0C();
        }
    }
    if (mUnk14B4 < 2 && mAttakedInStick <= mUnk17E8) {
        fn_8034F384();
        SetControlMode(3);
        mActionMode = 14;
        fn_803524AC(51, 0, 1.0f);
        fn_80353EE4();
        fn_80353F0C();
        mUnk17E8 = 0;
    }
}

// Moves to the target of mUnk15DC.
void EnemyQuarkStand::fn_8034C060(int isHorizontal) {
    float distance;
    if (isHorizontal) {
        distance = (mUnk15DC.mTarget - mPosition).fn_801C3910();
    } else {
        distance = (mUnk15DC.mTarget - mPosition).fn_8000D3A4();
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
        atn::Vector3 difference = mUnk15DC.mTarget - mPosition;
        difference.y = 0.0f;
        mUnk570 = MIN(limit, 0.2f * distance);
        difference.fn_800F7FF0();
        if (difference.fn_801A03E8(mUnk15DC.mDirection) < 0.0f) {
            mUnk570 = 0.0f;
        }
        if (IsMotionFrame(mModel.GetMotionEndFrame(0) - 8.0f)) {
            fn_8034F41C();
            return;
        }
    }
    if (mUnk570 > 0.5f) {
        fn_80352938(1.0f);
    }
    atn::Vector3 move = mUnk15DC.mDirection * mUnk570;
    mPosition += move;
}

// Flies up and lets bullets rain down.
void EnemyQuarkStand::fn_8034C714() {
    if (mUnk14B4 == 0) {
        mPosition.y += 120.0f / mModel.GetMotionEndFrame(0);
        fn_8034C060(1);
        if (mModel.GetMotionNo(0) == 321) {
            mUnk14B4++;
            mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
            atn::Vector3 position = mPosition + fn_8014052C() * 35.0f;
            position.y += 30.0f;
            mUnk1660 = atn::TransMatrix(position);
            mUnk1660.Scale(0.1f, 0.1f, 0.1f);
            fn_80232B7C(this, 1007);
            atn::EffectManager::instance_->PlayEx(&mUnk17D8, -1, 5, &mUnk1660, 0, 0, 1.0f, 0, 0, -1, 1);
            atn::SE::Play("SE_EM211_028", 1.0f, 0, -1);
        }
    } else if (mUnk14B4 == 1) {
        atn::Vector3 position = mPosition + fn_8014052C() * 35.0f;
        position.y += 30.0f;
        float scale = atn::Lerp(0.1f, 4.0f, mModel.GetMotionFrame(0) / 35.0f);
        if (mModel.GetMotionFrame(0) >= 35.0f) {
            scale = atn::Lerp(4.0f, 0.01f, (mModel.GetMotionFrame(0) - 35.0f) / 35.0f);
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                 player = player->GetNext()) {
                for (int i = 0; i < 4; i++) {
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
                atn::EffectManager::instance_->GroupClear(this, 1007, 0);
            }
        }
        mUnk1660 = atn::TransMatrix(position);
        mUnk1660.Scale(scale, scale, scale);
    } else if (mUnk14B4 == 2) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 1.0f) {
            mUnk14B4++;
            atn::EffectManager::instance_->GroupClear(this, 1007, 0);
            mModel.SetMotion(0, 321, 0.0f, 0, 0, 0.1f, 1);
        }
    } else {
        mPosition.y -= 120.0f / mModel.GetMotionEndFrame(0);
        if (mPosition.y < 0.0f) {
            mPosition.y = 0.0f;
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_8034F41C();
            mPosition.y = 0.0f;
        }
    }
}

// Jumps to the target of mUnk15DC.
void EnemyQuarkStand::fn_8034CF48() {
    fn_80352938(1.0f);
    float rate = MAX(0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 15.0f) / 25.0f));
    mPosition = atn::Lerp(mUnk15DC.mStart, mUnk15DC.mTarget, rate);
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 10.0f) {
        if (mUnk17E4 != 0) {
            fn_80350BF0();
        } else {
            fn_8034F41C();
        }
        mUnk14C0 = mAttackWaitTime;
    }
}

// Lightning strikes around this character and every player.
void EnemyQuarkStand::fn_8034D450() {
    Unk1A2C thunder;
    for (int i = 0; i < 4; i++) {
        atn::Vector3 offset(0.0f, 0.0f, RandF(50.0f, 100.0f));
        offset.fn_80011410(atn::RotMatrix('y', RandF(-(float)M_PI, (float)M_PI)));
        thunder.mUnk00 = mPosition + offset;
        thunder.mUnk0C = 20.0f + 30.0f * ((rand() % 1001) / 1000.0f);
        thunder.mUnk10 = 0;
        thunder.mUnk11 = mUnk1CBC++;
        if (!mUnk1A28.full()) {
            mUnk1A28.push_back(thunder);
        }
    }
    for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
        atn::Vector3 position = player->mPosition + player->fn_8014052C() * 0.1f;
        if (player->mType == 0 || player == mUnk14B0) {
            thunder.mUnk00 = position + player->fn_8014052C() * 0.1f;
            thunder.mUnk0C = 20.0f + 30.0f * ((rand() % 1001) / 1000.0f);
            thunder.mUnk10 = 0;
            thunder.mUnk11 = mUnk1CBC++;
            if (!mUnk1A28.full()) {
                mUnk1A28.push_back(thunder);
            }
        }
        for (int i = 0; i < 2; i++) {
            atn::Vector3 offset(RandF(-90.0f, 90.0f), 0.0f, RandF(-90.0f, 90.0f));
            thunder.mUnk00 = position + offset;
            thunder.mUnk0C = 20.0f + 30.0f * ((rand() % 1001) / 1000.0f);
            thunder.mUnk10 = 0;
            thunder.mUnk11 = mUnk1CBC++;
            if (!mUnk1A28.full()) {
                mUnk1A28.push_back(thunder);
            }
        }
    }
}

void EnemyQuarkStand::fn_8034DA0C() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) < 25.0f) {
            fn_80352938(0.3f);
        }
        if (mModel.GetMotionFrame(0) >= 60.0f) {
            mUnk14B4++;
            fn_8034D450();
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) >= 90.0f) {
            mUnk14B4++;
            fn_8034D450();
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

// Moves with another character, with a camera from a file.
void EnemyQuarkStand::fn_8034DE90() {
    int isEnd = 0;
    if (mUnk14B4 == 0) {
        if (mUnk16F0->mCtrlMode == 6 && mUnk16F0->mUnk560 == 0x89) {
            chr::ControlBase* control = mUnk16F0->mControl.get();
            if (control != 0 && control->VFunc19()) {
                mUnk14B4 = 1;
            }
        } else {
            isEnd = 1;
        }
    }
    if (mUnk1714) {
        XscaCamera* anim;
        if (mUnk16F4 != 2) {
            anim = fn_805BDCC0(mUnk1704.GetXsca(), 0);
        } else {
            anim = fn_805BDCC0(mUnk170C.GetXsca(), 0);
        }
        atn::Vector3 position;
        atn::Vector3 target;
        fn_805BF414(anim, &position, 1, 2, 3, mModel.GetMotionFrame(0));
        fn_805BF414(anim, &target, 7, 8, 9, mModel.GetMotionFrame(0));
        atn::Matrix3x4 matrix = atn::TransMatrix(mUnk16F4 != 2 ? mPosition : mUnk16F0->mPosition);
        matrix.RotateYXZ(atn::Vector3(0.0f, mRotation.y, 0.0f));
        position.fn_80011410(matrix);
        target.fn_80011410(matrix);
        GameCamera* gameCamera = &GameTask::GetInstance()->mCamera;
        atn::Camera camera = gameCamera->mCamera;
        camera.SetPosition(position);
        camera.SetTarget(target);
        float angle = atn::math::DegreeToRadian(fn_805BF208(anim, 0, mModel.GetMotionFrame(0)));
        float aspectRate = camera.mAspectRate;
        camera.SetAngleOfView(2.0f * (float)atan((float)tan(0.5f * angle) / aspectRate));
        camera.CalcMatrix();
        atn::RenderManager::instance_->SetCamera(camera);
        if (isEnd || mModel.GetMotionFrame(0) >= anim->mEndFrame) {
            fn_80392D2C(&GameTask::GetInstance()->mCamera, &camera, 0.05f);
            mUnk1714 = false;
        }
    }
    mRotation = mUnk16F8;
    if (mUnk16F4 == 2) {
        mModel.SetMotionSpeed(0, mUnk16F0->mModel.GetMotionSpeed(0));
        if (mModel.GetMotionFrame(0) >= 87.0f && !GameTask::GetInstance()->GetLocalFlag(136)) {
            GameTask::GetInstance()->SetLocalFlag(136, 1);
        }
    }
    if (isEnd || mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

// Falls until the ground.
inline void EnemyQuarkStand::Fall() {
    mUnk574.y += -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    mPosition.y += mUnk574.y;
    if (mPosition.y < 0.0f) {
        mPosition.y = 0.0f;
        mUnk574.y = 0.0f;
    }
}

void EnemyQuarkStand::fn_8034E898() {
    Fall();
    if (mUnk14B8 >= 150 || mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

// Is down.
void EnemyQuarkStand::fn_8034EA50() {
    Fall();
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_803524AC(62, 1, 1.0f);
            mUnk14B4++;
            mUnk14B8 = 0;
            mUnk1804 = 0;
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk14B8 >= mDownCount || mUnk1804 > mStundUpDamageCount) {
            fn_803524AC(63, 0, 1.0f);
            mUnk14B4++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8034F41C();
    }
}

// Falls down with an explosion and then waits for the player to come close.
void EnemyQuarkStand::fn_8034ECE8() {
    Fall();
    GameTask* game = GameTask::GetInstance();
    GameCamera* camera = &game->mCamera;
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) >= 10.0f) {
            mUnk14B4++;
            mUnk14B8 = 0;
            mModel.SetMotionSpeed(0, 0.2f);
            fn_80232B7C(this, 1006);
            atn::EffectManager::instance_->PlayEfp(mUnk1690, &mModel, 1.0f);
            PlayerTask* player = PlayerManager::GetInstance()->fn_8000DCF4();
            BattleTask::GetInstance()->Explode(player, db::GetSkill(1920), BattleTask::GetInstance()->GetHitId(),
                                               mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
            mManamia->mStatus.mUnk2FC = 1.0f;
        }
    } else if (mUnk14B4 == 1) {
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
            mUnk180B = true;
        } else {
            camera->mTarget = this;
            camera->mAttention.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
            mUnk180B = true;
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_803524AC(59, 1, 0.5f);
            mUnk14B8 = 0;
            mUnk14B4++;
        }
    } else {
        fn_80353EE4();
        PlayerTask* player = PlayerManager::GetInstance()->fn_8000DCF4();
        atn::Vector3 difference(player->mPosition.x - mPosition.x, 0.0f, player->mPosition.z - mPosition.z);
        float distance = difference.fn_8000D3A4();
        if (mUnk14B8 >= 1800 && distance < 80.0f) {
            int isEnabled = player->fn_8016DDB0(0);
            if (player->mCtrlMode == 6 && player->mUnk560 == 4) {
                isEnabled = 1;
            }
            difference.fn_800F7FF0();
            if (difference.fn_801A03E8(fn_8014052C()) < 0.0f) {
                isEnabled = 0;
            }
            if (isEnabled) {
                if (GameUI::instance_ != 0) {
                    GameUI::Unk764 help(6, 17);
                    help.mUnk18 = 1;
                    GameUI::instance_->mUnk764 = help;
                }
                if (fn_801231D0(&Config::instance_->mUnk48C, 0)) {
                    const db::Skill* skill = mHoneSlashSkill;
                    player->mPrevSkill = player->mSkill;
                    player->mSkill = skill;
                    player->SetProgramControl(new (MEMORY_TAG_3, "", "", 0)
                                                  chr::ControlThrustForQuarkStand(player, this, 2));
                    GameTask::GetInstance()->SetLocalFlag(111, 1);
                    fn_80351AB8(player, 2);
                    if (GameUI::instance_ != 0) {
                        fn_803E3384(GameUI::instance_);
                    }
                    if (atn::SoundManager::instance_ != 0) {
                        fn_800CF45C(atn::SoundManager::instance_, 90, 0);
                    }
                    if (GameVoice::instance_ != 0) {
                        fn_803EBAC8(GameVoice::instance_, 15, 0);
                        fn_803EAF60(GameVoice::instance_, 0);
                    }
                    atn::SE::Play("SE_DG040_107", 1.0f, 0, -1);
                    mAIData.mUnkC0 = 0;
                }
            }
        }
    }
}

// Clears the state of the action.
void EnemyQuarkStand::fn_8034F384() {
    mUnk14B4 = 0;
    mUnk14B8 = 0;
    mUnk14C0 = 0;
    mUnk17E8 = 0;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    atn::EffectManager::instance_->GroupClear(this, 1002, 1);
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
    atn::EffectManager::instance_->GroupClear(this, 1005, 1);
    atn::EffectManager::instance_->GroupClear(this, 1007, 1);
}

// Waits for the next action.
void EnemyQuarkStand::fn_8034F41C() {
    fn_8034F384();
    mUnk14C0 += 30 - rand() % 60;
    SetControlMode(3);
    mActionMode = 0;
    fn_803524AC(2, 1, 1.0f);
}

// Starts the laser.
void EnemyQuarkStand::fn_8034F53C() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 6;
    fn_80232B7C(this, 1000);
    fn_803524AC(327, 0, 1.0f);
    atn::EffectManager::instance_->PlayEfp(mUnk1630, &mModel, lbl_807C7030, lbl_807C7030, 1.0f);
    atn::Vector3 target = mUnk14B0->mModel.GetNodeMatrix("spine")->GetTranslation();
    atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
    mUnk1654 = target - position;
    mUnk1654.fn_800F7FF0();
    atn::SE::Play("SE_EM211_009_1", 1.0f, 0, -1);
}

// Starts the shock wave.
void EnemyQuarkStand::fn_8034F788() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 7;
    mUnk16DC = 0.0f;
    mUnk16D8 = false;
    fn_80353F0C();
    fn_803524AC(319, 0, 1.0f);
    atn::Vector3 target = mUnk160C;
    SetWay(target);
}

// The one of two points of the map that is farther from the player.
static inline atn::Vector3 GetFarPoint() {
    const GameScene::Point* point3 = GameTask::GetInstance()->GetScene()->FindPoint(3);
    const GameScene::Point* point4 = GameTask::GetInstance()->GetScene()->FindPoint(4);
    atn::Vector3 a = point3->mPosition;
    atn::Vector3 b = point4->mPosition;
    atn::Vector3 player = PlayerManager::GetInstance()->fn_8000DCF4()->mPosition;
    float distanceA = (a - player).fn_801C3910();
    float distanceB = (b - player).fn_801C3910();
    return distanceA < distanceB ? b : a;
}

// Starts the homing bullets at the point that is farther from the player.
void EnemyQuarkStand::fn_8034FB50() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 8;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_803524AC(333, 0, 0.7f);
    atn::Vector3 target = GetFarPoint();
    SetWay(target);
}

void EnemyQuarkStand::fn_80350070() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 9;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_803524AC(348, 0, 1.0f);
    atn::Vector3 target = mUnk14B0->GetPosition();
    SetWay(target);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(this, 0, 0, 1.0f, 10.0f);
    }
}

void EnemyQuarkStand::fn_80350464() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 10;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_803524AC(342, 0, 1.0f);
    atn::Vector3 target = mUnk14B0->GetPosition();
    SetWay(target);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(this, 0, 0, 1.0f, 10.0f);
    }
}

// Starts the tackle.
void EnemyQuarkStand::fn_8035083C() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 11;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_803524AC(322, 0, 1.0f);
    atn::Vector3 target = mUnk14B0->GetPosition();
    SetWay(target);
}

// Starts the attack against the player on the sword.
void EnemyQuarkStand::fn_80350BF0() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 12;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    fn_803524AC(330, 0, 1.0f);
    mModel.SetMotionFrame(0, 5.0f);
    mUnk14B0 = mUnk17E4;
    mAIData.mTarget = mUnk17E4;
    mUnk17EC = false;
    mUnk17F0 = rand() % 2;
    atn::Vector3 start = mUnk17E4->GetPosition();
    start.y += 5.0f;
    atn::Vector3 end = start;
    if (mUnk17F0 == 0) {
        end = start + Cross(mUnk15DC.mDirection.GetNormalize(), atn::Vector3(0.0f, 1.0f, 0.0f)) * 20.0f;
    } else {
        end = start - Cross(mUnk15DC.mDirection.GetNormalize(), atn::Vector3(0.0f, 1.0f, 0.0f)) * 20.0f;
    }
    if (atn::ColliList::GetInstance()->fn_8004ED34(0, start, end, 0x80000000, 0, 0)) {
        mUnk17F0 = !mUnk17F0;
    }
    fn_80232B7C(&mUnk16A8, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk16A8, &mModel, 1.0f);
    fn_8023A108(atn::EffectManager::instance_, &mUnk16A8, 0, 5);
}

// Starts the rain of bullets at the point that is farther from the player.
void EnemyQuarkStand::fn_80350F64() {
    fn_8034F384();
    SetControlMode(3);
    SetControlMode(3);
    mActionMode = 18;
    fn_803524AC(319, 0, 1.0f);
    atn::Vector3 target = GetFarPoint();
    SetWay(target);
}

// Starts the jump to a place before the target.
void EnemyQuarkStand::fn_80351480(int isShort) {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 19;
    fn_803524AC(323, 0, 1.5f);
    if (mUnk17E4 != 0) {
        mUnk14B0 = mUnk17E4;
    }
    float distance = isShort ? mShortRange - 10.0f : mLongRange - 10.0f;
    atn::Vector3 direction = mUnk160C - mUnk14B0->GetPosition();
    direction.y = 0.0f;
    if (direction.GetSquareLength() < 0.0001f) {
        direction = mUnk14B0->fn_8014052C();
    } else {
        direction.fn_800F7FF0();
    }
    atn::Vector3 target = mUnk14B0->GetPosition() + direction * distance;
    target.y = mUnk160C.y;
    SetWay(target);
    fn_80232B7C(&mUnk16B4, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk16B4, &mModel, 1.0f);
    fn_8023A254(atn::EffectManager::instance_, &mUnk16B4, 0, mModel.GetMotionSpeed(0));
}

// Starts the lightning.
void EnemyQuarkStand::fn_803519C4() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 20;
    fn_803524AC(324, 0, 1.0f);
    mUnk1CB8 = 0;
    mUnk1CBC = 0;
}

// Starts to move with another character and gives the equipment away.
void EnemyQuarkStand::fn_80351AB8(CharaTask* chara, int kind) {
    mUnk16F0 = chara;
    mUnk16F4 = kind;
    mUnk1714 = true;
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 13;
    if (kind == 2) {
        fn_803524AC(60, 0, 1.0f);
        mUnk16F8 = chara->mPosition - mPosition;
        mUnk16F8.y = 0.0f;
        mUnk16F8.fn_800F7FF0();
        atn::DirectionToRotation(mUnk16F8);
        atn::EffectManager::instance_->GroupClear(this, 1006, 1);
    } else {
        fn_803524AC(kind == 0 ? 55 : 54, 0, 1.0f);
        mUnk16F8 = chara->mPosition - mPosition;
        mUnk16F8.y = 0.0f;
        mUnk16F8.fn_800F7FF0();
        atn::DirectionToRotation(mUnk16F8);
    }
    mPosition.y = 0.0f;
    const Inventory::Equipment* equip = &Inventory::instance_->mEquipment[2];
    for (int i = 0; i < 2; i++) {
        const ArmsParam* weapon = fn_80206B14(0, equip->mWeapon[i].mNumber);
        if (weapon != 0) {
            Inventory::instance_->fn_804439FC(fn_80206BE4(weapon), 1, 1, 0, 0, 1, 0);
        }
    }
    for (int i = 0; i < 2; i++) {
        const EquipParam* armor = db::GetEquipParam(i, equip->mArmor[i].mNumber);
        if (armor != 0) {
            Inventory::instance_->fn_804439FC(db::GetItemIdByArmor(armor), 1, 1, 0, 0, 1, 0);
        }
    }
}

// Starts the end of the battle.
void EnemyQuarkStand::fn_803520D8() {
    fn_8034F384();
    SetControlMode(3);
    mActionMode = 16;
    fn_803524AC(56, 0, 0.25f);
    mUnk14BC = 1;
    if (!GameTask::GetInstance()->GetLocalFlag(201)) {
        GameTask::GetInstance()->SetLocalFlag(201, 1);
    }
    GameTask::GetInstance()->SetGlobalFlag(905, 1, 0);
    mUnk14A8_04 = 0;
    atn::SE::Play("SE_DG040_109", 1.0f, 0, -1);
}

// Shock wave: a circle of explosions that grows.
void EnemyQuarkStand::fn_8035223C() {
    atn::Vector3 offset(0.0f, 0.0f, mUnk16DC);
    float angle = mRotation.y;
    for (int i = 0; i < 180; i++) {
        angle += atn::math::DegreeToRadian(2.0f * i);
        angle = atn::NormalizeAngle(angle);
        offset.fn_80011410(atn::RotMatrix('y', angle));
        BattleTask::GetInstance()->Explode(this, mSonicSkill, mUnk16EC, mUnk16E0 + offset,
                                       atn::Vector3(0.0f, angle, 0.0f), 3.0f, 0, 30, -1, -1, 1.0f);
        if (mDebugDisp) {
            fn_80063D3C(atn::DrawHelper::instance_, mUnk16E0 + offset, 0xFF000000, mSonicSkill->mUnk58, 1000.0f);
        }
    }
    if (mUnk16DC >= mUnk1CCC) {
        atn::EffectManager::instance_->GroupClear(this, 1001, 0);
        mUnk16D8 = false;
    }
    mUnk16DC += mShockExpandSonicWave;
}

void EnemyQuarkStand::fn_803524AC(int motionNo, int loop, float speed) {
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, speed);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

// The points that the laser hit explode after a time.
void EnemyQuarkStand::fn_803524E4() {
    Unk1820* point = mUnk181C.begin();
    while (point != mUnk181C.end()) {
        if (point->mUnk00 > 0.0f) {
            point->mUnk00 -= atn::RenderConfig::instance_->GetFrameStep();
            if (point->mUnk00 <= 0.0f) {
                BattleTask::GetInstance()->Explode(this, mLaserExplodeSkill, mUnk1A20, point->mUnk04, lbl_807C7030,
                                                   0.0f, 0, 30, -1, -1, 1.0f);
                mUnk1A24++;
                if (mUnk1A24 % 4 == 0) {
                    atn::SE::Play("SE_MB003_003", point->mUnk04, 1.0f, 0, -1);
                    GameTask::GetInstance()->SetShake(3, 0.0f, 1.0f);
                }
            }
            point++;
        } else {
            mUnk181C.erase(point);
        }
    }
}

// The points of the lightning.
void EnemyQuarkStand::fn_803526A8() {
    Unk1A2C* thunder = mUnk1A28.begin();
    while (thunder != mUnk1A28.end()) {
        if (thunder->mUnk0C > 0.0f) {
            thunder->mUnk0C -= atn::RenderConfig::instance_->GetFrameStep();
            if (thunder->mUnk0C <= 20.0f && !thunder->mUnk10) {
                thunder->mUnk10 = 1;
                fn_80232B7C(&mUnk1CAC, thunder->mUnk11);
                atn::EffectManager::instance_->PlayEfp(mUnk1CAC, thunder->mUnk00, lbl_807C7030, 1.0f);
            }
            if (thunder->mUnk0C <= 0.0f) {
                atn::EffectManager::instance_->GroupClear(&mUnk1CAC, thunder->mUnk11, 1);
                BattleTask::GetInstance()->Explode(this, mThunderSkill, BattleTask::GetInstance()->GetHitId(),
                                               thunder->mUnk00, lbl_807C7030, 0.0f, 0, 30, -1, -1, 1.0f);
                mUnk1CB8++;
                if (mUnk1CB8 % 3 == 0) {
                    atn::SE::Play("SE_EM203_004", thunder->mUnk00, 1.0f, 0, -1);
                    GameTask::GetInstance()->SetShake(3, 0.0f, 1.0f);
                }
            }
            thunder++;
        } else {
            mUnk1A28.erase(thunder);
        }
    }
}

// Turns towards the target.
void EnemyQuarkStand::fn_80352938(float rate) {
    float angle = atn::fn_80011034(mUnk14B0->GetPosition() - mPosition).y;
    float difference = atn::NormalizeAngle(angle - mRotation.y);
    float limit = 12.0f * rate;
    float length = difference < 0.0f ? -difference : difference;
    limit = atn::math::DegreeToRadian(limit);
    if (length <= limit) {
        mModel.ClearMotion(1, 0.0f);
        mRotation.y = angle;
    } else if (difference <= 0.0f) {
        mRotation.y -= limit;
    } else {
        mRotation.y += limit;
    }
}

// Damages the gimmicks in front of this character.
void EnemyQuarkStand::fn_80352C3C(int damage, float range, float angle, int isBreak) {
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

void EnemyQuarkStand::fn_80352EA4() {
    mUnk17F4->FreezeTask();
    mUnk17F8->FreezeTask();
}

bool EnemyQuarkStand::GetWallSlashTarget(atn::Vector3& target) const {
    if (mUnk14BC == 1 && mActionMode == 16 && mUnk14B4 >= 2) {
        target = mModel.GetNodeMatrix("spine")->GetTranslation();
        return true;
    }
    return false;
}

boost::function<void()> EnemyQuarkStand::GetSpecialWallSlashFunc(CharaTask* chara) {
    if (mUnk14BC == 1) {
        GameTask::GetInstance()->SetLocalFlag(111, 1);
        fn_80351AB8(chara, 2);
        const db::Skill* skill = mHoneSlashSkill;
        chara->mPrevSkill = chara->mSkill;
        chara->mSkill = skill;
        if (atn::SoundManager::instance_ != 0) {
            fn_800CF45C(atn::SoundManager::instance_, 90, 0);
        }
        if (GameVoice::instance_ != 0) {
            fn_803EBAC8(GameVoice::instance_, 15, 0);
        }
        atn::SE::Play("SE_DG040_107", 1.0f, 0, -1);
        mAIData.mUnkC0 = 0;
        return boost::bind(&CharaTask::SetProgramControl, chara,
                           new (MEMORY_TAG_0, "", "", 0) chr::ControlThrustForQuarkStand(chara, this, 2));
    }
    return boost::function<void()>();
}

// Adds the values of this enemy to the debug menu.
void EnemyQuarkStand::fn_80353370() {
    atn::MindowsFolder* folder = mUnk1CC0.CreateFolder("Quark");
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

// Looks for a player that was knocked down and can be put on the sword.
void EnemyQuarkStand::fn_8035359C() {
    if (mUnk17E4 == 0) {
        if (mUnk14BC == 0 && mUnk14B0 != 0 && !mUnk14B0->mUnk12A4_10) {
            float nearest = 1.0e16f;
            for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                 player = player->GetNext()) {
                if (player->GetUnk560() != 0x17 || !player->IsUnkD()) {
                    continue;
                }
                if (GetCenterDistance(player->GetPosition()) >= 380.0f) {
                    continue;
                }
                if (mUnk14B0 == player) {
                    mUnk17E4 = player;
                    break;
                }
                if (atn::fn_80011220(player->GetPosition().y - mPosition.y) < 30.0f) {
                    float distance = (player->GetPosition() - GetPosition()).fn_801C3910();
                    if (distance < nearest) {
                        nearest = distance;
                        mUnk17E4 = player;
                    }
                }
            }
        }
        if (mUnk17E4 != 0 && mUnk17E4->mControl.get() != 0) {
            static_cast<chr::ControlKnockdown*>(mUnk17E4->mControl.get())
                ->SetUnk24(boost::bind(&CharaTask::fn_8016C7D8, mUnk17E4, this));
        }
    } else if (!(mUnk17E4->IsUnkD() && mUnk17E4->mCtrlMode == 6 &&
                 (mUnk17E4->mUnk560 == 0x53 || mUnk17E4->mUnk560 == 0x17))) {
        mUnk17E4 = 0;
    }
    BattleTask::HateStruct* hate = BattleTask::GetInstance()->GetHateStruct(this);
    if (mUnk17E4 != 0) {
        for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
            int index = hate->fn_80108378(player);
            if (player == mUnk17E4) {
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

int EnemyQuarkStand::IsAttackingFrame() const {
    if (mUnk14B0 != 0) {
        switch (mActionMode) {
        case 6:
            return mModel.GetMotionFrame(0) >= 23.0f && mModel.GetMotionFrame(0) <= 24.0f;
        case 7:
            return mModel.GetMotionFrame(0) >= 43.0f && mModel.GetMotionFrame(0) <= 45.0f;
        case 9:
            return mModel.GetMotionFrame(0) >= 61.0f && mModel.GetMotionFrame(0) <= 63.0f;
        case 11:
            return mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) <= 9.0f;
        }
    }
    return false;
}

// Gives the camera back.
void EnemyQuarkStand::fn_80353EE4() {
    if (mUnk180B) {
        GameTask* task = GameTask::GetInstance();
        task->mCamera.mTarget = 0;
        task->mCamera.mUnk46C.mState = 0;
        task->mCamera.mAttention.mEnable = false;
        mUnk180B = false;
    }
}

// Lets the player on the sword go.
void EnemyQuarkStand::fn_80353F0C() {
    if (mUnk17E4 != 0) {
        mUnk17E4->fn_8015ECC4();
        mUnk17E4 = 0;
    }
}

void EnemyQuarkStand::PlayModelEfp() {
    if (!IsVisible()) {
        return;
    }
    if (mUnk12A5_04) {
        return;
    }
    mModel.fn_8009373C("op_01_horn_l", 0);
    mModel.fn_8009373C("op_01_hornlight_l", 0);
    atn::EffectManager::instance_->mUnkB8 = 2;
    fn_80232B7C(mUnk121C.get(), 0);
    atn::EffectManager::instance_->PlayEfp(*mUnk121C, &mModel, 1.0f);
    atn::EffectManager::instance_->PlayEfp(mUnk1618, &mModel, 1.0f);
    atn::EffectManager::instance_->mUnkB8 = 0;
    mUnk12A5_04 = 1;
}

void EnemyQuarkStand::StopModelEfp(unsigned int a) {
    if (mUnk12A5_04) {
        atn::EffectManager::instance_->GroupClear(mUnk121C.get(), 0, a);
        mUnk12A5_04 = 0;
    }
}

// Starts the appearance.
void EnemyQuarkStand::fn_80354110() {
    mUnk1809 = true;
    fn_8016E4C4(0);
    mUnk54C |= 0x2000;
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotion(0, 481, 0.0f, 0, 1, 0.1f, 1);
    mModel.SetMotionSpeed(0, 0.01f);
}

atn::Vector3 EnemyQuarkStand::GetMeteorCameraTargetOffset(float a) const {
    atn::Vector3 result = mPosition + atn::Vector3(0.0f, 0.6f * mUnk5B4, 0.0f);
    result += atn::Vector3(9.0f, 8.0f, 0.0f) * atn::RotMatrix('y', a);
    return result;
}

atn::Vector3 EnemyQuarkStand::GetKagenuiTargetPosition(const CharaTask* a) const {
    atn::Vector3 result = mModel.GetNodeMatrix("head")->GetTranslation();
    result.y += 5.0f;
    result += fn_8014052C() * 5.0f;
    return result;
}

float EnemyQuarkStand::GetKagenuiTargetRotate(const atn::Vector3& a) const {
    return 1.5707964f + mRotation.y;
}

float EnemyQuarkStand::GetKagenuiCameraAddScale() const {
    return 0.7f;
}

float EnemyQuarkStand::GetMeteorCameraAddScale() const {
    return 1.0f;
}

EnemyQuarkStand::~EnemyQuarkStand() {}
