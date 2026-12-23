#include "Em301LShade.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "FriendManager.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Color.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "atn/static_vector.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Shows the numbers of a hit.
void ResetHpMp(CharaStatus* status);
void fn_80160170(CharaTask* chara, const db::Skill* skill, CharaTask* target);
void fn_80166D3C(CharaTask* chara, int a);
void fn_8016CDB8(CharaTask* chara, int time, int a);
void fn_80389838(GameCamera* camera, int mode);    // sets the mode
}

static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

// Switches the effect that uses +0x240 to +0x260 of atn::RenderConfig and keeps its other settings.
static inline void GetRenderEffect(GameTask::Unk56A8& param) {
    atn::RenderConfig* config = atn::RenderConfig::instance_;
    param.mUnk00 = config->mUnk240;
    param.mUnk04 = config->mUnk244;
    param.mUnk08 = config->mUnk248;
    param.mUnk0C = config->mUnk24C;
    param.mUnk10 = config->mUnk250;
    param.mUnk14 = config->mUnk254;
    param.mUnk18 = config->mUnk258;
    param.mUnk1C = config->mUnk25C;
    param.mUnk20 = config->mUnk260;
}

static inline void SetRenderEffect(const GameTask::Unk56A8& param) {
    atn::RenderConfig* config = atn::RenderConfig::instance_;
    config->mUnk240 = param.mUnk00;
    config->mUnk244 = param.mUnk04;
    config->mUnk248 = param.mUnk08;
    config->mUnk24C = param.mUnk0C;
    config->mUnk250 = param.mUnk10;
    config->mUnk254 = param.mUnk14;
    config->mUnk258 = param.mUnk18;
    config->mUnk25C = param.mUnk1C;
    config->mUnk260 = param.mUnk20;
}

inline void Em301LShade::SetAction(int mode) {
    mUnk14E8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = mode;
    SetControlMode(3);
}

inline void Em301LShade::StartMotion(int motionNo, int loop) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

// Which part of the living players is near.
inline float Em301LShade::GetNearPlayerRate() const {
    float radius = 38.0f * mScale.x;
    atn::Vector3 position = mPosition;
    position.y += 13.0f * mScale.x;
    int near = 0;
    int all = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (!player->IsUnkI()) {
            all++;
            if ((player->mPosition - position).GetSquareLength() < radius * radius) {
                near++;
            }
        }
    }
    return (float)near / all;
}

inline void Em301LShade::StartShades() {
    fn_80232B7C(this, 11);
    atn::EffectManager::instance_->PlayEfp(mUnk1548, &mModel, 1.0f);
    SetAction(8);
    StartMotion(0x142, 0);
    GameTask::instance_->SetLocalFlag(50, 2);
    mUnk1538 = 1;
}

inline void Em301LShade::StartDisappear() {
    fn_80232B7C(this, 21);
    atn::EffectManager::instance_->PlayEfp(mUnk15D8, &mModel, 1.0f);
    SetAction(7);
}

inline void Em301LShade::StartAbsorb() {
    if (fn_802D6004()) {
        fn_80232B7C(this, 13);
        atn::EffectManager::instance_->PlayEfp(mUnk1588, &mModel, 1.0f);
        SetAction(9);
        StartMotion(0x33, 1);
        GameTask::instance_->SetLocalFlag(50, 3);
    }
    mUnk14E0 = 1;
    mUnk14E4 = 0;
    mUnk1500 = 0;
}

// Can the character get the condition of the shades. The same check is in Em101ElderZesya.cpp (0x80258CE4) and
// inlined at 0x802D5DF4; the name is descriptive.
static inline bool IsTarget(const CharaTask* chara) {
    bool isTarget = false;
    bool isDeleted = false;
    if (chara->IsFreezeTask() || (chara->GetFlags() & 1) == 1) {
        isDeleted = true;
    }
    if (!isDeleted && (chara->mStatus.mUnk0C & 0x20) != 0x20 && !chara->IsUnkC()) {
        isTarget = true;
    }
    return isTarget;
}

inline void Em301LShade::UpdateSwing() {
    const db::Skill* skill = db::GetSkill(mSwingSkillId);
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        SetAction(0);
    }
    if ((65.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 80.0f) ||
        (115.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 130.0f)) {
        fn_80144710();
        atn::Vector3 position = mPosition;
        position.y += 13.0f * mScale.x;
        BattleTask::instance_->Explode(this, skill, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

inline void Em301LShade::UpdateWait() {
    SetControlMode(3);
    atn::Vector3 rotation = mRotation;
    float speed = 0.0f;
    float rate = 1.0f;
    if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(speed, rotation, mMoveSpeed * rate, 0);
    }
    fn_802D3370();
}

Em301LShade::Em301LShade(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point),
      mBigShade(0),
      mUnk14D8(0),
      mUnk14DC(0),
      mUnk14E0(1),
      mUnk14E4(0),
      mUnk14E8(0),
      mUnk14EC(0),
      mDamagedCountMax(10),
      mUnk14F4(0),
      mUnk14F8(900),
      mUnk14FC(0),
      mUnk1500(0),
      mUnk1504(0),
      mUnk1508(0),
      mUnk150C(0),
      mUnk152C(1),
      mSwingSkillId(1105),
      mShadesSkillId(1104),
      mUnk1538(0),
      mUnk1560(0),
      mAbsorbRate(0.5f),
      mAbsorbSubtractRate(0.1f),
      mAbsorbMinRate(0.05f),
      mUnk1570(0.0f, 0.0f, 0.0f),
      mDeadType(0),
      mDeadCamera(2.0f, 45.0f, 33.0f),
      mUnk15C8(0),
      mUnk15E8(0),
      mUnk15EC(0),
      mUnk1620(0),
      mUnk1624(1),
      mFirstAppearNumber(0),
      mUnk16AC(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    Event::String path("database/chara/special/");
    Event::String name("db_em301_00_00.csv");
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    do {
        const char* cell = csv.GetNextCell();
        if (cell == 0 || strcmp(cell, "") == 0) {
            break;
        }
        if (strncmp(cell, "db_name=", 8) == 0) {
            name = cell + 8;
        }
    } while (csv.NextLine());
    Event::String fileName(path + name);
    mUnk1650.VFunc01(fileName.c_str());
    mUnk1514.LoadRequest("/effect/ef_sk006a.efp");
    mUnk1520.LoadRequest("/effect/ef_sk006c.efp");
    mUnk1548.LoadRequest("/effect/ef_sk012a.efp");
    mUnk1554.LoadRequest("/effect/ef_sk012c.efp");
    mUnk157C.LoadRequest("/effect/ef_mb001b.eff");
    mUnk1588.LoadRequest("/effect/ef_sk013a.efp");
    mUnk1594.LoadRequest("/effect/ef_sk013d.efp");
    mUnk15A0.LoadRequest("/effect/ef_sk013c.efp");
    mUnk15CC.LoadRequest("/effect/ef_uc020d.efp");
    mUnk15D8.LoadRequest("/effect/ef_uc020a.efp");
    mUnk1608.LoadRequest("/effect/ef_uc015.efp");
    mUnk1614.LoadRequest("ef_bd013.efp");
    mUnk15F0[0].LoadRequest("ef_uc063.efp");
    mUnk15F0[1].LoadRequest("ef_uc064.efp");
    mUnk15AC.clear();
    mAppearPoint.clear();
    mReinforcePoint.clear();
    mReinforceChara.clear();
}

Em301LShade::~Em301LShade() {}

bool Em301LShade::Query() {
    if (!(IsLoading() || mUnk1514.IsLoading() || mUnk1520.IsLoading() || mUnk1548.IsLoading() ||
          mUnk1554.IsLoading() || mUnk157C.IsLoading() || mUnk1588.IsLoading() || mUnk1594.IsLoading() ||
          mUnk15A0.IsLoading() || mUnk15CC.IsLoading() || mUnk15D8.IsLoading() || mUnk1608.IsLoading() ||
          mUnk1614.IsLoading() || mUnk15F0[0].IsLoading() || mUnk15F0[1].IsLoading() || mUnk1650.IsLoading())) {
        if (mUnk1650.GetBuffer() != 0 && GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetScene() != 0) {
            unsigned int size = mUnk1650.GetSize();
            atn::Csv csv((const char*)mUnk1650.GetBuffer(), size);
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "appear_point") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                        if (point != 0) {
                            mAppearPoint.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "first_appear_number") == 0) {
                    mFirstAppearNumber = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "reinforce_point") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                        if (point != 0) {
                            mReinforcePoint.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "reinforce_chara") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        CharaTask* chara = EnemyManager::GetInstance()->FindByField58(id);
                        if (chara != 0) {
                            mReinforceChara.push_back(chara);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "absorb_rate") == 0) {
                    mAbsorbRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "absorb_subtract_rate") == 0) {
                    mAbsorbSubtractRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "absorb_min_rate") == 0) {
                    mAbsorbMinRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "swing_skill_id") == 0) {
                    mSwingSkillId = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "shades_skill_id") == 0) {
                    mShadesSkillId = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "damaged_count_max") == 0) {
                    mDamagedCountMax = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "head_objectlock_notify_flag") == 0) {
                    fn_805A4984(mHeadPoint.mUnk14, csv);
                } else if (strcmp(cell, "disappear_notify_flag") == 0) {
                    fn_805A4984(mDisappearNotifyFlag, csv);
                } else if (strcmp(cell, "hit_magic_notify_flag") == 0) {
                    fn_805A4984(mHitMagicNotifyFlag, csv);
                } else if (strcmp(cell, "attack_miss_notify_flag") == 0) {
                    fn_805A4984(mAttackMissNotifyFlag, csv);
                } else if (strcmp(cell, "friend_shade_notify_flag") == 0) {
                    fn_805A4984(mFriendShadeNotifyFlag, csv);
                } else if (strcmp(cell, "absorb_notify_flag") == 0) {
                    fn_805A4984(mAbsorbNotifyFlag, csv);
                } else if (strcmp(cell, "reinforce_notify_flag") == 0) {
                    fn_805A4984(mReinforceNotifyFlag, csv);
                } else if (strcmp(cell, "big_shade") == 0) {
                    mBigShade = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "dead_type") == 0) {
                    mDeadType = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "dead_camera") == 0) {
                    mDeadCamera.x = atn::atof(csv.GetNextCell());
                    mDeadCamera.y = atn::atof(csv.GetNextCell());
                    mDeadCamera.z = atn::atof(csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        mStatus.mUnk18 |= 0x4;
        mStatus.mUnk18 |= 0x80000;
        if (mHeadPoint.mUnk14.fn_802D0B6C()) {
            mHeadPoint.mMatrix = mModel.GetNodeMatrix("head");
            mHeadPoint.mRadius = 5.0f;
            mHeadPoint.mEnable = true;
        }
        mUnk14D8 = mFirstAppearNumber;
        return true;
    }
    return false;
}

void Em301LShade::LoopExecute() {
    if (mActionMode != 8) {
        mUnk1620 = mAIData.mTarget;
    }
    if (mAIData.mUnkC0 == 0 || mAIData.mTarget == 0) {
        SetControlMode(3);
        mUnk14E8++;
        if (mActionMode == 7) {
            fn_802D4238();
        }
        if (mActionMode == 0 && mUnk14E0 == 3) {
            fn_802D3370();
        }
    } else {
        mUnk14E8++;
        switch (mActionMode) {
        case 6:
            if (mUnk14E8 == 60) {
                PlayModelEfp();
                mUnk15E8 = 0;
                mUnk15EC = 0;
                mUnk15C8 = 0;
            }
            if (mUnk14E8 > 90) {
                SetAction(0);
            }
            break;
        case 7:
            fn_802D4238();
            break;
        case 8:
            fn_802D4378();
            break;
        case 9:
            fn_802D4628();
            break;
        case 10:
            UpdateSwing();
            break;
        case 11:
            fn_802D4E9C();
            break;
        case 12:
            fn_802D5020();
            break;
        case 2:
            vfunc57();
            break;
        default:
            UpdateWait();
            break;
        }
    }
    if (mBigShade != 0 && mUnk1620 != 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        if (map != 0) {
            int level = mUnk14E0 == 3 ? 0 : 1;
            if (level != map->mUnk0E0) {
                map->fn_804A04AC(level, 20, -1, 0);
                map->mUnk0E8 = level;
            }
        }
    }
    mUnk1500++;
    if (mUnk15E8 > 0) {
        mUnk15E8--;
        mUnk15EC--;
        mUnk15EC = MIN(mUnk15EC, mUnk15E8);
        if (mUnk15E8 <= 0) {
            atn::EffectManager::instance_->GroupClear(&mUnk15F0[mUnk15E4], 0, 1);
            PlayModelEfp();
        }
        if (mUnk15EC <= 0) {
            mUnk1508 = 1;
        }
        // The color of the body moves to that of the magic: type 0 is red, type 1 green.
        atn::Color color = ToColor(mModel.fn_80092954("em301_inner")->mUnk18);
        int type = mUnk15E4;
        color.r = type == 0 ? MIN(1.0f, 0.02f + color.r) : MIN(0.05f, 0.005f + color.r);
        color.g = type == 0 ? MIN(0.5f, 0.01f + color.g) : MIN(0.2f, 0.01f + color.g);
        mModel.fn_80092954("em301_inner")->mUnk18 = ToGXColor(color);
        mModel.fn_80092954("em301_inner")->mUnk1C = ToGXColor(color * 0.5f);
        color = ToColor(mModel.fn_80092954("em301_outer")->mUnk18);
        type = mUnk15E4;
        color.r = type == 0 ? MIN(1.0f, 0.02f + color.r) : MIN(0.05f, 0.005f + color.r);
        color.g = type == 0 ? MIN(0.5f, 0.01f + color.g) : MIN(0.2f, 0.01f + color.g);
        mModel.fn_80092954("em301_outer")->mUnk18 = ToGXColor(color);
        mModel.fn_80092954("em301_outer")->mUnk1C = ToGXColor(color * 0.5f);
    } else if (mActionMode == 2) {
        atn::Color color = ToColor(mModel.fn_80092954("em301_inner")->mUnk18);
        int type = mDeadType;
        color.r = type == 0 ? MIN(1.0f, 0.02f + color.r) : MIN(0.05f, 0.005f + color.r);
        color.g = type == 0 ? MIN(0.5f, 0.01f + color.g) : MIN(0.2f, 0.01f + color.g);
        mModel.fn_80092954("em301_inner")->mUnk18 = ToGXColor(color);
        mModel.fn_80092954("em301_inner")->mUnk1C = ToGXColor(color * 0.5f);
        color = ToColor(mModel.fn_80092954("em301_outer")->mUnk18);
        type = mDeadType;
        color.r = type == 0 ? MIN(1.0f, 0.02f + color.r) : MIN(0.05f, 0.005f + color.r);
        color.g = type == 0 ? MIN(0.5f, 0.01f + color.g) : MIN(0.2f, 0.01f + color.g);
        mModel.fn_80092954("em301_outer")->mUnk18 = ToGXColor(color);
        mModel.fn_80092954("em301_outer")->mUnk1C = ToGXColor(color * 0.5f);
    } else {
        atn::Color color = ToColor(mModel.fn_80092954("em301_inner")->mUnk18);
        int type = mUnk15E4;
        color.r = type == 0 ? MAX(0.0f, color.r - 0.02f) : MAX(0.0f, color.r - 0.005f);
        color.g = type == 0 ? MAX(0.0f, color.g - 0.01f) : MAX(0.0f, color.g - 0.01f);
        mModel.fn_80092954("em301_inner")->mUnk18 = ToGXColor(color);
        mModel.fn_80092954("em301_inner")->mUnk1C = ToGXColor(color * 0.5f);
        color = ToColor(mModel.fn_80092954("em301_outer")->mUnk18);
        type = mUnk15E4;
        color.r = type == 0 ? MAX(0.0f, color.r - 0.02f) : MAX(0.0f, color.r - 0.005f);
        color.g = type == 0 ? MAX(0.0f, color.g - 0.01f) : MAX(0.0f, color.g - 0.01f);
        mModel.fn_80092954("em301_outer")->mUnk18 = ToGXColor(color);
        mModel.fn_80092954("em301_outer")->mUnk1C = ToGXColor(color * 0.5f);
        if (mActionMode != 6 && mActionMode != 7 && mActionMode != 9) {
            mUnk14F4++;
            if (mUnk14F4 >= mUnk14F8) {
                mUnk1508 = 1;
            }
        }
    }
    if (mUnk14D8 == -1) {
        mPosition = lbl_807C7030;
        mPosition.y -= 10000.0f;
    } else {
        mPosition = mAppearPoint[mUnk14D8]->mPosition;
    }
    mPosition.y -= 13.0f * mScale.x;
    if (mUnk1620 != 0) {
        atn::Vector3 direction = mUnk1620->mPosition - mPosition;
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        atn::DirectionToRotation(direction);
        const float speed = (float)M_PI / 36.0f;
        float angle = atn::NormalizeAngle(direction.y - mRotation.y);
        if ((float)__fabs(angle) > speed) {
            if (angle < 0.0f) {
                mRotation.y -= speed;
            } else {
                mRotation.y += speed;
            }
        } else {
            mRotation.y = direction.y;
        }
    }
    fn_8014C540();
    Update();
    BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(this);
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        int index = hate->fn_80108378(player);
        if (!player->fn_8016E484()) {
            hate->mUnk128[index] = 0.0f;
        } else {
            hate->mUnk128[index] = 1.0f;
        }
    }
    if (fn_805A4A58(mHeadPoint)) {
        fn_805A4A20(mHeadPoint.mUnk14, 1);
        mHeadPoint.mEnable = false;
    }
    mUnk150C--;
}

void Em301LShade::Draw() {
    if (mUnk15C8 == 0) {
        DrawRegister();
    }
}

void Em301LShade::Damaged(AttackInfo& info, int a) {
    if (info.mSkill->mId == 10000) {
        fn_80151448(info);
        DamagedSub(info);
        return;
    }
    if (mUnk14E0 != 1 || mActionMode == 9 || mActionMode == 6 || mActionMode == 7 || mActionMode == 12) {
        info.mUnk64.mAmount = 0;
        info.mUnk90 = 1;
        info.mUnk84 = 2;
        info.mUnk8C = 0;
        return;
    }
    if (info.mSkill->mUnk74[0] > 0.0f) {
        if (mUnk15E8 <= 0) {
            mUnk15E4 = 0;
            StopModelEfp(1);
            atn::EffectManager::instance_->GroupClear(mUnk15F0, 0, 1);
            fn_80232B7C(mUnk15F0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk15F0[mUnk15E4], &mModel, 1.0f);
            mUnk15EC = 300;
            if (mHitMagicNotifyFlag.mUnk00 >= 0 && fn_805A49E8(mHitMagicNotifyFlag) == 0) {
                fn_805A4A20(mHitMagicNotifyFlag, 1);
            }
        }
        mUnk15E8 = 450;
    } else if (info.mSkill->mUnk74[3] > 0.0f) {
        if (mUnk15E8 <= 0) {
            mUnk15E4 = 1;
            StopModelEfp(1);
            atn::EffectManager::instance_->GroupClear(mUnk15F0, 0, 1);
            fn_80232B7C(mUnk15F0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk15F0[mUnk15E4], &mModel, 1.0f);
            mUnk15EC = 300;
            if (mHitMagicNotifyFlag.mUnk00 >= 0 && fn_805A49E8(mHitMagicNotifyFlag) == 0) {
                fn_805A4A20(mHitMagicNotifyFlag, 1);
            }
        }
        mUnk15E8 = 450;
    }
    int isHit = 0;
    if (mUnk15E8 > 0) {
        isHit = 1;
        if (GameTask::instance_->GetCurrentMap()->GetMapId() == 3 && info.mSkill->mType == 0 &&
            GameTask::instance_->GetLocalFlag(110) == 0) {
            GameTask::instance_->SetLocalFlag(110, 1);
        }
    }
    if (isHit == 0) {
        for (int i = 0; i < 7; i++) {
            if (info.mSkill->mUnk74[i] > 0.01f) {
                isHit = 1;
                break;
            }
        }
    }
    if (isHit == 0 && info.mAttacker != 0 && info.mSkill->mType == 0 && info.mAttacker->fn_8014FCC4()) {
        unsigned int attribute = info.mAttacker->fn_801799BC();
        if ((attribute & 0x20) == 0x20 || (attribute & 0x40) == 0x40 || (attribute & 0x200) == 0x200 ||
            (attribute & 0x400) == 0x400) {
            isHit = 1;
        }
    }
    if (isHit == 0) {
        info.mUnk64.mAmount = 0;
        info.mUnk90 = 1;
        info.mUnk84 = 2;
        info.mUnk8C = 0;
        if (mAttackMissNotifyFlag.mUnk00 >= 0 && fn_805A49E8(mAttackMissNotifyFlag) == 0) {
            fn_805A4A20(mAttackMissNotifyFlag, 1);
        }
    } else {
        atn::Vector3 position = info.mUnk1C;
        info.mUnk1C = mDamageSpheres[info.mUnk40].mPosition;
        info.mUnk1C += info.mUnk28 * mDamageSpheres[info.mUnk40].mRadius;
        info.mUnk1C.y += mDamageSpheres[info.mUnk40].mRadius;
        info.mUnk50 |= 0x10;
        info.mUnk10 *= 0.0f;
        fn_80151448(info);
        DamagedSub(info);
        info.mUnk1C = position;
    }
}

void Em301LShade::DamagedSub(AttackInfo& info) {
    mUnk14EC++;
    if (IsUnkI()) {
        fn_802D57B8();
    }
}

void Em301LShade::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mRadius = mUnk5B0;
    sphere.mPosition.y += 13.0f * mScale.x + sphere.mRadius;
    mDamageSpheres.push_back(sphere);
    sphere.mPosition = mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
    sphere.mPosition.y += 3.0f;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em301LShade::UpdateDamageSphere() {
    if (!mDamageSpheres.empty()) {
        mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
        mDamageSpheres[0].mPosition.y += 13.0f * mScale.x + mDamageSpheres[0].mRadius;
        mDamageSpheres[1].mPosition = mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
        mDamageSpheres[1].mPosition.y += 3.0f;
    }
}

void Em301LShade::UpdateCollision() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start = mUnk614;
    atn::Vector3 end = start;
    end.y += mUnk5B4 - 2.0f * mUnk620;
    mColliCapsule.Set(start, end, mUnk620);
}

atn::Vector3 Em301LShade::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a != 0) {
        position = mModel.GetNodeMatrix("spine")->GetTranslation();
    }
    return position;
}

void Em301LShade::fn_802D3370() {
    if (mUnk14DC == 0) {
        switch (mUnk14E0) {
        case 0:
            if (mUnk14E4 == 0) {
                fn_802D5674(mFirstAppearNumber);
            }
            if (mUnk14E4 == 1) {
                StartAbsorb();
                return;
            }
            break;
        case 1:
            if (!fn_802D3C74()) {
                return;
            }
            break;
        case 2:
            if (mUnk14E4 == 0) {
                mUnk1510 = 0;
                SetAction(12);
                mModel.ClearMotion(0, 0.0f);
                StartMotion(0x14A, 0);
                mUnk15E8 = 0;
                mUnk15EC = 0;
            }
            if (mUnk14E4 == 1) {
                mUnk14E0 = 3;
                mUnk14E4 = 0;
                return;
            }
            break;
        case 3:
            if (!fn_802D404C()) {
                mUnk14DC = 1;
                return;
            }
            break;
        }
    } else if (mUnk14DC == 1) {
        switch (mUnk14E0) {
        case 0:
            if (mUnk14E4 == 0) {
                fn_802D5674(rand() % mAppearPoint.size());
            }
            if (mUnk14E4 == 1) {
                StartAbsorb();
                return;
            }
            break;
        case 1:
            if (!fn_802D3C74()) {
                return;
            }
            break;
        case 2:
            if (mUnk14E4 == 0) {
                mUnk1510 = 3;
                SetAction(12);
                mModel.ClearMotion(0, 0.0f);
                StartMotion(0x14A, 0);
                mUnk15E8 = 0;
                mUnk15EC = 0;
            }
            if (mUnk14E4 == 1) {
                mUnk14E0 = 3;
                mUnk14E4 = 0;
                return;
            }
            break;
        case 3:
            if (!fn_802D404C()) {
                mUnk14DC = 2;
                return;
            }
            break;
        }
    } else if (mUnk14DC == 2) {
        switch (mUnk14E0) {
        case 0:
            if (mUnk14E4 == 0) {
                fn_802D5674(mFirstAppearNumber);
            }
            if (mUnk14E4 == 1) {
                StartAbsorb();
                return;
            }
            break;
        case 1:
            if (!fn_802D3C74()) {
                return;
            }
            break;
        case 2:
            if (mUnk14E4 == 0) {
                mUnk1510 = 1;
                SetAction(12);
                mModel.ClearMotion(0, 0.0f);
                StartMotion(0x14A, 0);
                mUnk15E8 = 0;
                mUnk15EC = 0;
            }
            if (mUnk14E4 == 1) {
                mUnk14E0 = 3;
                mUnk14E4 = 0;
                return;
            }
            break;
        case 3:
            if (!fn_802D404C()) {
                mUnk14DC = 3;
                return;
            }
            break;
        }
    } else if (mUnk14DC == 3) {
        switch (mUnk14E0) {
        case 0:
            if (mUnk14E4 == 0) {
                fn_802D5674(rand() % mAppearPoint.size());
            }
            if (mUnk14E4 == 1) {
                StartAbsorb();
                return;
            }
            break;
        case 1:
            if (!fn_802D3C74()) {
                return;
            }
            break;
        case 2:
            if (mUnk14E4 == 0) {
                mUnk1510 = 1;
                SetAction(12);
                mModel.ClearMotion(0, 0.0f);
                StartMotion(0x14A, 0);
                mUnk15E8 = 0;
                mUnk15EC = 0;
            }
            if (mUnk14E4 == 1) {
                mUnk14E0 = 3;
                mUnk14E4 = 0;
                return;
            }
            break;
        case 3:
            if (!fn_802D404C()) {
                mUnk14DC = 2;
                return;
            }
            break;
        }
    }
    mUnk14E4++;
}

int Em301LShade::fn_802D3C74() {
    if (mUnk14E4 == 0) {
        mUnk14EC = 0;
    }
    if (mUnk14EC > mDamagedCountMax || mUnk1508 != 0) {
        mUnk14EC = 0;
        mUnk14E0 = 2;
        mUnk14E4 = 0;
        mUnk14F4 = 0;
        return 0;
    }
    if (mUnk1500 > 0) {
        if (mUnk14FC >= 2) {
            SetAction(11);
            mModel.ClearMotion(0, 0.0f);
            StartMotion(0x153, 0);
            mUnk14FC = 0;
        } else {
            if (GetNearPlayerRate() >= 0.4f) {
                SetAction(10);
                mModel.ClearMotion(0, 0.0f);
                StartMotion(0x145, 0);
                wchar_t text[256];
                memset(text, 0, sizeof(text));
                const wchar_t* format = lbl_8087F1E4->GetText(145);
                atn::swprintf(text, format, mUnk60->mName);
                BattleTask::instance_->fn_80109828(text);
            } else {
                StartShades();
            }
            mUnk14FC++;
        }
        mUnk1500 = 0;
    }
    return 1;
}

int Em301LShade::fn_802D404C() {
    if (mAIData.mUnkC0 == 1) {
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            player->mAIData.mTarget = 0;
            player->mAIData.mPrevTarget = 0;
            BattleTask::instance_->fn_80103600(player);
            if (fn_8021A888(player->mSkill)) {
                fn_80160170(player, player->mSkill, player->mAIData.mTarget);
            }
        }
    }
    mAIData.mUnkC0 = 0;
    mUnk54C |= 0x2000;
    if (mUnk14E4 == 0) {
        StartDisappear();
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        const wchar_t* format = lbl_8087F1E4->GetText(144);
        atn::swprintf(text, format, mUnk60->mName);
        BattleTask::instance_->fn_80109828(text);
    }
    if (mUnk14E4 < 390 && fn_802D7058()) {
        mUnk14E4 = 390;
    }
    if (mUnk14E4 > 450) {
        mAIData.mUnkC0 = 1;
        mUnk54C &= ~0x2000;
        mUnk14E0 = 0;
        mUnk14E4 = 0;
        return 0;
    }
    return 1;
}

void Em301LShade::fn_802D4238() {
    if (mUnk14E8 == 30) {
        StopModelEfp(1);
        atn::EffectManager::instance_->GroupClear(mUnk15F0, 0, 1);
        for (int i = 0; i < 32; i++) {
            SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
            if (effect->IsActive() && (effect->mOwner == 0 || effect->mOwner->mType != 2)) {
                effect->fn_805991E4();
            }
        }
        mUnk15C8 = 1;
    }
    if (mUnk14E8 > 60) {
        mUnk14D8 = -1;
        SetAction(0);
        if (mDisappearNotifyFlag.mUnk00 >= 0) {
            fn_805A4A20(mDisappearNotifyFlag, 1);
        }
    }
}

void Em301LShade::fn_802D4378() {
    const db::Skill* skill = db::GetSkill(mShadesSkillId);
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        SetAction(0);
    }
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    if (mUnk14E8 == 15) {
        mUnk153C = mUnk1620->mPosition;
        mUnk153C.y += 1.0f;
        atn::Vector3 end = mUnk153C;
        end.y -= 100.0f;
        atn::ColliEntry entry;
        if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, mUnk153C, end, 0x80000000, 0, 0)) {
            mUnk153C = entry.mPosition;
        }
        mUnk153C += mUnk1620->fn_8014052C();
        fn_80232B7C(this, 10);
        atn::EffectManager::instance_->PlayEfp(mUnk1554, mUnk153C, lbl_807C7030, 1.0f);
    }
    if (mUnk14E8 == 65) {
        BattleTask::instance_->Explode(this, skill, mUnk590, mUnk153C, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        const wchar_t* format = lbl_8087F1E4->GetText(138);
        atn::swprintf(text, format, mUnk60->mName);
        BattleTask::instance_->fn_80109828(text);
        atn::SE::Play("SE_EM301_002", mUnk153C, 1.0f, 0, -1);
    }
}

void Em301LShade::fn_802D4628() {
    if (mUnk14E8 == 10) {
        mUnk1570 = GetModel()->GetNodeMatrix("head")->GetTranslation();
        fn_80232B7C(this, 12);
        for (int i = 0; i < mUnk15AC.size(); i++) {
            mUnk15AC[i].mUnk10 = mUnk15AC[i].mUnk00->GetModel()->GetNodeMatrix("hips")->GetTranslation();
            mUnk15AC[i].mUnk04 = mUnk15AC[i].mUnk10;
            atn::EffectManager::instance_->PlayEx(&mUnk157C, -1, 6, &mUnk15AC[i].mUnk04, 0, 0, 1.0f, 0, 0, -1, 1);
            atn::EffectManager::instance_->PlayEfp(mUnk15A0, &mUnk15AC[i].mUnk00->mModel, 1.0f);
        }
    }
    if (mUnk14E8 == 25) {
        fn_80232B7C(this, 15);
        atn::EffectManager::instance_->PlayEfp(mUnk1594, &mModel, 1.0f);
    }
    if (mUnk14E8 > 20 && mUnk14E8 <= 90) {
        float rate = (mUnk14E8 - 20) / 70.0f;
            for (int i = 0; i < mUnk15AC.size(); i++) {
                mUnk15AC[i].mUnk04 = mUnk1570 * (rate * rate) + mUnk15AC[i].mUnk10 * (1.0f - rate * rate);
                mUnk15AC[i].mUnk04.y = mUnk1570.y * rate + (1.0f - rate) * mUnk15AC[i].mUnk10.y;
            }
    }
    if (mUnk14E8 > 100) {
        atn::EffectManager::instance_->GroupClear(this, 12, 0);
        int total = 0;
        DamageResult result;
        result.mKind = 1;
        for (int i = 0; i < mUnk15AC.size(); i++) {
            CharaTask* chara = mUnk15AC[i].mUnk00;
            float rate = MAX(mAbsorbMinRate, mAbsorbRate - mAbsorbSubtractRate * mUnk1560);
            total -= (int)(chara->mStatus.mHP * rate) + 1;
            int damage = (int)chara->mStatus.mHP + 1;
            result.mAmount = damage;
            chara->mStatus.fn_8012DF7C(damage, 0, 0);
            BattleTask::instance_->fn_80108C10(result, chara->vfunc41(), this, chara, 0, 0);
            BattleTask::instance_->fn_80107850(&chara->mModel);
            atn::Vector3 direction;
            direction = atn::fn_80011034(chara->mRotation) * -1.0f;
            direction.y = 0.0f;
            direction.fn_800F7FF0();
            direction *= 0.01f;
            chara->fn_8015E7A0(direction, -1, 0);
            chara->mUnk13B0 = this;
        }
        if (total < 0) {
            result.mAmount = total;
            atn::Vector3 position = fn_80148B0C(0)->mPosition;
            position += atn::Vector3(0.0f, 15.0f, 0.0f);
            mStatus.fn_8012DF7C(total, 0, 0);
            BattleTask::instance_->fn_80108C10(result, position, 0, this, 0, 0);
            mUnk1560++;
        }
        SetAction(0);
        if (mAbsorbNotifyFlag.mUnk00 >= 0) {
            fn_805A4A20(mAbsorbNotifyFlag, 1);
        }
        if (mUnk1538 != 0) {
            GameTask::instance_->SetLocalFlag(50, 2);
        } else {
            GameTask::instance_->SetLocalFlag(50, 1);
        }
    }
}

void Em301LShade::fn_802D4E9C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        SetAction(0);
    }
    if (mUnk14E8 == 15) {
        GameTask::instance_->SetShake(25, 0.2f, 0.2f);
    }
    if (mUnk14E8 == 70) {
        GameTask::instance_->SetShake(40, 1.0f, 1.0f);
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (!player->IsUnkI() && player->mAIData.mUnkC0 == 1) {
                fn_8016CDB8(player, 40, 0);
            }
        }
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        const wchar_t* format = lbl_8087F1E4->GetText(141);
        atn::swprintf(text, format, mUnk60->mName);
        BattleTask::instance_->fn_80109828(text);
    }
}

void Em301LShade::fn_802D5020() {
    if (mUnk14E8 == 55) {
        atn::Vector3 offset(0.0f, 13.0f * mScale.x, 0.0f);
        fn_80232B7C(this, 101);
        atn::EffectManager::instance_->PlayEfp(mUnk1514, &mModel, offset, lbl_807C7030, 1.0f);
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        const wchar_t* format = lbl_8087F1E4->GetText(142);
        atn::swprintf(text, format, mUnk60->mName);
        BattleTask::instance_->fn_80109828(text);
    }
    if (mUnk14E8 == 80) {
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            fn_80232B7C(player, 1000);
            atn::EffectManager::instance_->PlayEfp(mUnk1520, &player->mModel, 1.0f);
        }
    }
    if (mUnk14E8 > 120) {
        if (mUnk152C == 0) {
            fn_802D67F8(3.0f * (1.0f - mStatus.mHP / mStatus.mUnkE8.mUnk84));
            if (mUnk1510 == 3 && mReinforceNotifyFlag.mUnk00 >= 0) {
                fn_805A4A20(mReinforceNotifyFlag, 1);
            }
        }
        fn_802D5D18(mUnk1510);
        mUnk152C = 0;
        SetAction(0);
    }
}

void Em301LShade::vfunc57() {
    GameCamera::FixProgramParam param;
    param.mPosition = mDeadCamera;
    param.mTarget = mModel.GetNodeMatrix("head")->GetTranslation();
    param.mAngleOfView = (float)M_PI / 4.0f;
    param.mPlayerOffset = 0;
    GameTask::GetInstance()->mCamera.mFixProgramParam = param;
    atn::Vector3 direction = mDeadCamera - mPosition;
    direction.y = 0.0f;
    mRotation.y = atn::fn_80011034(direction).y;
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        GameTask::instance_->SetGlobalFlag(208, 0, 0);
        fn_800EE360();
        mUnk12A6_80 = 1;
        fn_801765D8();
        GameCamera& camera = GameTask::instance_->mCamera;
        fn_80389838(&camera, camera.mUnk804);
        GameTask::Unk56A8 effect;
        GetRenderEffect(effect);
        effect.mUnk00 = 0;
        SetRenderEffect(effect);
        atn::RenderConfig* config = atn::RenderConfig::instance_;
        config->mFrameStep = 1.0f;
    }
}

void Em301LShade::fn_802D5674(int no) {
    fn_80232B7C(this, 20);
    atn::EffectManager::instance_->PlayEfp(mUnk15CC, &mModel, 1.0f);
    SetAction(6);
    if (no >= (int)mAppearPoint.size()) {
        mUnk14D8 = mFirstAppearNumber;
    } else {
        mUnk14D8 = no;
    }
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    const wchar_t* format = lbl_8087F1E4->GetText(143);
    atn::swprintf(text, format, mUnk60->mName);
    BattleTask::instance_->fn_80109828(text);
    mUnk1504 = 0;
    mUnk1508 = 0;
    mUnk15E8 = 0;
    mUnk15EC = 0;
    mUnk14F4 = 0;
}

void Em301LShade::fn_802D57B8() {
    mUnk14E8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    SetControlMode(3);
    mModel.ClearMotion(0, 0.0f);
    StartMotion(0x2E, 0);
    fn_80232B7C(this, 1000);
    if (mBigShade != 0) {
        atn::EffectManager::instance_->PlayEfp(mUnk1614, &mModel, 1.0f);
    } else {
        atn::Vector3 offset(0.0f, 13.0f * mScale.x, 0.0f);
        atn::EffectManager::instance_->PlayEfp(mUnk1608, &mModel, offset, lbl_807C7030, 1.0f);
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_80375184() && mType == 2) {
        BattleTask::instance_->fn_801092C8(6, this, 0, 0);
    }
    fn_800EB7A0();
    mUnk15E8 = 0;
    mUnk15EC = 0;
    GameCamera::FixProgramParam param;
    param.mPosition = mDeadCamera;
    param.mTarget = mModel.GetNodeMatrix("head")->GetTranslation();
    param.mAngleOfView = 55.0f * (float)M_PI / 180.0f;
    param.mPlayerOffset = 0;
    GameTask::GetInstance()->mCamera.mFixProgramParam = param;
    fn_80389838(&GameTask::instance_->mCamera, 19);
    GameTask::Unk56A8 effect;
    GetRenderEffect(effect);
    effect.mUnk00 = 1;
    SetRenderEffect(effect);
    atn::RenderConfig* config = atn::RenderConfig::instance_;
    config->mFrameStep = 0.5f;
    GameTask::instance_->SetGlobalFlag(208, 1, 0);
    atn::Vector3 direction = param.mTarget - mPosition;
    direction.y = 0.0f;
    mRotation.y = atn::fn_80011034(direction).y;
}

void Em301LShade::fn_802D5D18(int a) {
    int result = 0;
    switch (mUnk1510) {
    case 0:
        for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
            if (db::GetPlayerTypeFromCharaId(chara->mCharaId) == 2) {
                if ((chara->mStatus.mUnk0C & 0x40) != 0x40 && (chara->mStatus.mUnk0C & 0x100) != 0x100) {
                    chara->mStatus.SetCondition(0x100, 0);
                    fn_80166D3C(chara, 1);
                    result = 1;
                }
                break;
            }
        }
        break;
    case 1: {
        atn::static_vector<PlayerTask*, 16> charas;
        for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
            if ((chara->mStatus.mUnk0C & 0x100) != 0x100 && (chara->mStatus.mUnk0C & 0x40) != 0x40 &&
                IsTarget(chara) && chara->fn_8016E484() &&
                (mBigShade == 0 || db::GetPlayerTypeFromCharaId(chara->mCharaId) == 2 || chara->mStatus.mUnk224 > 1)) {
                charas.push_back(chara);
            }
        }
        int count = rand() % 3 + 1;
        if (mBigShade != 0) {
            count = rand() % 100 < 60;
        }
        for (int i = 0; i < count; i++) {
            if (charas.size() != 0) {
                int index = rand() % charas.size();
                PlayerTask** chara = &charas[index];
                (*chara)->mStatus.SetCondition(0x100, 0);
                fn_80166D3C(*chara, 1);
                charas.erase(charas.begin() + index);
                result = 1;
            }
        }
        break;
    }
    }
    if (result != 0 && mFriendShadeNotifyFlag.mUnk00 >= 0) {
        fn_805A4A20(mFriendShadeNotifyFlag, 1);
    }
}

int Em301LShade::fn_802D6004() {
    mUnk15AC.clear();
    Unk15AC element;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if ((player->mStatus.mUnk0C & 0x100) == 0x100) {
            element.mUnk00 = player;
            element.mUnk10 = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
            element.mUnk04 = element.mUnk10;
            mUnk15AC.push_back(element);
            player->fn_8016CAD0();
        }
    }
    for (int i = 0; i < mReinforceChara.size(); i++) {
        CharaTask* chara = mReinforceChara[i];
        if (!chara->IsUnkI() && chara->mAIData.mUnkC0 != 0) {
            element.mUnk00 = chara;
            element.mUnk10 = chara->GetModel()->GetNodeMatrix("hips")->GetTranslation();
            element.mUnk04 = element.mUnk10;
            mUnk15AC.push_back(element);
            chara->fn_8016CAD0();
        }
    }
    return mUnk15AC.size();
}

void Em301LShade::fn_802D67F8(int phase) {
    switch (phase) {
    case 0:
    case 1:
    case 2:
        break;
    default:
        return;
    }
    int max = 2;
    if (mUnk1624 != 0) {
        mUnk1624 = 0;
        max = 4;
    }
    std::vector<CharaTask*> charas;
    for (unsigned int i = 0; i < max; i++) {
        if (mReinforceChara.size() <= i) {
            break;
        }
        charas.push_back(mReinforceChara[i]);
    }
    std::vector<const GameScene::Point*> points;
    for (unsigned int i = 0; i < max; i++) {
        if (mReinforcePoint.size() <= i) {
            break;
        }
        points.push_back(mReinforcePoint[i]);
    }
    for (int i = 0; i < charas.size(); i++) {
        if (points.size() <= i) {
            break;
        }
        const GameScene::Point* point = points[i];
        CharaTask* chara = charas[i];
        BattleTask::instance_->fn_80107850(&chara->mModel);
        BattleTask::instance_->fn_801077A8(&chara->mModel, &chara->mModel);
        fn_80232B7C(chara, 1000);
        atn::EffectManager::instance_->PlayEfp(mUnk1520, &chara->mModel, 1.0f);
        chara->mUnk12A6_80 = 0;
        chara->fn_80176ACC();
        chara->ResumeTask();
        ResetHpMp(&chara->mStatus);
        chara->mActionMode = 0;
        chara->mAIData.mUnkC0 = 1;
        chara->fn_8015495C(0, 1, 1, 1);
        chara->mPosition = point->mPosition;
        chara->mRotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
        chara->Update();
    }
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    const wchar_t* format = lbl_8087F1E4->GetText(147);
    atn::swprintf(text, format, mUnk60->mName);
    BattleTask::instance_->fn_80109828(text);
}

int Em301LShade::fn_802D7058() {
    for (unsigned int i = 0; i < mReinforceChara.size(); i++) {
        CharaTask* chara = mReinforceChara[i];
        if (!chara->IsUnkI() && chara->mAIData.mUnkC0 == 1) {
            return 0;
        }
    }
    for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
        if ((chara->mStatus.mUnk0C & 0x20) != 0x20 && (chara->mStatus.mUnk0C & 0x100) == 0x100) {
            return 0;
        }
    }
    return 1;
}

void Em301LShade::vfunc64() {}

void Em301LShade::vfunc63() {}

void Em301LShade::SetActionMode(int mode) {}

void Em301LShade::vfunc61() {}
