#include "Em203GreaterDaemonRed.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameTextList.h"
#include "HomingBullet.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const float PI = 3.1415927f;
static const float HOVER_HEIGHT = 70.0f;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
}

static const char* const sLightMaterials[] = {
    "op_backwing_L1",   "op_backwing_L2",   "op_backwing_R1",   "op_backwing_R2",
    "op_frontwing_L1",  "op_frontwing_L2",  "op_frontwing_R1",  "op_frontwing_R2",
    "op_middlewing_L1", "op_middlewing_L2", "op_middlewing_R1", "op_middlewing_R2",
};

static inline float Abs(float value) {
    return value < 0.0f ? -value : value;
}

static inline float LengthXZ(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

static inline bool IsZero(const atn::Vector3& v) {
    return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
}

static inline void Transform(const atn::Matrix3x4& matrix, atn::Vector3& v) {
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

static inline void StartAttention(GameTask* game, CharaTask* chara, const atn::Vector3& position, bool immediate = false) {
    game->mCamera.mTarget = chara;
    GameCamera::Attention& attention = game->mCamera.mAttention;
    attention.mPrevEnable = attention.mEnable;
    attention.mEnable = true;
    attention.mPosition = position;
    attention.mUnk24 = 0.0f;
    attention.mTime = immediate ? attention.mDuration : 0;
}

// Switches the effect that uses +0x240 to +0x260 of atn::RenderConfig and keeps its other settings.
static inline void SetRenderEffect(GameTask::Unk56A8& param, int enable) {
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
    param.mUnk00 = enable;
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

inline void Em203GreaterDaemonRed::ResetAction() {
    mUnk14B4 = 0;
    mUnk14B8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk152C = 0.0f;
    mUnk15B8 = 0;
    atn::EffectManager::instance_->GroupClear(this, 2000, 1);
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
}

inline void Em203GreaterDaemonRed::StartWait() {
    ResetAction();
    mActionMode = 0;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
}

inline void Em203GreaterDaemonRed::StartGroundWait() {
    mActionMode = 12;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x153, 0.0f, 1, 0, 0.1f, 1);
}

inline void Em203GreaterDaemonRed::StartTakeOff() {
    ResetAction();
    mActionMode = 13;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 10, 0.0f, 0, 0, 0.1f, 1);
    SetControlMode(6);
    mUnk560 = 4;
    SelectFarPoint();
    mUnk1530 = mUnk1540->mPosition - mPosition;
    mUnk15FC = 0;
}

inline void Em203GreaterDaemonRed::StartThunderBolt(int motionNo) {
    mActionMode = 10;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 0x1D;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, 0.0f, 1, 0, 0.1f, 1);
    mSkill = mUnk15B4 = mThunderBoltID[mUnk14C8];
}

// Angle about the y axis at which the target is.
inline float Em203GreaterDaemonRed::GetTargetAngle() const {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    return GetRotation(direction).y;
}

inline bool Em203GreaterDaemonRed::IsChargeEnd() {
    mUnkFB8 = 0.0f;
    mUnkFBC = 0.0f;
    if (mUnk15B4 == 0) {
        return true;
    }
    if (mUnk15B8 > mUnk15B4->mUnkC0) {
        return true;
    }
    mUnk15B8++;
    mUnkFB8 = mUnk15B8;
    mUnkFBC = mUnk15B4->mUnkC0;
    return false;
}

// Looks for the point farthest from the target; returns whether it is another one than the nearest.
inline int Em203GreaterDaemonRed::SelectFarPoint() {
    if (mHighInsideHoverPoint.empty()) {
        return 0;
    }
    float maxLength = 0.0f;
    int index = -1;
    for (int i = 0; i < mHighInsideHoverPoint.size(); i++) {
        atn::Vector3 target(mUnk14B0->GetPosition());
        float length = LengthXZ(mHighInsideHoverPoint[i]->mPosition - target);
        if (length > maxLength) {
            maxLength = length;
            index = i;
        }
    }
    if (index < 0 || index >= (int)mHighInsideHoverPoint.size()) {
        return 0;
    }
    fn_8029C564(1);
    GameScene* scene = GameTask::instance_->mUnk10D8;
    int no = scene->fn_803C1560(mHighInsideHoverPoint[index]->mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
    mUnk1540 = &scene->mUnk98[no - 1];
    if (mUnk153C == 0 || mUnk1540 == 0 || mUnk153C == mUnk1540) {
        return 0;
    }
    return 1;
}

inline void Em203GreaterDaemonRed::MoveHeight() {
    float distance = HOVER_HEIGHT - mPosition.y;
    if (mPosition.y > HOVER_HEIGHT) {
        if (Abs(distance) < 1.635f) {
            mPosition.y = HOVER_HEIGHT;
        } else {
            mPosition.y -= 1.635f;
        }
    } else if (mPosition.y < HOVER_HEIGHT) {
        if (Abs(distance) < 2.0f / 3.0f) {
            mPosition.y = HOVER_HEIGHT;
        } else {
            mPosition.y += 2.0f / 3.0f;
        }
    }
}

Em203GreaterDaemonRed::Em203GreaterDaemonRed(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14B4(0), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(2),
      mUnk14C8(0), mLevelOfsBefore(0), mLevelOfsAfter(0), mUnk151C(0), mUnk1520(0), mUnk1524(0), mUnk152C(0.0f),
      mUnk153C(0), mUnk1540(0), mCenterPoint(0.0f, 0.0f, 0.0f), mUnk157C(0), mUnk1580(0), mUnk1584(0), mUnk15B8(0),
      mUnk15E0(0), mUnk15FC(0), mUnk1600(0), mUnk1604(0), mUnk1608(0), mUnk160C(0), mUnk1638(0),
      mUnk163C(0.0f, 0.0f, 0.0f), mUnk1648(0.0f, 0.0f, 0.0f), mUnk166C(0), mBulletSpeed(3.0f), mGrandTime(10),
      mGrandAttackTime(35), mGrandBreathTime(35), mPlayerHateValueSky(100), mPlayerHateValueGrand(100),
      mPlayerHateRatioSky(1.0f), mPlayerHateRatioGrand(1.0f), mUnk16C0(0.2f, 0.0f, 0.0f, 1.0f) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_em203_00_00.csv");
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
    Event::String fileName(fn_8006AFF8(path, name));
    mUnk1660.VFunc01(fileName.c_str());
    mUnk1530.Set(0.0f, 0.0f, 0.0f);
    mUnk162C.LoadRequest("/effect/ef_mb005c.efp");
    mUnk15E4.LoadRequest("/effect/ef_bs049e.efp");
    for (int i = 0; i < 2; i++) {
        mLaserID[i] = 0;
        mTackleID[i] = 0;
        mClawID[i] = 0;
        mBreathID[i] = 0;
        mFlareID[i] = 0;
        mThunderBoltID[i] = 0;
    }
    mColliCapsule.ClearFlags(0x80000000);
}

Em203GreaterDaemonRed::~Em203GreaterDaemonRed() {}

bool Em203GreaterDaemonRed::Query() {
    if (!fn_8013655C() && !mUnk1660.IsLoading() && !mUnk15BC.IsLoading() && !mUnk15C8.IsLoading() &&
        !mUnk162C.IsLoading() && !mUnk15E4.IsLoading()) {
        fn_80288E30(1.0f);
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        GameScene* scene = GameTask::GetInstance() != 0 ? GameTask::GetInstance()->GetScene() : 0;
        if (mUnk1660.GetBuffer() != 0 && scene != 0) {
            atn::Csv csv(mUnk1660.GetBuffer(), mUnk1660.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "HoverSpeed") == 0) {
                    mHoverSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "BulletSpeed") == 0) {
                    mBulletSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "LimitAngle") == 0) {
                    mLimitAngle = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "StunTime") == 0) {
                    mStunTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandTime") == 0) {
                    mGrandTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandAttackTime") == 0) {
                    mGrandAttackTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandBreathTime") == 0) {
                    mGrandBreathTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBoltAreaRadius") == 0) {
                    mThunderBoltAreaRadius = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBoltNum") == 0) {
                    mThunderBoltNum = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBoltMax") == 0) {
                    mThunderBoltMax = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBrankTime") == 0) {
                    mThunderBrankTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderChargeTime") == 0) {
                    mThunderChargeTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderTimeLag") == 0) {
                    mThunderTimeLag = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "PlayerHateValueSky") == 0) {
                    mPlayerHateValueSky = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "PlayerHateValueGrand") == 0) {
                    mPlayerHateValueGrand = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "PlayerHateValueAttHate") == 0) {
                    mPlayerHateValueAttHate = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "PlayerHateRatioSky") == 0) {
                    mPlayerHateRatioSky = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "PlayerHateRatioGrand") == 0) {
                    mPlayerHateRatioGrand = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "PlayerHateRatioAttHate") == 0) {
                    mPlayerHateRatioAttHate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "RecoverHPRateForStun") == 0) {
                    mRecoverHPRateForStun = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "FlySkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[0].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "GroundSkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[1].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "StunHPRate") == 0) {
                    float rate = 0.0f;
                    do {
                        rate = atn::atof(csv.GetNextCell());
                        mStunHPRate.push_back(rate);
                    } while (rate != 0.0f);
                } else if (strcmp(cell, "RecoverHPRate") == 0) {
                    float rate = 0.0f;
                    do {
                        rate = atn::atof(csv.GetNextCell());
                        mRecoverHPRate.push_back(rate);
                    } while (rate != 0.0f);
                } else if (strcmp(cell, "HighInsideHoverPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* hoverPoint = scene->FindPoint(id);
                        if (hoverPoint != 0) {
                            mHighInsideHoverPoint.push_back(hoverPoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "HoverDirection") == 0) {
                    int direction = 0;
                    do {
                        direction = atn::atoi(csv.GetNextCell());
                        mHoverDirection.push_back(direction);
                    } while (direction != 0);
                } else if (strcmp(cell, "CenterPoint") == 0) {
                    const GameScene::Point* center = scene->FindPoint(atn::atoi(csv.GetNextCell()));
                    if (center != 0) {
                        mCenterPoint = center->mPosition;
                    }
                } else if (strcmp(cell, "LaserID") == 0) {
                    mLaserID[0] = db::GetSkill(::atoi(csv.GetNextCell()));
                    mLaserID[1] = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "TackleID") == 0) {
                    mTackleID[0] = db::GetSkill(::atoi(csv.GetNextCell()));
                    mTackleID[1] = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "ClawID") == 0) {
                    mClawID[0] = db::GetSkill(::atoi(csv.GetNextCell()));
                    mClawID[1] = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "BreathID") == 0) {
                    mBreathID[0] = db::GetSkill(::atoi(csv.GetNextCell()));
                    mBreathID[1] = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "FlareID") == 0) {
                    mFlareID[0] = db::GetSkill(::atoi(csv.GetNextCell()));
                    mFlareID[1] = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "ThunderBoltID") == 0) {
                    mThunderBoltID[0] = db::GetSkill(::atoi(csv.GetNextCell()));
                    mThunderBoltID[1] = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "LevelOfsBefore") == 0) {
                    mLevelOfsBefore = ::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "LevelOfsAfter") == 0) {
                    mLevelOfsAfter = ::atoi(csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        const GameScene::Point* point = scene != 0 ? scene->FindPoint(600) : 0;
        if (point != 0) {
            mUnk1654 = point->mPosition;
        } else {
            mUnk1654.Set(0.0f, 0.0f, 0.0f);
        }
        vfunc60();
        return true;
    }
    return false;
}

void Em203GreaterDaemonRed::LoopExecute() {
    if (GameTask::instance_->GetLocalFlag(230) == 1) {
        GameTask::instance_->SetLocalFlag(230, 2);
        GameTask* game = GameTask::instance_;
        game->mCamera.mTarget = 0;
        game->mCamera.mAttention.mEnable = false;
        mUnk1524 = 0;
        mUnk14C8 = 1;
        mPosition = mCenterPoint;
        mRotation = atn::Vector3(0.0f, 0.0f, 0.0f);
        if (mActionMode == 0x16) {
            mActionMode = 0x16;
            ResetAction();
            SetControlMode(3);
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            mStatus.ClearCondition(0x20);
            mStatus.mHP = 1.0f;
        } else {
            StartGroundWait();
            mUnk14C4 = 6;
            PlayerTask* player = PlayerManager::instance_->fn_8054A340(1);
            if (player == 0) {
                player = PlayerManager::instance_->GetHead();
            }
            BattleTask* battle = BattleTask::instance_;
            int hitId = battle->GetHitId();
            battle->Explode(player, db::GetSkill(0x6C2), hitId, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
    }
    mUnk1520--;
    if (mUnk1584 != 0 && fn_8029B704() != 0) {
        mUnk1584 = 0;
        mUnk1580 = 0;
    }
    mUnk14B0 = mAIData.mTarget;
    if (mUnk14B0 == 0) {
        mUnk14B0 = PlayerManager::instance_->GetHead();
    }
    mUnk14B8++;
    if (PlayerManager::instance_ != 0) {
        PlayerTask* player = PlayerManager::instance_->fn_8054A340(1);
        if (player != 0) {
            if ((mStatus.mUnk0C & 0x20) == 0x20) {
                player->mStatus.mUnk2FC = 1.0f;
            } else {
                player->mStatus.fn_8012F034(0.0002f);
                player->mStatus.mUnk2FC = 3.0f;
            }
        }
    }
    if (mUnk14C8 != 0) {
        mStatus.fn_80133B30(mLevelOfsBefore);
    } else {
        mStatus.fn_80133B30(mLevelOfsAfter);
    }
    if (mAIData.mUnkC0 == 0 || mUnk14B0 == 0) {
        SetControlMode(3);
    } else if (mUnk14B0 != 0) {
        switch (mActionMode) {
        case 6:
        case 7:
            fn_802953C8();
            MoveHeight();
            fn_80296DB8();
            break;
        case 9:
            fn_80297474();
            break;
        case 8:
            fn_802953C8();
            fn_80297114();
            break;
        case 10:
            fn_8029795C();
            break;
        case 11:
            fn_80298580();
            break;
        case 14:
            fn_80298850();
            mUnk15FC++;
            break;
        case 15:
            fn_80298B10();
            mUnk15FC++;
            break;
        case 16:
            fn_80298E98();
            mUnk15FC++;
            break;
        case 12:
            if ((mStatus.mUnk0C & 4) != 4 && mUnk14C8 == 0) {
                mUnk14C4 = 5;
                ResetAction();
                mActionMode = 13;
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 10, 0.0f, 0, 0, 0.1f, 1);
                SetControlMode(6);
                mUnk560 = 4;
                SelectFarPoint();
                mUnk1530 = mUnk1540->mPosition - mPosition;
                mUnk15FC = 0;
            } else {
                fn_80296B8C(1);
            }
            mUnk15FC++;
            break;
        case 13:
            fn_80299134();
            break;
        case 17:
            fn_802992F8();
            break;
        case 19:
            fn_802995D4();
            break;
        case 20:
            fn_802997B8();
            break;
        case 21:
            fn_80299A7C();
            break;
        case 2:
            vfunc57();
            break;
        case 23:
            fn_8029A0A8();
            break;
        case 22:
            break;
        default:
            fn_802953C8();
            MoveHeight();
            if (mUnk1520 <= 0) {
                fn_80296268();
            }
            break;
        }
    }
    fn_8014C540();
    fn_80145334();
    vfunc60();
    MapTask* map = GameTask::instance_ != 0 ? GameTask::instance_->GetCurrentMap() : 0;
    if (map != 0) {
        int level = (float)__fabs(mUnk14B0->mPosition.y - mPosition.y) < 20.0f ? 1 : 2;
        if (level != map->mUnk0E0) {
            map->fn_804A04AC(level, 15, -1, 0);
            map->mUnk0E8 = level;
        }
    }
}

void Em203GreaterDaemonRed::Draw() {
    if (mUnk14C8 != 0) {
        mModel.fn_80092954("em203_bodylight")->SetUnk18(ToGXColor(mUnk16C0));
        mModel.fn_80092954("em203_wing1light")->SetUnk18(ToGXColor(mUnk16C0));
        mModel.fn_80092954("em203_wing2light")->SetUnk18(ToGXColor(mUnk16C0));
    } else {
        atn::Color color(0.5f, 0.5f, 0.5f, 1.0f);
        mModel.fn_80092954("em203_bodylight")->SetUnk18(ToGXColor(color));
        mModel.fn_80092954("em203_wing1light")->SetUnk18(ToGXColor(color));
        mModel.fn_80092954("em203_wing2light")->SetUnk18(ToGXColor(color));
    }
    for (int i = 0; i < 12; i++) {
        mModel.fn_8009373C(sLightMaterials[i], mUnk14C8 == 0);
    }
    if (mUnk14C8 != 0) {
        StopModelEfp(1);
    }
    fn_80149A30();
}

void Em203GreaterDaemonRed::fn_802953C8() {
    const CharaTask* target = mUnk14B0;
    atn::Vector3 direction(target->mPosition.x - mPosition.x, 0.0f, target->mPosition.z - mPosition.z);
    if (IsZero(direction)) {
        mRotation = lbl_807C7030;
        return;
    }
    atn::Vector3 rotation(GetRotation(direction));
    float targetAngle = rotation.y;
    float angle = atn::NormalizeAngle(targetAngle - mRotation.y);
    if (Abs(angle) <= PI / 60.0f) {
        mRotation.y = targetAngle;
    } else if (angle <= 0.0f) {
        mRotation.y -= PI / 60.0f;
    } else {
        mRotation.y += PI / 60.0f;
    }
}

void Em203GreaterDaemonRed::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 0x16 || mActionMode == 2 || mActionMode == 0x17) {
        return;
    }
    unsigned int condition = mStatus.mUnk0C & 4;
    bool down = condition == 4;
    info.mUnk10 = lbl_807C7030;
    info.mUnk50 |= 0x10;
    fn_80151448(info, a);
    DamagedSub(info);
    if (info.mSkill != 0 && mUnk14C8 == 0) {
        if ((info.mSkill->mUnkAC & 0x40000) == 0x40000) {
            if (mUnk14C4 != 6) {
                mActionMode = 0x14;
                ResetAction();
                SetControlMode(6);
                mUnk560 = 4;
                mUnk590 = BattleTask::instance_->GetHitId();
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 0.5f);
                mModel.SetMotion(0, 0x37, 0.0f, 0, 0, 0.1f, 1);
                atn::Vector3 move(0.0f, -80.0f, 0.0f);
                mUnk1530 = move;
                atn::EffectManager::instance_->GroupClear(this, -2, 1);
            }
        } else if (!down && (mStatus.mUnk0C & 4) == 4) {
            ResetAction();
            mActionMode = 0x13;
            SetControlMode(3);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x37, 0.0f, 0, 0, 0.1f, 1);
            mStatus.fn_80133130(4, 600, 0);
            mUnk14C4 = 6;
        }
    }
}

void Em203GreaterDaemonRed::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        if (mActionMode != 0x16 && mActionMode != 2) {
            fn_8029B59C();
        }
        mStatus.ClearCondition(0x20);
        mStatus.mHP = 1.0f;
    }
}

void Em203GreaterDaemonRed::vfunc60() {
    mUnk614 = mPosition + mUnk5A4;
    mUnk620 = mUnk5B0;
    mUnk614.y += mUnk620;
    atn::Vector3 start;
    atn::Vector3 end;
    start = (mModel.GetNodeMatrix("leftfoot")->GetTranslation() + mModel.GetNodeMatrix("rightfoot")->GetTranslation()) * 0.5f;
    end = mModel.GetNodeMatrix("head")->GetTranslation();
    mColliCapsule.Set(start, end, mUnk620);
}

void Em203GreaterDaemonRed::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = 5.0f;
    sphere.mPosition = mModel.GetNodeMatrix("tail")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 5.0f;
    sphere.mPosition = mModel.GetNodeMatrix("rightmiddle1")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 5.0f;
    sphere.mPosition = mModel.GetNodeMatrix("leftmiddle1")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 20.0f;
    sphere.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mModel.GetNodeMatrix("leftfoot")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mModel.GetNodeMatrix("rightfoot")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 1;
}

void Em203GreaterDaemonRed::UpdateDamageSphere() {
    if (mDamageSpheres.empty()) {
        return;
    }
    int i = 0;
    mDamageSpheres[i].mRadius = 25.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("tail")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 12.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 8.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("rightmiddle1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 8.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("leftmiddle1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 20.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 10.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("leftfoot")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 10.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("rightfoot")->GetTranslation();
}

atn::Vector3 Em203GreaterDaemonRed::GetTargetPosition(int a) const {
    atn::Vector3 position(mPosition);
    if (a == 0) {
        position = mModel.GetNodeMatrix("head")->GetTranslation();
    } else {
        position = mModel.GetNodeMatrix("tail")->GetTranslation();
    }
    return position;
}

void Em203GreaterDaemonRed::fn_80296268() {
    if (mUnk14B0 == 0) {
        return;
    }
    if (mUnk14C4 == 0) {
        if (SelectFarPoint()) {
            fn_8029A674(0);
        }
        mUnk14C4 = 2;
        mUnk14C0 = 0;
    } else if (mUnk14C4 == 1) {
        if (SelectFarPoint()) {
            fn_8029A674(1);
        }
        mUnk14C4 = 2;
        mUnk14C0 = 1;
    } else if (mUnk14C4 == 6) {
        fn_8029A788();
    } else if (mUnk14C4 == 2) {
        int next = 0;
        if (!mSkillList[0].empty()) {
            switch (mSkillList[0][mUnk151C]) {
            case 1:
                mUnk15B4 = mFlareID[mUnk14C8];
                if (mUnk15B4 != 0) {
                    mActionMode = 8;
                    ResetAction();
                    SetControlMode(6);
                    mUnk560 = 0x1D;
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.SetMotionSpeed(0, 1.5f);
                    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
                }
                break;
            case 3:
                mActionMode = 9;
                ResetAction();
                SetControlMode(6);
                mUnk560 = 0x1D;
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.5f);
                mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
                mUnk14B4 = 0;
                mSkill = mUnk15B4 = mLaserID[mUnk14C8];
                break;
            case 5:
                fn_8029A788();
                break;
            case 4:
                StartThunderBolt(0x66);
                break;
            }
            mUnk151C++;
            if (mUnk151C >= (int)mSkillList[0].size()) {
                mUnk151C = 0;
            }
            next = mSkillList[0][mUnk151C];
        }
        if (mUnk14C0 == 0) {
            if (next != 5) {
                mUnk14C4 = 0;
            }
        } else if (mUnk14C0 == 1) {
            if (next != 5) {
                mUnk14C4 = 1;
            }
        }
    } else if (mUnk14C4 == 4) {
        StartGroundWait();
    } else if (mUnk14C4 == 5) {
        StartTakeOff();
    }
}

void Em203GreaterDaemonRed::fn_80296B8C(int force) {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 position(mModel.GetNodeMatrix("spine")->GetTranslation());
    atn::Vector3 direction(target - position);
    direction.y = 0.0f;
    float length = direction.fn_8000D3A4();
    if (length < 0.00001f) {
        direction.Set(0.0f, 0.0f, 1.0f);
        length = 0.1f;
    } else {
        direction.fn_800F7FF0();
    }
    bool thunderBolt = false;
    if (!mSkillList[1].empty() && mSkillList[1][mUnk151C] == 4 && !mStatus.fn_8029597C()) {
        thunderBolt = true;
    }
    bool started = false;
    if (thunderBolt) {
        fn_8029B24C();
        started = true;
    } else {
        float limit = mActionMode == 15 ? 0.0f : 0.5f;
        atn::Vector3 front(fn_8014052C());
        if (direction.fn_801A03E8(front) > limit) {
            if (length <= 40.0f + mClawID[mUnk14C8]->mUnk40) {
                if (force == 0 || mUnk14B8 > mGrandAttackTime) {
                    fn_8029A928();
                    started = true;
                }
            } else if (force == 0 || mUnk14B8 > mGrandBreathTime) {
                fn_8029AF6C();
                started = true;
            }
        } else {
            fn_8029AC1C();
            started = true;
        }
    }
    if (started) {
        mUnk151C++;
        if (mUnk151C >= (int)mSkillList[0].size()) {
            mUnk151C = 0;
        }
    }
}

void Em203GreaterDaemonRed::fn_80296DB8() {
    if (mUnk14B4 == 0) {
        atn::Vector3 point(mUnk1540->mPosition);
        LengthXZ(point - mPosition);
        if (mUnk1528 == mUnk1540->mUnk10) {
            mUnk1530 = point - mPosition;
            StartWait();
        } else {
            mUnk152C += 1.0f / mHoverSpeed;
            float rate = 0.5f * (1.0f + (float)sin(PI * mUnk152C - PI / 2.0f));
            mPosition = (mUnk1540->mPosition - mUnk154C) * rate + mUnk154C;
            if (mUnk152C >= 1.0f) {
                mUnk1528 = mUnk1540->mUnk10;
            }
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk14B8 <= (int)mHoverSpeed) {
            mPosition += mUnk1530 * (1.0f / mHoverSpeed);
        } else {
            StartWait();
        }
    }
}

void Em203GreaterDaemonRed::fn_80297114() {
    if (mUnk14B4 == 0) {
        if (IsChargeEnd() && mModel.GetMotionFrame(0) >= 28.0f) {
            SetControlMode(6);
            mUnk560 = 0x1E;
            mUnk14B4 = 1;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            StartWait();
        } else if (mModel.GetMotionFrame(0) >= 31.0f && mModel.GetMotionFrame(0) < 32.0f &&
                   mUnk15B4 == mFlareID[mUnk14C8]) {
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            atn::swprintf(text, lbl_8087F1E4->GetText(106), mUnk60->mName);
            BattleTask::instance_->fn_80109828((const char*)text);
            atn::Vector3 position(mModel.GetNodeMatrix("chin")->GetTranslation());
            atn::Vector3 target(mUnk14B0->GetPosition());
            atn::Vector3 direction(target - position);
            direction.GetNormalize();
            mStatus.mUnkE8.mUnk2C = 7.0f;
            mUnk12CC = 0.0f;
            BattleTask::instance_->Throw(this, mUnk15B4, position, direction, 0, 0x100, 0, 0.0f, 1.0f);
        }
    }
}

void Em203GreaterDaemonRed::fn_80297474() {
    if (mUnk14B4 == 0) {
        if (IsChargeEnd() && mModel.GetMotionFrame(0) >= 28.0f) {
            SetControlMode(6);
            mUnk560 = 0x1E;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
            mUnk14B4 = 1;
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mUnk14B4 = 2;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.5f);
            mModel.SetMotion(0, 2, 1.0f, 1, 0, 0.1f, 1);
            mUnk14B8 = 0;
            atn::EffectManager::instance_->GroupClear(this, 1002, 1);
            mUnk14B4 = 2;
        } else if (mModel.GetMotionFrame(0) >= 10.0f && mModel.GetMotionFrame(0) < 11.0f) {
            if (GameTask::instance_->GetLocalFlag(151) == 0) {
                GameTask::instance_->SetLocalFlag(151, 1);
            }
        } else if (mModel.GetMotionFrame(0) >= 32.0f && mModel.GetMotionFrame(0) < 33.0f) {
            fn_80232B7C(this, 1002);
            atn::EffectManager::instance_->PlayEfp(mUnk15BC, &mModel, atn::Vector3(0.0f, 0.0f, 30.0f), lbl_807C7030, 1.0f);
        } else if (mModel.GetMotionFrame(0) >= 47.0f && mModel.GetMotionFrame(0) < 48.0f) {
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            atn::swprintf(text, lbl_8087F1E4->GetText(108), mUnk60->mName);
            BattleTask::instance_->fn_80109828((const char*)text);
            atn::EffectManager::instance_->GroupClear(this, 1002, 1);
            fn_80232B7C(this, 1002);
            atn::EffectManager::instance_->PlayEfp(mUnk15C8, &mModel, 1.0f);
            fn_8029BE7C();
            for (unsigned int i = 0; i < 32; i++) {
                SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
                if (effect->IsActive() && effect->mOwner->GetType() == 3) {
                    atn::EffectManager::instance_->PlayEfp(mUnk162C, effect->mPosition, effect->mRotation, 1.0f);
                }
            }
        }
    } else if (mUnk14B4 == 2) {
        StartWait();
    }
}

void Em203GreaterDaemonRed::fn_8029795C() {
    if (mUnk14C4 != 6) {
        fn_802953C8();
    }
    if (mUnk14B4 == 0) {
        if (IsChargeEnd() && (mUnk14C4 == 6 || mModel.GetMotionFrame(0) >= 28.0f)) {
            SetControlMode(6);
            mUnk560 = 0x1E;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            if (mUnk14C4 == 6) {
                mModel.SetMotion(0, 0x14D, 0.0f, 0, 0, 0.1f, 1);
            } else {
                mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
            }
            mUnk14B4 = 1;
        }
    } else {
        if (mUnk14B4 == 1) {
            if (mUnk14C4 == 6 || mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                SetControlMode(6);
                mUnk560 = 4;
                mUnk14B4 = 2;
                mUnk15D4.clear();
                mUnk14B8 = 0;
            }
        } else if (mUnk14B4 == 2) {
            if (mUnk14B8 >= mThunderBrankTime) {
                mUnk14B4 = 3;
                mUnk14B8 = 0;
            }
        } else if (mUnk14B4 == 3) {
            if (mThunderBoltMax * mThunderBoltNum >= (int)mUnk15D4.size() && mUnk14B8 % mThunderTimeLag == 0) {
                ThunderBolt bolt;
                if (mUnk15D4.empty()) {
                    bolt.mPosition = mUnk14B0->mPosition;
                    bolt.mTime = mUnk15E0;
                } else {
                    float step = 2.0f * mThunderBoltAreaRadius / 6.0f;
                    int x = rand() % (int)(2.0f * mThunderBoltAreaRadius / step);
                    int z = rand() % (int)(2.0f * mThunderBoltAreaRadius / step);
                    atn::Vector3 center(mUnk14B0->GetPosition());
                    center += (GameTask::instance_->mCamera.mCamera.GetTarget() - center) * 0.5f;
                    bolt.mPosition = atn::Vector3(center.x - mThunderBoltAreaRadius + step * x, 0.0f,
                                                  center.z - mThunderBoltAreaRadius + step * z);
                    bolt.mTime = mUnk15E0;
                    fn_80232B7C(this, 1000 + mUnk15D4.size() - 1);
                    atn::EffectManager::instance_->PlayEfp(mUnk15E4, mUnk15D4[mUnk15D4.size() - 1].mPosition, mRotation, 1.0f);
                    atn::SE::Play("SE_SP016_001", 1.0f, 0, -1);
                }
                mUnk15D4.push_back(bolt);
            }
            if (!mUnk15D4.empty() && mThunderBoltMax % mUnk15D4.size() == 0 && mUnk14B8 > mThunderTimeLag) {
                mUnk14B8 = 0;
                mUnk14B4 = 2;
            }
        }
        if (mModel.mMotionSets[0].mMotionNo == 0x14D || mModel.mMotionSets[0].mMotionNo == 0x13F) {
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                if (mUnk14C4 == 6) {
                    mModel.SetMotion(0, 0x153, 0.0f, 1, 0, 0.1f, 1);
                } else {
                    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
                }
            } else if (mModel.GetMotionFrame(0) >= 30.0f && mUnk14C4 == 6) {
                mModel.SetMotionSpeed(0, 0.65f);
            }
        }
    }
    for (unsigned int i = 0; i < mUnk15D4.size(); i++) {
        if (mUnk15E0 == mUnk15D4[i].mTime + mThunderChargeTime) {
            atn::EffectManager::instance_->GroupClear(this, 1000 + i, 1);
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, mThunderBoltID[mUnk14C8], battle->GetHitId(), mUnk15D4[i].mPosition, mRotation, 0.0f, 0,
                            30, -1, -1, 1.0f);
            if (i % 3 == 0) {
                GameTask::instance_->SetShake(5, 1.0f, 3.0f);
                atn::SE::Play("SE_EM203_004", 1.0f, 0, -1);
            }
        } else if (mUnk15E0 == mUnk15D4[i].mTime + mThunderChargeTime + 30) {
            atn::EffectManager::instance_->GroupClear(this, 2000 + i, 1);
        }
    }
    int num = mThunderBoltMax * mThunderBoltNum;
    if ((int)mUnk15D4.size() >= num && mUnk15E0 >= mUnk15D4[num - 1].mTime + mThunderChargeTime + 30) {
        for (unsigned int i = 0; i < mUnk15D4.size(); i++) {
            atn::EffectManager::instance_->GroupClear(this, 2000 + i, 1);
            atn::EffectManager::instance_->GroupClear(this, 1000 + i, 0);
        }
        mUnk15D4.clear();
        if (mUnk14C4 == 6) {
            StartGroundWait();
        } else {
            StartWait();
        }
        mUnk15E0 = 0;
    }
    mUnk15E0++;
}

void Em203GreaterDaemonRed::fn_80298580() {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 distance(target - mPosition);
    LengthXZ(distance);
    switch (mUnk14B4) {
    case 0:
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            StartGroundWait();
            return;
        }
        if (mUnk14B8 <= 42) {
            float rate = 1.0f / 42.0f;
            mPosition += mUnk1530 * rate;
        }
        if (mTackleID[mUnk14C8] != 0) {
            if (mModel.GetMotionFrame(0) < 41.0f && mModel.GetMotionFrame(0) >= 40.0f) {
                GameTask::instance_->SetShake(10, 1.0f, 2.0f);
            } else if (mModel.GetMotionFrame(0) < 44.0f) {
                atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
                BattleTask::instance_->Explode(this, mTackleID[mUnk14C8], mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1,
                                               1.0f);
            }
        }
        break;
    }
}

void Em203GreaterDaemonRed::fn_80298850() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartGroundWait();
        return;
    }
    if (mModel.GetMotionFrame(0) <= 20.0f) {
        mRotation.y += atn::NormalizeAngle(mUnk1548 - mUnk1544) / 20.0f;
    } else if ((mModel.GetMotionFrame(0) > 36.0f && mModel.GetMotionFrame(0) < 40.0f) ||
               (mModel.GetMotionFrame(0) > 56.0f && mModel.GetMotionFrame(0) < 60.0f)) {
        atn::Vector3 position(mModel.GetNodeMatrix("spine")->GetTranslation());
        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
        Transform(atn::RotMatrix('y', mRotation.y), direction);
        position += direction * 20.0f;
        BattleTask::instance_->Attack(0, 0, this, mClawID[mUnk14C8], mUnk590, 0.0f, 30, -1);
    } else {
        mUnk590 = BattleTask::instance_->GetHitId();
    }
}

void Em203GreaterDaemonRed::fn_80298B10() {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    float length = direction.fn_8000D3A4();
    direction.fn_800F7FF0();
    float frame = mModel.GetMotionFrame(0);
    if (frame > 21.0f && frame <= 38.0f) {
        mRotation.y += atn::NormalizeAngle(mUnk1548 - mUnk1544) / 17.0f;
        if (length < 70.0f || 90.0f < length) {
            mPosition += direction * 80.0f * 0.2f;
        }
    } else {
        mUnk1548 = GetRotation(direction).y;
    }
    if (frame >= mModel.GetMotionEndFrame(0)) {
        fn_80296B8C(0);
    }
}

void Em203GreaterDaemonRed::fn_80298E98() {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartGroundWait();
        return;
    }
    if (mModel.GetMotionFrame(0) <= 28.0001f) {
        fn_802953C8();
    }
    if (mUnk1584 == 0 && mModel.GetMotionFrame(0) > 42.0f) {
        mUnk1584 = 1;
        mUnk1580 = 33;
        mUnk1588 = BattleTask::instance_->GetHitId();
        atn::Vector3 position(mModel.GetNodeMatrix("chin")->GetTranslation());
        atn::Vector3 front(0.0f, 0.0f, 1.0f);
        Transform(atn::RotMatrix('y', mRotation.y), front);
        position += front * 20.0f;
        position.y = 0.0f;
        mUnk158C = position;
        mUnk1598 = mRotation;
    }
}

void Em203GreaterDaemonRed::fn_80299134() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mUnk14B4 = 1;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
        } else if (mUnk14B8 > 25) {
            float rate = 1.0f / 35.0f;
            mPosition += mUnk1530 * rate;
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mUnk14C4 = 1;
            StartWait();
        }
    }
}

void Em203GreaterDaemonRed::fn_802992F8() {
    if (mUnk14B4 == 0) {
        GameTask* game = GameTask::instance_;
        if (mModel.GetMotionFrame(0) < 24.0f) {
            atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
            if (mUnk1524 == 0) {
                StartAttention(game, this, position);
                mUnk1524 = 1;
            } else {
                game->mCamera.mTarget = this;
                game->mCamera.mAttention.mPosition = position;
            }
        } else if (mUnk1524 != 0) {
            game->mCamera.mTarget = 0;
            game->mCamera.mAttention.mEnable = false;
            mUnk1524 = 0;
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            mUnk14B8 = 0;
            mUnk14B4 = 1;
        }
        if (mModel.GetMotionFrame(0) < 36.0f && mModel.GetMotionFrame(0) >= 35.0f) {
            GameTask::instance_->SetShake(10, 1.0f, 2.0f);
        }
        mPosition.y += mUnk1530.y / mModel.GetMotionEndFrame(0);
    } else if (mUnk14B4 == 1) {
        if (mUnk14B8 > mStunTime * 30) {
            StartGroundWait();
        }
    }
}

void Em203GreaterDaemonRed::fn_802995D4() {
    GameTask* game = GameTask::instance_;
    if (mModel.GetMotionFrame(0) < 20.0f) {
        atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
        if (mUnk1524 == 0) {
            StartAttention(game, this, position);
            mUnk1524 = 1;
        } else {
            game->mCamera.mTarget = this;
            game->mCamera.mAttention.mPosition = position;
        }
    } else if (mUnk1524 != 0) {
        game->mCamera.mTarget = 0;
        game->mCamera.mAttention.mEnable = false;
        mUnk1524 = 0;
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartWait();
    }
}

void Em203GreaterDaemonRed::fn_802997B8() {
    GameTask* game = GameTask::instance_;
    if (mModel.GetMotionFrame(0) < 30.0f) {
        atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
        if (mUnk1524 == 0) {
            StartAttention(game, this, position);
            mUnk1524 = 1;
        } else {
            game->mCamera.mTarget = this;
            game->mCamera.mAttention.mPosition = position;
        }
    } else if (mUnk1524 != 0) {
        game->mCamera.mTarget = 0;
        game->mCamera.mAttention.mEnable = false;
        mUnk1524 = 0;
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartWait();
    }
    if (mModel.GetMotionFrame(0) <= 20.0f) {
        mPosition += mUnk1530 * (1.0f / (20.0f / mModel.GetMotionSpeed(0)));
    } else if (20.0f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 40.0f) {
        mPosition -= mUnk1530 * (1.0f / (20.0f / mModel.GetMotionSpeed(0)));
    }
}

void Em203GreaterDaemonRed::fn_80299A7C() {
    atn::Vector3 target(mCenterPoint);
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    float frame = mModel.GetMotionFrame(0);
    float length = direction.fn_8000D3A4();
    if (frame > 21.0f && frame <= 38.0f) {
        mRotation.y += atn::NormalizeAngle(mUnk1548 - mUnk1544) / 17.0f;
        if (10.0f < length) {
            direction.fn_800F7FF0();
            mPosition += direction * 50.0f * 0.2f;
        }
    } else {
        atn::Vector3 toTarget(mUnk14B0->mPosition.x - mPosition.x, 0.0f, mUnk14B0->mPosition.z - mPosition.z);
        if (!IsZero(toTarget)) {
            mUnk1548 = GetRotation(toTarget).y;
        }
    }
    if (frame >= mModel.GetMotionEndFrame(0)) {
        StartThunderBolt(0x153);
    }
}

void Em203GreaterDaemonRed::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mActionMode = 0x16;
        ResetAction();
        SetControlMode(3);
        mUnk590 = BattleTask::instance_->GetHitId();
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
    } else if (mModel.GetMotionFrame(0) < mModel.GetMotionEndFrame(0) - 10.0f) {
        float rate = mModel.GetMotionFrame(0) / (mModel.GetMotionEndFrame(0) - 10.0f);
        mPosition = atn::Lerp(mUnk163C, mUnk1648, rate);
    }
}

void Em203GreaterDaemonRed::fn_8029A0A8() {
    if (mUnk14B4 >= 2) {
        return;
    }
    float step = 1.0f;
    GameTask::Unk56A8 param;
    SetRenderEffect(param, 1);
    if (mUnk14B4 == 0) {
        if (mUnk14B8 >= 55) {
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 0.5f);
            mModel.SetMotion(0, 0x1E1, 0.0f, 0, 0, 0.01f, 1);
            GameTask* game = GameTask::instance_;
            atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
            StartAttention(game, this, position);
            mUnk14B4 = 1;
        } else if (mUnk14B8 < 40) {
            step = 0.1f;
        }
    } else {
        GameTask* game = GameTask::instance_;
        atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
        game->mCamera.mTarget = this;
        game->mCamera.mAttention.mPosition = position;
        float frame = mModel.GetMotionFrame(0);
        if (frame > 30.0f) {
            game->mCamera.mTarget = 0;
            game->mCamera.mAttention.mEnable = false;
            SetRenderEffect(param, 0);
            atn::RenderConfig::instance_->mFrameStep = 1.0f;
            GameTask::instance_->SetLocalFlag(21, 1);
            mUnk14B4++;
        } else if (frame >= 21.0f && frame <= 22.0f) {
            GameTask::instance_->fn_80370B78(-1, 10, 0, -5.0f);
            step = 0.75f;
        } else if (frame < 15.0f) {
            atn::Vector3 direction(mUnk1638->mPosition.x - mPosition.x, 0.0f, mUnk1638->mPosition.z - mPosition.z);
            direction.fn_800F7FF0();
            mPosition -= direction * 0.5f;
            mPosition.y += 2.5f;
            atn::Vector3 front(fn_8014052C());
            direction = atn::Lerp(front, direction, 0.3f);
            if (frame > 10.0f) {
                mModel.SetMotionSpeed(0, 0.25f);
                step = 0.75f;
            }
        } else {
            mModel.SetMotionSpeed(0, 0.25f);
            step = 0.75f;
            mPosition.y += 2.5f;
        }
    }
    atn::RenderConfig::instance_->mFrameStep = step;
    GameTask::instance_->SetGlobalFlag(909, 0, 0);
}

int Em203GreaterDaemonRed::GetAttackedSpecialType(CharaTask* attacker) {
    return mActionMode == 0x16 ? 9 : 0;
}

void Em203GreaterDaemonRed::StartAttackedSpecialType(int type, CharaTask* attacker) {
    atn::Vector3 direction(mPosition.x - attacker->mPosition.x, 0.0f, mPosition.z - attacker->mPosition.z);
    direction.fn_800F7FF0();
    if (type == 9) {
        mUnk1638 = attacker;
        mActionMode = 0x17;
        ResetAction();
        SetControlMode(3);
        GameTask::instance_->SetGlobalFlag(909, 0, 0);
    }
}

void Em203GreaterDaemonRed::fn_8029A674(int type) {
    if (type == 0) {
        mActionMode = 6;
        mUnk14C0 = 0;
    } else if (type == 1) {
        mActionMode = 7;
        mUnk14C0 = 1;
    }
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
    mUnk154C = mPosition;
}

void Em203GreaterDaemonRed::fn_8029A788() {
    mActionMode = 11;
    ResetAction();
    mUnk15FC = 0;
    SetControlMode(6);
    mUnk560 = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x15E, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target(mUnk14B0->GetPosition());
    target.y = 0.0f;
    mUnk1530 = target - mPosition;
    atn::Vector3 direction(mUnk1530.x, 0.0f, mUnk1530.z);
    direction.fn_800F7FF0();
    mUnk1530 -= direction * 85.0f;
}

void Em203GreaterDaemonRed::fn_8029A928() {
    mActionMode = 14;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x15F, 0.0f, 0, 0, 0.1f, 1);
    mUnk1544 = mRotation.y;
    mUnk1548 = GetTargetAngle();
}

void Em203GreaterDaemonRed::fn_8029AC1C() {
    mActionMode = 15;
    ResetAction();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mUnk1544 = mRotation.y;
    mUnk1548 = GetTargetAngle();
    if (atn::NormalizeAngle(mUnk1548 - mUnk1544) < 0.0f) {
        mModel.SetMotion(0, 0x158, 0.0f, 0, 1, 0.1f, 1);
    } else {
        mModel.SetMotion(0, 0x159, 0.0f, 0, 1, 0.1f, 1);
    }
}

void Em203GreaterDaemonRed::fn_8029AF6C() {
    mActionMode = 16;
    ResetAction();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x160, 0.0f, 0, 0, 0.1f, 1);
    mUnk1544 = mRotation.y;
    mUnk1548 = GetTargetAngle();
}

void Em203GreaterDaemonRed::fn_8029B24C() {
    ResetAction();
    mActionMode = 21;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mUnk1544 = mRotation.y;
    mUnk1548 = GetTargetAngle();
    if (atn::NormalizeAngle(mUnk1548 - mUnk1544) < 0.0f) {
        mModel.SetMotion(0, 0x158, 0.0f, 0, 1, 0.1f, 1);
    } else {
        mModel.SetMotion(0, 0x159, 0.0f, 0, 1, 0.1f, 1);
    }
}

void Em203GreaterDaemonRed::fn_8029B59C() {
    mActionMode = 2;
    ResetAction();
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1E1, 0.0f, 0, 0, 0.1f, 1);
    mUnk1648 = mUnk163C = mPosition;
    atn::Vector3 start(mPosition);
    atn::Vector3 end(mPosition);
    atn::ColliEntry entry;
    start.y += 5.0f;
    end.y -= 10000.0f;
    if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x20000000, 0, 0)) {
        mUnk1648 = entry.mPosition;
    }
}

int Em203GreaterDaemonRed::fn_8029B704() {
    if (mBreathID[mUnk14C8] == 0) {
        return 1;
    }
    if (mUnk1580 >= 120) {
        return 1;
    }
    if (mUnk1580 >= 33) {
        atn::Vector3 direction(0.0f, 0.0f, 30.0f);
        atn::Matrix3x4 matrix;
        atn::SetEuler(matrix, mUnk1598);
        Transform(matrix, direction);
        atn::Vector3 position(mUnk158C + direction * (mUnk1580 - 33));
        BattleTask::instance_->Explode(this, mBreathID[mUnk14C8], mUnk1588, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        BreathHit hit;
        hit.mTime = mUnk1580 + 1;
        hit.mPosition = position;
        mUnk15A8.push_back(hit);
        if (mUnk1580 % 4 == 0) {
            atn::SE::Play("SE_MB003_003", position, 1.0f, 0, -1);
        }
    }
    for (int i = 0; i < mUnk15A8.size(); i++) {
        if (mUnk1580 == mUnk15A8[i].mTime) {
            GameTask::instance_->SetShake(1, 0.2f, 0.1f);
        }
    }
    mUnk1580++;
    return 0;
}

atn::Vector3 Em203GreaterDaemonRed::vfunc20() {
    return mModel.GetNodeMatrix("neck")->GetTranslation() + atn::Vector3(0.0f, 0.0f, 0.0f);
}

void Em203GreaterDaemonRed::fn_8029BE7C() {
    if (mLaserID == 0) {
        return;
    }
    int no = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        atn::Vector3 position(mModel.GetNodeMatrix("spine")->GetTranslation());
        atn::Vector3 offset(0.0f, 0.0f, 30.0f);
        atn::Matrix3x4 rotation;
        atn::SetEuler(rotation, mRotation);
        Transform(rotation, offset);
        atn::Matrix3x4 node(*mModel.GetNodeMatrix("spine"));
        node.m[0][3] = 0.0f;
        node.m[1][3] = 0.0f;
        node.m[2][3] = 0.0f;
        Transform(node, offset);
        position += offset;
        atn::Vector3 direction(0.0f, 0.0f, 10.0f);
        float step = 360.0f / PlayerManager::instance_->GetCount();
        Transform(atn::RotMatrix('y', PI / 2.0f), direction);
        Transform(atn::RotMatrix('z', PI / 180.0f * (step * no)), direction);
        atn::Matrix3x4 matrix;
        atn::SetEuler(matrix, mRotation);
        Transform(matrix, direction);
        HomingParam param;
        PlayerTask* leader = PlayerManager::instance_->GetHead();
        if (leader->GetUnk12A4_10()) {
            if (player != leader) {
                continue;
            }
            param.mTarget = player;
        } else {
            param.mTarget = player->IsUnkD() ? player : leader;
        }
        param.mUnk18 = 10.0f;
        param.mUnk04 = 0.3f;
        param.mUnk0C = mBulletSpeed;
        param.mUnk14 = mLaserID[mUnk14C8]->mUnk5C;
        param.mUnk10 = PI / 180.0f * mLimitAngle;
        BattleTask::instance_->Throw(this, mLaserID[mUnk14C8], position, direction, &param, 0x504, 0, 0.0f, 1.0f);
        no++;
    }
}

int Em203GreaterDaemonRed::fn_8029C564(int arg0) {
    if (mHighInsideHoverPoint.empty()) {
        return 0;
    }
    float minLength = 1e16f;
    int index = -1;
    for (unsigned int i = 0; i < mHighInsideHoverPoint.size(); i++) {
        float length = LengthXZ(mHighInsideHoverPoint[i]->mPosition - mPosition);
        if (length < minLength) {
            minLength = length;
            index = i;
        }
    }
    GameScene* scene = GameTask::instance_->mUnk10D8;
    int no = scene->fn_803C1560(mHighInsideHoverPoint[index]->mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
    mUnk153C = &scene->mUnk98[no - 1];
    return 1;
}

bool Em203GreaterDaemonRed::vfunc55() {
    if (mActionMode == 9 && mUnk14B4 == 1) {
        if (44.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 49.0f) {
            return true;
        }
    } else if (mActionMode == 8 && mUnk14B4 == 1) {
        if (30.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 33.0f) {
            return true;
        }
    }
    return false;
}

void Em203GreaterDaemonRed::GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const {
    positions[0] = mModel.GetNodeMatrix("rightshoulder")->GetTranslation();
    positions[1] = mModel.GetNodeMatrix("spine1")->GetTranslation();
    positions[2] = mModel.GetNodeMatrix("leftshoulder")->GetTranslation();
    positions[3] = mModel.GetNodeMatrix("spine")->GetTranslation();
}

atn::Vector3 Em203GreaterDaemonRed::GetMeteorCameraTargetOffset(float a) const {
    return mModel.GetNodeMatrix("neck")->GetTranslation();
}

atn::Vector3 Em203GreaterDaemonRed::GetKagenuiTargetPosition(const CharaTask* a) const {
    atn::Vector3 position(mModel.GetNodeMatrix("head")->GetTranslation());
    position.y += 10.0f;
    atn::Vector3 direction(fn_8014052C());
    position += direction * 10.0f;
    return position;
}

float Em203GreaterDaemonRed::GetKagenuiTargetRotate(const atn::Vector3& a) const {
    return 0.9424779f + mRotation.y;
}

float Em203GreaterDaemonRed::GetKagenuiCameraAddScale() const {
    return 0.7f;
}

float Em203GreaterDaemonRed::GetMeteorCameraAddScale() const {
    return -7.0f;
}

float Em203GreaterDaemonRed::GetConditionEffScale() const {
    return 4.0f;
}

float Em203GreaterDaemonRed::GetSpecialAttackLimit() {
    return 100.0f;
}
