#include "Em101ElderZesya.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "AIManager.h"
#include "BattleTask.h"
#include "Em101LittleZesya.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "HomingBullet.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "atn/static_vector.h"
#include "chr/ControlMagic.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

extern const atn::Vector3 lbl_807C6B90;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
AiTarget* fn_800185B4(AIManager* manager, const CharaTask* chara, int a);  // target of a character, 0 without one
void fn_8003EA3C(AttackInfo::Unk64* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target, int a,
                 const atn::Vector3& b, int c, int d);  // applies the damage of a skill
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_80102EAC(BattleTask* battle, CharaTask* chara, CharaTask* target, int hate, int a);
void fn_80166A54(CharaTask* chara);
}

static const int sBarrierElement[4] = {3, 0, 1, 4};

static atn::Vector3 sBarrierSize(35.0f, 80.0f, 1.0f);

static inline float LengthXZ(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

static inline void Transform(const atn::Matrix3x4& matrix, atn::Vector3& v) {
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

static inline atn::Matrix3x4 RotAxisMatrix(const atn::Vector3& axis, float angle) {
    atn::Matrix3x4 matrix;
    PSMTXRotAxisRad(matrix.m, (const Vec*)&axis, angle);
    return matrix;
}

// Can the light swords fly to a character. Inlined at 0x80258CE4; the name is descriptive.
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

static inline float GetRate(float value, float max) {
    return value / max;
}

inline void Em101ElderZesya::ResetAction() {
    mUnk14C8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk14D0 = 0;
    mUnk1660 = 0;
}

inline void Em101ElderZesya::EndCamera(GameCamera* camera) {
    camera->mTarget = 0;
    camera->mUnk46C.mState = 0;
    camera->mAttention.mEnable = false;
    mUnk164C = 0;
}

inline void Em101ElderZesya::StartWarp() {
    ResetAction();
    mActionMode = 12;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    fn_80232B7C(this, 0x65);
    atn::EffectManager::instance_->PlayEfp(mUnk15F8, &mModel, 1.0f);
}

inline void Em101ElderZesya::StartBarrier() {
    ResetAction();
    mActionMode = 14;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x67, 0.0f, 0, 0, 0.1f, 1);
}

inline void Em101ElderZesya::StartChant() {
    ResetAction();
    mActionMode = 10;
    SetControlMode(6);
    mUnk560 = 29;
    mSkill = mThunder;
    mUnk1668 = mPosition;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
    mUnkFB8 = 0.0f;
}

inline const GameScene::Point* Em101ElderZesya::GetChantPoint() const {
    const GameScene::Point* point = 0;
    if (mUnk1680 < 4) {
        point = mChantPoint[mUnk1680].mPoint;
    }
    return point;
}

inline void Em101ElderZesya::GetWarpPosition(atn::Vector3& position, float& angle) const {
    const GameScene::Point* point = GetChantPoint();
    if (point != 0) {
        position = point->mPosition;
        angle = point->mRotationY;
    }
}

Em101ElderZesya::Em101ElderZesya(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14C8(0), mBossActPhase(0), mUnk14D0(0), mUnk14D4(0),
      mUnk14F0(0), mUnk14F4(0), mUnk14F8(0), mComboWaitTime(1), mNormalAttack(0), mHighJumpAttack(0), mUnk15EC(0),
      mUnk15F0(0), mUnk15F4(0), mUnk1654(0.0f, 0.0f, 0.0f), mUnk1668(0.0f, 0.0f, 0.0f), mUnk1674(0.0f, 0.0f, 0.0f),
      mUnk1684(0.0f, 0.0f, 0.0f), mUnk1690(0.0f), mUnk1694(0.0f, 0.0f, 0.0f), mUnk16AC(1), mWaitFrame(120),
      mAttackChanceFrame(9.0f) {
    mBarrierColor[0] = atn::Color(0.980392158f, 0.313725501f, 0.235294119f, 1.0f);
    mBarrierColor[1] = atn::Color(0.0784313753f, 0.117647059f, 0.941176474f, 1.0f);
    mBarrierColor[2] = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    mBarrierColor[3] = atn::Color(0.235294119f, 0.392156869f, 0.274509817f, 1.0f);
    mBarrierColor[4] = atn::Color(0.90196079f, 0.823529422f, 0.196078435f, 1.0f);
    mUnk12A5_40 = 1;
    mUnk12AA_08 = 1;
    mUnk164C = 0;
    mUnk1650 = 0;
    mUnk1660 = 0;
    mUnk1680 = 0;
    mUnk16A4 = 0;
    mUnk16A8 = 0;
    mDebugDisp = 0;
    Event::String path("database/chara/special/");
    Event::String name("db_em101_00_00.csv");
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
    mUnk14B4.VFunc01(fileName.c_str());
    atn::MindowsFolder* folder = mUnk16B8.CreateFolder("Em101ElderZesya");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 1000000, 1, 0, 0);
    folder->AddFloat("AttackChanceFrame", &mAttackChanceFrame, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddInt("ComboWaitTime", &mComboWaitTime, 0, 100000, 1, 0, 0);
    folder->AddInt("bossActPhase_", &mBossActPhase, 3, 5, 1, 0, 0);
    folder->AddColorRGB("FireBarrier", &mBarrierColor[0], 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddColorRGB("IceBarrier", &mBarrierColor[1], 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddColorRGB("ForestBarrier", &mBarrierColor[3], 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddColorRGB("HolyBarrier", &mBarrierColor[4], 0.0f, 1.0f, 0.01f, 0, 0);
    mUnk15F8.LoadRequest("ef_bs007a.efp");
    mUnk1604.LoadRequest("ef_bs066e.efp");
    mUnk1610.LoadRequest("ef_bs066c.efp");
    mUnk161C.LoadRequest("ef_sk053a.efp");
    mUnk1628.LoadRequest("ef_sk053b.efp");
    mUnk1634.LoadRequest("ef_sk053c.efp");
    mUnk1640.LoadRequest("ef_sk054d.efp");
    mUnk12AB_20 = 1;
}

Em101ElderZesya::~Em101ElderZesya() {}

bool Em101ElderZesya::Query() {
    if (mUnk14B0 == 0) {
        if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk14B4.IsLoading() &&
            !mUnk15F8.IsLoading() && !mUnk1604.IsLoading() && !mUnk1610.IsLoading() && !mUnk161C.IsLoading() &&
            !mUnk1628.IsLoading() && !mUnk1634.IsLoading()) {
            mStatus.mUnk18 |= 0x1C0;
            mStatus.mUnk18 |= 0x10000;
            mStatus.mUnk18 |= 0xC21D;
            mStatus.mUnk18 |= 0x3800000;
            mActionMode = 0;
            SetControlMode(2);
            fn_80256384();
            mUnk14C8 = 100000;
            if (mUnk1438 != 0) {
                mUnk1438->SetTaskPause(0);
                mUnk1438->FreezeTask();
            }
            mUnk14B0 = 1;
        }
    } else if (mUnk14B0 == 1) {
        for (unsigned int i = 0; i < 4; i++) {
            for (int j = 0; j < 3; j++) {
                for (int k = 0; k < 3; k++) {
                    if (mChantPoint[i].mBarrier.mObjects[j][k] != 0 &&
                        mChantPoint[i].mBarrier.mObjects[j][k]->IsLoading()) {
                        return false;
                    }
                }
            }
        }
        mUnk14B0 = 2;
        return true;
    }
    return false;
}

void Em101ElderZesya::fn_80256384() {
    GameScene* scene = GameTask::instance_->mUnk10D8;
    int count = 0;
    atn::Csv csv(mUnk14B4.GetBuffer(), mUnk14B4.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '\0') {
            if (strcmp(cell, "WaitFrame") == 0) {
                mWaitFrame = ::atoi(csv.GetNextCell());
            }
            if (strcmp(cell, "ComboWaitTime") == 0) {
                mComboWaitTime = ::atoi(csv.GetNextCell());
            } else if (strcmp(cell, "HighJumpAttackPointID") == 0) {
                while (true) {
                    int id = ::atoi(csv.GetNextCell());
                    if (id <= 0) {
                        break;
                    }
                    const GameScene::Point* point = scene->FindPoint(id);
                    if (point != 0) {
                        mHighJumpAttackPoint.push_back(point->mPosition);
                    }
                }
            } else if (strncmp(cell, "ChantPoint", 10) == 0) {
                if (count < 4) {
                    ChantPoint& chantPoint = mChantPoint[count];
                    chantPoint.mPoint = scene->FindPoint(atn::atoi(csv.GetNextCell()));
                    chantPoint.mBarrier.mPoint = scene->FindPoint(atn::atoi(csv.GetNextCell()));
                    for (int j = 0; j < 3; j++) {
                        chantPoint.mBarrier.mObjects[0][j] = new (MEMORY_TAG_12, "", "", 0) atn::ColliObject;
                        chantPoint.mBarrier.mObjects[0][j]->LoadRequest("ef_col02n.hcb");
                        chantPoint.mBarrier.mObjects[1][j] = new (MEMORY_TAG_12, "", "", 0) atn::ColliObject;
                        chantPoint.mBarrier.mObjects[1][j]->LoadRequest("ef_col02n.hcb");
                        for (int i = 0; i < 3; i++) {
                            if (chantPoint.mBarrier.mObjects[i][j] != 0) {
                                chantPoint.mBarrier.mObjects[i][j]->ClearFlags(1);
                                chantPoint.mBarrier.mObjects[i][j]->SetFlags(2);
                                chantPoint.mBarrier.mObjects[i][j]->SetFlags(0x40000000);
                                chantPoint.mBarrier.mObjects[i][j]->SetOwner(this);
                                atn::Matrix3x4 matrix;
                                atn::SetIdentity(matrix);
                                chantPoint.mBarrier.mObjects[i][j]->SetMatrix(matrix);
                            }
                        }
                    }
                    chantPoint.mBarrier.mElement = sBarrierElement[count];
                    count++;
                }
            } else if (strcmp(cell, "LittleID") == 0) {
                EnemyManager* manager = EnemyManager::instance_;
                mUnk16A0 = static_cast<Em101LittleZesya*>(manager->FindByField58(::atoi(csv.GetNextCell())));
                mUnk16A0->mUnk1530 = this;
            } else if (strcmp(cell, "NormalAttackID") == 0) {
                mNormalAttack = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "HighJumpAttackID") == 0) {
                mHighJumpAttack = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "FlareID") == 0) {
                mFlare = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "ThunderID") == 0) {
                mThunder = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "FlarelusID") == 0) {
                mFlarelus = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "LightSwordID") == 0) {
                mLightSword = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "HealID") == 0) {
                mHeal = db::GetSkill(::atoi(csv.GetNextCell()));
            }
        }
    } while (csv.NextLine());
}

void Em101ElderZesya::LoopExecute() {
    mUnk16A4++;
    if (GameTask::instance_->GetLocalFlag(101) == 1) {
        return;
    }
    if (mUnk16A8 > 0) {
        mUnk16A8--;
        if (mUnk16A8 <= 0) {
            GameTask::instance_->SetLocalFlag(101, 1);
            mActionMode = 6;
            mUnk14C8 = 0;
            fn_8016DA4C();
            mColliCapsule.SetFlags(1);
            mUnk14D4 = 1;
            mUnk16A0->fn_8025D6D0();
            mUnk14D8 = mPosition;
            mUnk14E4 = mRotation;
            return;
        }
    } else if (mUnk16A8 == 0 && mUnk14D4 == 0 && mUnk16A0->IsUnk9()) {
        mUnk16A8 = 20;
    }
    if (mAIData.mTarget == 0) {
        mAIData.mTarget = PlayerManager::instance_->GetHead();
    }
    if (mUnk15F0 != 0) {
        if (mUnk1680 < 4) {
            ChantPoint& chantPoint = mChantPoint[mUnk1680];
            if (mUnk15EC == 0) {
                chantPoint.mBarrier.mState = 0;
                if (chantPoint.mBarrier.mPoint != 0) {
                    fn_80259AB4(mUnk1680, 0);
                }
            }
            if (mUnk15EC % 16 == 15) {
                GameTask::instance_->SetShake(10, 0.15f, 0.15f);
                atn::SE::Play("SE_DG036_014", 1.0f, 0, -1);
            }
            mUnk1650 = 1;
            mUnk15EC++;
            if (chantPoint.mBarrier.mPoint != 0) {
                mUnk1654 = chantPoint.mBarrier.mPoint->mPosition;
                mUnk1654.y += 0.5f * sBarrierSize.y;
            }
        }
        if (mUnk15EC >= 20) {
            mUnk15F0 = 0;
        }
    }
    if (mUnk15F4 != 0) {
        if (mUnk1680 < 4) {
            ChantPoint& chantPoint = mChantPoint[mUnk1680];
            mUnk1650 = 1;
            if (chantPoint.mBarrier.mPoint != 0) {
                mUnk1654 = chantPoint.mBarrier.mPoint->mPosition;
                mUnk1654.y += 0.5f * sBarrierSize.y;
            }
        }
        mUnk15EC++;
        if (mUnk15EC >= 20) {
            mUnk15F4 = 0;
        }
    }
    Barrier& barrier = mChantPoint[mUnk1680].mBarrier;
    for (int i = 0; i < 3; i++) {
        atn::Vector3 position;
        atn::Vector3 rotation;
        if (barrier.mPoint != 0) {
            position = atn::Vector3(barrier.mPoint->mPosition);
            position.y += -10.0f;
            rotation = atn::Vector3(0.0f, barrier.mPoint->mRotationY, 0.0f);
        } else {
            position = atn::Vector3(0.0f, -10000.0f, 0.0f);
            rotation = atn::Vector3(0.0f, 0.0f, 0.0f);
        }
        atn::Vector3 offsets[3];
        atn::Matrix3x4 matrix;
        offsets[0] = atn::Vector3(0.0f, 0.0f, 0.0f);
        offsets[1] = atn::Vector3(-sBarrierSize.x, 0.0f, -sBarrierSize.x);
        atn::Matrix3x4 leftMatrix = atn::RotMatrix('y', rotation.y);
        Transform(leftMatrix, offsets[1]);
        offsets[2] = atn::Vector3(sBarrierSize.x, 0.0f, -sBarrierSize.x);
        atn::Matrix3x4 rightMatrix = atn::RotMatrix('y', rotation.y);
        Transform(rightMatrix, offsets[2]);
        float angles[3];
        angles[0] = 0.0f;
        angles[1] = -(float)M_PI / 2.0f;
        angles[2] = (float)M_PI / 2.0f;
        for (int j = 0; j < 3; j++) {
            if (barrier.mObjects[i][j] != 0) {
                atn::Vector3 objectRotation(rotation);
                objectRotation.y += angles[j];
                atn::Vector3 objectPosition = position + offsets[j];
                atn::SetIdentity(matrix);
                atn::Matrix3x4 rotationMatrix;
                atn::SetEuler(rotationMatrix, objectRotation);
                PSMTXConcat(rotationMatrix.m, matrix.m, matrix.m);
                matrix.m[0][3] = objectPosition.x;
                matrix.m[1][3] = objectPosition.y;
                matrix.m[2][3] = objectPosition.z;
                barrier.mObjects[i][j]->SetMatrix(matrix);
                if (IsUnkD() && barrier.mState == i) {
                    barrier.mObjects[i][j]->SetFlags(1);
                } else {
                    barrier.mObjects[i][j]->ClearFlags(1);
                }
            }
        }
    }
    if (mAIData.mUnkC0 != 0 && mAIData.mTarget != 0) {
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            AiTarget* target = lbl_8087EE68 != 0 ? fn_800185B4(lbl_8087EE68, player, 0) : 0;
            if (target != 0 && target->mType == 0 && target->mChara == this) {
                BattleTask::instance_->fn_801028E4(player, this, 200000);
            } else {
                BattleTask::instance_->fn_801028E4(player, mUnk16A0, 200000);
            }
        }
        mUnk14C8++;
        if (mUnk14D4 > 0) {
            mUnk14D4 = 0;
            fn_8016DA4C();
            mActionMode = 6;
            mBossActPhase = 2;
            mUnk14C8 = mWaitFrame;
            mUnk16A0->fn_8025D704();
            PlayerTask* player = PlayerManager::instance_->GetHead();
            fn_80166A54(player);
            AttackInfo::Unk64 damage;
            fn_8003EA3C(&damage, db::GetSkill(4010), this, player, 0, lbl_807C6B90, 0, 0);
            if ((player->mStatus.mUnk0C & 0x20) != 0x20) {
                player->fn_8015ECC4();
            } else {
                player->fn_8015E7A0(-player->fn_8014052C(), -1, 0);
                player->SetDead();
            }
        }
        if (mUnk14F8 != 0) {
            mBossActPhase = 2;
            mUnk14C8 = mWaitFrame;
            mUnk14F8 = 0;
        }
        if (mCtrlMode == 2) {
            SetControlMode(3);
        }
        switch (mActionMode) {
            case 7:
            case 8:
            case 15:
                fn_80258A50();
                break;
            case 10: {
                mSkill = mThunder;
                mUnkFBC = mSkill->mUnkC0;
                mUnkFB8 += 1.0f;
                float maxHeight = 12.0f;
                if (mPosition.y - mUnk1668.y < maxHeight) {
                    mPosition.y += 0.08f;
                }
                if (mUnkFB8 >= mSkill->mUnkC0) {
                    mUnkFB8 = 0.0f;
                    mUnkF7C = mAIData.mTarget;
                    mUnkF6C = mAIData.mTarget->mPosition;
                    ResetAction();
                    mActionMode = 11;
                    SetControlMode(3);
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.SetMotionSpeed(0, 1.0f);
                    mModel.SetMotion(0, 0x6B, 0.0f, 0, 0, 0.1f, 1);
                    atn::EffectManager::instance_->GroupClear(this, 0, 1);
                }
                break;
            }
            case 11:
                fn_80258F1C();
                break;
            case 12:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    fn_8025941C();
                }
                break;
            case 13:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mActionMode = 6;
                    mUnk14C8 = 0;
                }
                break;
            case 9:
                fn_8025922C();
                break;
            case 14:
                if (mModel.GetMotionFrame(0) < 25.0f) {
                    mUnk1650 = 1;
                    mUnk1654 = mPosition;
                    mUnk1654.y += 25.0f;
                }
                if ((float)__fabs(mModel.GetMotionFrame(0) - 24.0f) < FLT_EPSILON) {
                    mUnk15F0 = 1;
                    mUnk15EC = 0;
                } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mActionMode = 6;
                    mUnk14C8 = 0;
                }
                break;
            case 16:
                if (mAIData.mTarget != 0) {
                    fn_80139560();
                }
                break;
            default:
                if (mCtrlMode != 6) {
                    if (mCtrlMode == 7) {
                        SetControlMode(3);
                    } else if (mUnk14C8 > mWaitFrame) {
                        fn_80258574();
                    }
                }
                if (mCtrlMode != 3) {
                    fn_80139560();
                }
                break;
        }
    }
    fn_8014C540();
    fn_80145334();
    GameTask* game = GameTask::instance_;
    GameCamera* camera = &game->mCamera;
    if (mUnk1650 != 0) {
        if (mUnk164C == 0) {
            camera->mTarget = this;
            camera->StartAttention(mUnk1654);
            mUnk164C = 1;
        } else {
            camera->mTarget = this;
            camera->mAttention.mPosition = mUnk1654;
        }
    } else if (mUnk164C != 0) {
        camera->mTarget = 0;
        camera->mAttention.mEnable = false;
        mUnk164C = 0;
        camera->mUnk46C.mState = 0;
    }
    mUnk1650 = 0;
}

atn::Vector3 Em101ElderZesya::GetTargetPosition(int a) const {
    atn::Vector3 position(mPosition);
    const Barrier& barrier = mChantPoint[mUnk1680].mBarrier;
    if (barrier.mState != 2 && barrier.mPoint != 0) {
        position = barrier.mPoint->mPosition;
        position.y += 0.8f * sBarrierSize.y;
        return position;
    }
    position = mDamageSpheres[0].mPosition;
    return position;
}

int Em101ElderZesya::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                       const atn::Vector3& b) const {
    const Barrier& barrier = mChantPoint[mUnk1680].mBarrier;
    if (barrier.mState != 2 && barrier.mPoint != 0) {
        atn::Vector3 difference = a - barrier.mPoint->mPosition;
        difference.y = 0.0f;
        if (difference.fn_8000D3A4() < sBarrierSize.x && skill->mUnk74[barrier.mElement] < 0.5f) {
            return 4;
        }
    }
    return 0;
}

void Em101ElderZesya::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = mUnk5B0;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += sphere.mRadius;
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mPosition;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 1;
}

void Em101ElderZesya::UpdateDamageSphere() {
    if (mDamageSpheres.empty()) {
        return;
    }
    const Barrier& barrier = mChantPoint[mUnk1680].mBarrier;
    mDamageSpheres[0].mRadius = mUnk5B0;
    mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
    if ((mStatus.mUnkE8.mUnk9C & 0x40) == 0x40) {
        mDamageSpheres[0].mPosition.y -= mDamageSpheres[0].mRadius;
    } else {
        mDamageSpheres[0].mPosition.y += mDamageSpheres[0].mRadius;
    }
    if (barrier.mState != 2) {
        mDamageSpheres[0].mPosition.y -= 10000.0f;
        mUnk12A8_20 = 0;
    } else {
        mUnk12A8_20 = 1;
    }
    if (barrier.mPoint != 0) {
        mDamageSpheres[1].mRadius = 30.0f;
        mDamageSpheres[1].mPosition = barrier.mPoint->mPosition;
        mDamageSpheres[1].mPosition.y += 30.0f;
        mDamageSpheres[1].mPosition.y += -10.0f;
        atn::Vector3 offset(0.0f, 0.0f, -1.0f);
        Transform(atn::RotMatrix('y', barrier.mPoint->mRotationY), offset);
        mDamageSpheres[1].mPosition += offset;
        mDamageSpheres[1].mUnk00 = 0;
        if (barrier.mState == 2) {
            mDamageSpheres[1].mPosition.y += -10000.0f;
            mDamageSpheres[1].mUnk00 |= 8;
        }
    }
}

void Em101ElderZesya::fn_80258574() {
    if (mUnk14F4 != 0) {
        mUnk1680++;
        if (mUnk1680 >= 4) {
            mUnk1680 = 0;
        }
        mBossActPhase = 0;
        mUnk14F4 = 0;
        mUnk16AC = 0;
    }
    atn::Vector3 target(mAIData.mTarget->GetPosition());
    float length = (target - mPosition).fn_8000D3A4();
    switch (mBossActPhase) {
        case 0:
            StartWarp();
            mBossActPhase = 1;
            break;
        case 1:
            StartBarrier();
            mBossActPhase = 3;
            break;
        case 2: {
            mActionMode = 9;
            ResetAction();
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            const wchar_t* format = lbl_8087F1E4->GetText(79);
            atn::swprintf(text, format, mUnk60->mName);
            BattleTask::instance_->fn_80109828((const char*)text);
            fn_802598DC();
            StartCharge(mHighJumpAttack, 0, &mUnk1694);
            Em101LittleZesya::Reservation reservation;
            reservation.mAction = 1;
            reservation.mPosition = mUnk1694;
            reservation.mFrame = 2;
            mUnk16A0->fn_8025FE30(reservation);
            break;
        }
        case 3:
            StartChant();
            break;
        case 4:
            StartChant();
            mBossActPhase = 5;
            break;
        case 5:
            StartChant();
            mBossActPhase = 3;
            break;
    }
    mUnk16A0->mUnk14EC = mBossActPhase;
}

void Em101ElderZesya::fn_80258A50() {
    if (mCtrlMode == 6) {
        if (mUnk560 == 30 && mSkill == mLightSword) {
            const db::Skill* skill = mSkill;
            chr::ControlMagic* control = static_cast<chr::ControlMagic*>(mControl.get());
            bool isThrow = false;
            if (!control->IsUnk1D() && mModel.GetMotionFrame(0) >= 24.0f) {
                isThrow = true;
            }
            if (isThrow) {
                fn_8016DA4C();
                control->SetUnk1D(true);
                atn::Vector3 position(mPosition);
                position.y += 30.0f;
                atn::Vector3 forward = fn_8014052C();
                forward.y += 1.0f;
                forward.fn_800F7FF0();
                int count = 10;
                for (int i = 0; i < count; i++) {
                    float rate = (i - 0.5f * (count - 1)) / (0.5f * (count - 1));
                    atn::Vector3 direction(forward);
                    atn::Vector3 axis = fn_8014052C();
                    Transform(RotAxisMatrix(axis, (float)M_PI / 4.0f * rate), direction);
                    HomingParam param;
                    param.mTarget = control->GetUnk14();
                    if (i > 0) {
                        atn::static_vector<CharaTask*, 16> targets;
                        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0;
                             player = player->GetNext()) {
                            if (IsTarget(player)) {
                                targets.push_back(player);
                                if (targets.full()) {
                                    break;
                                }
                            }
                        }
                        if (targets.size() != 0) {
                            param.mTarget = targets[rand() % targets.size()];
                        }
                    }
                    param.mUnk18 = rand() % 3 + 5;
                    param.mUnk10 = 0.188495561f;
                    BattleTask::instance_->Throw(this, skill, position, direction, &param, 0x44, 0, 0.0f, 1.0f);
                }
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                SetProgramControl(new (MEMORY_TAG_1, "", "", 0) chr::ControlMagicEnd(this));
            }
        }
    } else {
        mActionMode = 6;
        mUnk14C8 = 0;
    }
    fn_80139560();
}

void Em101ElderZesya::fn_80258F1C() {
    mSkill = mThunder;
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        atn::EffectManager::instance_->GroupClear(this, 1000, 1);
        mUnkFB8 = 0.0f;
        mActionMode = 6;
        mUnk14C8 = 0;
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMagicEnd(this));
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 12.0f) < FLT_EPSILON) {
        mUnk1674 = mAIData.mTarget->mPosition;
        atn::Vector3 start = mUnk1674 + atn::Vector3(0.0f, 1.0f, 0.0f);
        atn::Vector3 end = mUnk1674 + atn::Vector3(0.0f, -100.0f, 0.0f);
        atn::ColliEntry entry;
        if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x80000000, 0, 0)) {
            mUnk1674 = entry.mPosition;
        }
        mUnk1674 += atn::Vector3(0.0f, 0.0f, 1.0f);
        fn_80232B7C(this, 1000);
        atn::EffectManager::instance_->PlayEfp(mUnk1604, mUnk1674, mRotation, 1.0f);
        atn::SE::Play("SE_SP016_001_2", 1.0f, 0, -1);
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 62.0f) < FLT_EPSILON) {
        fn_80232B7C(this, 1000);
        atn::EffectManager::instance_->PlayEfp(mUnk1610, mUnk1674, mRotation, 1.0f);
        BattleTask::instance_->Explode(this, mSkill, mUnk590, mUnk1674, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em101ElderZesya::fn_8025922C() {
    GameTask* game = GameTask::instance_;
    GameCamera* camera = &game->mCamera;
    if (mCtrlMode == 6) {
        if (mUnk560 == 14) {
            atn::Vector3 position(mPosition);
            position.y += 15.0f;
            if (mUnk164C == 0) {
                GameCamera::Param param = camera->mDefaultParam;
                param.mPitch = -0.436332315f;
                param.mAngleOfView = 0.785398185f;
                param.mLength = 15.0f;
                param.mOffsetY = 8.0f;
                camera->mTarget = this;
                camera->StartParamChange(param, 0.05f);
            }
            mUnk1650 = 1;
            mUnk1654 = mPosition;
            mUnk1654.y += 25.0f;
        }
    } else {
        if (mUnk164C != 0) {
            EndCamera(camera);
        }
        mUnk14F4 = 1;
        mActionMode = 6;
        mUnk14C8 = 0;
    }
    fn_80139560();
}

void Em101ElderZesya::fn_8025941C() {
    ResetAction();
    mActionMode = 13;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    GetWarpPosition(mUnk1684, mUnk1690);
    atn::ColliEntry entry;
    mPosition = mUnk1684;
    atn::Vector3 end = atn::Vector3(0.0f, -100.0f, 0.0f) + mUnk1684;
    if (fn_8004ED34(lbl_8087EE98, &entry, &mUnk1684, &end, 0x80000000, &mColliCapsule, 0)) {
        mPosition = entry.mPosition;
    }
    mRotation.y = mUnk1690;
    fn_80232B7C(this, 0x65);
    atn::EffectManager::instance_->PlayEfp(mUnk15F8, &mModel, 1.0f);
}

void Em101ElderZesya::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 12 || mActionMode == 13 || mActionMode == 9) {
        info.mUnk10 *= 0.0f;
        info.mUnk64.mUnk00 = 3;
        info.mUnk90 = 0;
        info.mUnk84 = 2;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk64.mUnk04 = 0;
        return;
    }
    if (info.mUnk40 != 0) {
        const Barrier& barrier = mChantPoint[mUnk1680].mBarrier;
        if (barrier.mState == 0) {
            if (info.mUnk44 == 0) {
                info.mAttacker->StartGuarded(1);
                info.mUnk64.mUnk00 = 4;
                info.mUnk90 = 0;
                info.mUnk64.mUnk04 = 0;
            } else if (info.mUnk44 == 2 && info.mSkill->mUnk74[barrier.mElement] > 0.5f) {
                fn_80259AB4(mUnk1680, 2);
                mUnk15F4 = 1;
                mUnk15EC = 0;
                if (GameTask::instance_->GetLocalFlag(200) == 0) {
                    GameTask::instance_->SetLocalFlag(200, 1);
                }
            }
        }
        return;
    }
    CharaTask::Damaged(info, a);
    mUnk14C8 += 30;
    mUnk14F0 += info.mUnk64.mUnk04;
    if ((float)mUnk14F0 / mStatus.mUnkE8.mUnk84 > 0.1f) {
        mUnk14F8 = 1;
        mUnk14F0 = 0;
    }
    if (GetRate(mStatus.mHP, mStatus.mUnkE8.mUnk84) < 0.1f) {
        GameTask::instance_->SetLocalFlag(210, 1);
        for (unsigned int i = 0; i < 4; i++) {
            fn_80259AB4(i, 2);
        }
    }
    if (info.mUnk64.mUnk04 > 0) {
        fn_80102EAC(BattleTask::instance_, mUnk16A0, info.mAttacker, 100, -1);
    }
    if (mCtrlMode == 6) {
        if (mUnk560 == 22 || mUnk560 == 23 || mUnk560 == 20) {
            if (mUnk560 == 23) {
                fn_8015E4B0(mUnk6B8, -1);
            }
            mActionMode = 0;
            ResetAction();
        }
    }
}

void Em101ElderZesya::fn_802598DC() {
    atn::Vector3 center;
    center = lbl_807C7030;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        center += player->mPosition;
    }
    center *= 1.0f / PlayerManager::instance_->GetCount();
    float minLength = 1e16f;
    int index = -1;
    for (unsigned int i = 0; i < mHighJumpAttackPoint.size(); i++) {
        float length = LengthXZ(center - mHighJumpAttackPoint[i]);
        if (minLength > length) {
            minLength = length;
            index = i;
        }
    }
    mUnk1694 = mHighJumpAttackPoint[index];
}

void Em101ElderZesya::fn_80259AB4(int index, int state) {
    Barrier& barrier = mChantPoint[index].mBarrier;
    int oldState = barrier.mState;
    barrier.mState = state;
    atn::Vector3 position(barrier.mPoint->mPosition);
    position.y += -10.0f;
    atn::Vector3 rotation(0.0f, barrier.mPoint->mRotationY, 0.0f);
    atn::Vector3 leftOffset(-sBarrierSize.x, 0.0f, -sBarrierSize.x);
    Transform(atn::RotMatrix('y', rotation.y), leftOffset);
    atn::Vector3 leftPosition = position + leftOffset;
    atn::Vector3 leftRotation(0.0f, barrier.mPoint->mRotationY - (float)M_PI / 2.0f, 0.0f);
    atn::Vector3 rightOffset(sBarrierSize.x, 0.0f, -sBarrierSize.x);
    Transform(atn::RotMatrix('y', rotation.y), rightOffset);
    atn::Vector3 rightPosition = position + rightOffset;
    atn::Vector3 rightRotation(0.0f, barrier.mPoint->mRotationY + (float)M_PI / 2.0f, 0.0f);
    atn::EffectManager::instance_->GroupClear(&barrier, 0, 1);
    // The key can be any object; a barrier is not a Task, only the shared declaration says so.
    fn_80232B7C((const atn::Task*)&barrier, 0);
    switch (state) {
        case 0:
            if (oldState == 1) {
                atn::EffectManager::instance_->PlayEfp(mUnk1640, 0, 0, position, rotation, 1.5f,
                                                       mBarrierColor[barrier.mElement], -1, -1, 1);
                atn::EffectManager::instance_->PlayEfp(mUnk1640, 0, 0, leftPosition, leftRotation, 1.5f,
                                                       mBarrierColor[barrier.mElement], -1, -1, 1);
                atn::EffectManager::instance_->PlayEfp(mUnk1640, 0, 0, rightPosition, rightRotation, 1.5f,
                                                       mBarrierColor[barrier.mElement], -1, -1, 1);
            } else {
                atn::EffectManager::instance_->PlayEfp(mUnk161C, position, rotation, 1.5f,
                                                       mBarrierColor[barrier.mElement]);
                atn::EffectManager::instance_->PlayEfp(mUnk161C, leftPosition, leftRotation, 1.5f,
                                                       mBarrierColor[barrier.mElement]);
                atn::EffectManager::instance_->PlayEfp(mUnk161C, rightPosition, rightRotation, 1.5f,
                                                       mBarrierColor[barrier.mElement]);
                GameTask* game = GameTask::instance_;
                game->mCamera.mAttention.Start(position);
            }
            GameTask::instance_->SetLocalFlag(202, 1);
            if (barrier.mElement == 3) {
                GameTask::instance_->SetLocalFlag(203, 1);
            } else if (barrier.mElement == 0) {
                GameTask::instance_->SetLocalFlag(203, 2);
            } else if (barrier.mElement == 1) {
                GameTask::instance_->SetLocalFlag(203, 3);
            } else if (barrier.mElement == 4) {
                GameTask::instance_->SetLocalFlag(203, 4);
            }
            break;
        case 1:
            atn::EffectManager::instance_->PlayEfp(mUnk1628, 0, 0, position, rotation, 1.5f,
                                                   mBarrierColor[barrier.mElement], -1, -1, 1);
            atn::EffectManager::instance_->PlayEfp(mUnk1628, 0, 0, leftPosition, leftRotation, 1.5f,
                                                   mBarrierColor[barrier.mElement], -1, -1, 1);
            atn::EffectManager::instance_->PlayEfp(mUnk1628, 0, 0, rightPosition, rightRotation, 1.5f,
                                                   mBarrierColor[barrier.mElement], -1, -1, 1);
            break;
        case 2:
            atn::EffectManager::instance_->PlayEfp(mUnk1634, 0, 0, position, rotation, 1.5f,
                                                   mBarrierColor[barrier.mElement], -1, -1, 1);
            atn::EffectManager::instance_->PlayEfp(mUnk1634, 0, 0, leftPosition, leftRotation, 1.5f,
                                                   mBarrierColor[barrier.mElement], -1, -1, 1);
            atn::EffectManager::instance_->PlayEfp(mUnk1634, 0, 0, rightPosition, rightRotation, 1.5f,
                                                   mBarrierColor[barrier.mElement], -1, -1, 1);
            break;
    }
}
