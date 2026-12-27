#include "Em401_01_WhiteLeoPard.h"

#include <boost/bind.hpp>
#include <math.h>
#include <revolution/MTX.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/DrawHelper.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/ModelChunk.h"
#include "atn/NodeChunk.h"
#include "atn/Quaternion.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "chr/ControlBase.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const int sLocalFlags[] = {31, 32, 33};
static const int sPointIds[] = {200, 201, 202};

static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

// Rotation around y of a character that looks from one position to another.
static inline float GetRotationY(const atn::Vector3& from, const atn::Vector3& to) {
    atn::Vector3 direction = to - from;
    return atn::fn_80011034(direction).y;
}

static inline float GetMotionLength(const atn::Model& model, int motionNo) {
    atn::Motion* motion = model.GetMotion(motionNo);
    return motion != 0 ? motion->fn_800A08D4() : 30.0f;
}

static inline atn::Quaternion RotQuaternionX(float angle) {
    atn::Quaternion result;
    atn::Vector3 axis(1.0f, 0.0f, 0.0f);
    C_QUATRotAxisRad((Quaternion*)&result, (const Vec*)&axis, angle);
    return result;
}

static inline void Rotate(atn::Quaternion& rotation, const atn::Quaternion& q) {
    PSQUATMultiply((const Quaternion*)&q, (const Quaternion*)&rotation, (Quaternion*)&rotation);
}

static inline void Rotate(atn::Matrix3x4& matrix, const atn::Matrix3x4& rotation) {
    PSMTXConcat(rotation.m, matrix.m, matrix.m);
}

static inline atn::Matrix3x4 EulerMatrix(float x, float y, float z) {
    return atn::EulerMatrix(atn::Vector3(x, y, z));
}

static inline void SetTranslation(atn::Matrix3x4& matrix, float x, float y, float z) {
    matrix.m[0][3] = x;
    matrix.m[1][3] = y;
    matrix.m[2][3] = z;
}

static inline void SetTranslation(atn::Matrix3x4& matrix, const atn::Vector3& translation) {
    matrix.m[0][3] = translation.x;
    matrix.m[1][3] = translation.y;
    matrix.m[2][3] = translation.z;
}

Em401_01_WhiteLeoPard::Em401_01_WhiteLeoPard(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14C0(0.0f),
      mUnk14C4(0.0f),
      mUnk14C8(0.0f),
      mUnk155C(0),
      mUnk1560(0),
      mUnk1564(0),
      mUnk1568(9999),
      mUnk156C(0),
      mDebugDisp(0),
      mDamageIgnore(1),
      mReturnEndLength(1000.0f),
      mUpPhysicalAttack(50),
      mInterval(50),
      mAttackTime(1000) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk14F4 = 0.0f;
    mUnk14F8 = 0.0f;
    mUnk14FC = 30.0f;
    mUnk1500 = 0.0f;
    mUnk1504 = 0.0f;
    mUnk1508 = 120;
    mUnk150C = 30;
    mUnk1510 = 0;
    mUnk1514 = 0;
    mUnk1518 = 300.0f;
    mUnk151C = 150.0f;
    mUnk1520 = 120.0f;
    mUnk1524 = 30.0f;
    mUnk1528 = 50.0f;
    mUnk152C = 10000.0f;
    mUnk14A8_80 = 1;
}

Em401_01_WhiteLeoPard::~Em401_01_WhiteLeoPard() {}

bool Em401_01_WhiteLeoPard::Query() {
    bool result = true;
    if (IsLoading()) {
        result = false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        result = false;
    }
    if (result) {
        mStatus.mUnk18 |= 0x140;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        int nodeNo = mModel.GetNodeNoByName("lefthand", 0);
        if (nodeNo >= 0) {
            atn::Vector3 a = atn::GetTranslation(*(mUnk524 < 0 ? 0 : &mModel.mUnk008.mNodeMtx[mUnk524]));
            atn::Vector3 b = atn::GetTranslation(*(nodeNo < 0 ? 0 : &mModel.mUnk008.mNodeMtx[nodeNo]));
        }
        mUnk56C = 0.1f;
        mUnk500.x = 0.4f;
        mUnk500.z = 1.0f;
        mModel.SetNodeCallback(boost::bind(&Em401_01_WhiteLeoPard::fn_80321900, this, _1, _2));
        mModel.fn_80091CFC("neck");
        mModel.fn_80091CFC("waist");
        mModel.fn_8031F2A4(boost::bind(&Em401_01_WhiteLeoPard::fn_80321724, this, _1, _2));
        atn::Vector3 limit((float)M_PI / 2, 2 * (float)M_PI / 3, 0.0f);
        mSightControl.SetUnk24(limit);
        return true;
    }
    return false;
}

void Em401_01_WhiteLeoPard::LoopExecute() {
    mUnk1560++;
    if (!IsUnkI()) {
        fn_8031FAA4();
    } else {
        GameTask::instance_->SetUnk8A0(0);
    }
    if (PlayerManager::instance_->GetHead()->mUnk12A4_10 && mUnk156C == 0) {
        GameTask::instance_->SetLocalFlag(60, 1);
    }
    atn::Vector3 position = mPosition;
    mUnk156C = PlayerManager::instance_->GetHead()->mUnk12A4_10;
    atn::Vector3 rotation = mRotation;
    fn_8014C540();
    if (IsUnkI() && mActionMode != 2) {
        SetDead();
    }
    fn_8031FE4C();
    mUnk14C4 *= 0.8f;
    float difference = rotation.y + mUnk14C4 - mRotation.y;
    if (fabsf(difference) > (float)M_PI / 4) {
        difference = (float)M_PI / 4 * (difference / fabsf(difference));
    }
    mUnk14C4 = difference;
    if (mAIData.mTarget != 0) {
        mUnk12A4_01 = 0;
        mSightControl.fn_80129978(&mAIData.mTarget->mModel, "neck", lbl_807C7030, 0.3f);
    } else {
        mUnk12A4_01 = 1;
    }
    Update();
    if (GameTask::instance_->mCamera.mMode == 6) {
        mPointMove.fn_80127D8C(0, 0, 0);
    }
}

void Em401_01_WhiteLeoPard::Draw() {
    DrawRegister();
    mUnk155C = (mUnk155C + 1) % 120;
    float rate = mUnk155C / 120.0f;
    atn::Material* material = mModel.GetMaterialVariation("em405_efc");
    atn::Color a = ToColor(material->mUnk18);
    a.a = 0.5f * (1.0f + sinf(2 * (float)M_PI * rate));
    mModel.fn_80094958("em405_efc", a, ToColor(material->mUnk20), ToColor(material->mUnk1C));
    if (Config::instance_->mDrawCharaColli) {
        atn::DrawHelper::instance_->fn_80063484(mPosition.x, 3.0f + mPosition.y, mPosition.z, mRotation.y, 0.0f, 12.0f, (float)M_PI / 2, 20, 0xFFFF0000);
    }
}

void Em401_01_WhiteLeoPard::fn_8031FAA4() {
    if (GameTask::instance_->GetLocalFlag(61) == 0) {
        if (PlayerManager::instance_->GetHead()->mUnk12A4_10) {
            mAIData.mPrevTarget = mAIData.mTarget;
            mUnk1454 = 0;
            mAIData.mTarget = PlayerManager::instance_->GetHead();
        } else {
            mUnk1454 = 1;
        }
    } else {
        CharaTask* target = 0;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->mStatus.fn_80134270() && player->mCtrlMode == 6 && player->mUnk560 >= 0x1D &&
                player->mUnk560 <= 0x1F) {
                target = player;
            }
        }
        if (PlayerManager::instance_->GetHead()->mUnk12A4_10) {
            mAIData.mPrevTarget = mAIData.mTarget;
            mUnk1454 = 0;
            mAIData.mTarget = PlayerManager::instance_->GetHead();
        } else if (target != 0) {
            mAIData.mPrevTarget = mAIData.mTarget;
            mUnk1454 = 0;
            mAIData.mTarget = target;
        } else {
            mUnk1454 = 1;
        }
    }
    GameTask::instance_->SetUnk8A0(0);
    if (mAIData.mTarget != mAIData.mPrevTarget) {
        mPointMove.fn_8012539C();
    }
}

void Em401_01_WhiteLeoPard::Damaged(AttackInfo& info, int a) {
    if (mDamageIgnore) {
        if (info.mUnk44 == 1) {
            info.mUnk10 *= 2.0f;
        } else {
            if (mActionMode == 7) {
                info.mUnk64.mAmount = 0;
                info.mUnk90 = 1;
                return;
            }
            if (mActionMode == 1 && GameTask::instance_->GetLocalFlag(61) == 1) {
                info.mUnk10 *= 0.0f;
            } else {
                info.mUnk10 *= 0.7f;
                info.mUnk50 |= 0x90;
            }
        }
        GameTask::instance_->GetLocalFlag(61);
    }
    fn_80151448(info);
    fn_8031FD34(info);
}

void Em401_01_WhiteLeoPard::fn_8031FD34(AttackInfo& info) {
    mUnk1560 += mInterval / 8;
    if (mActionMode == 6 && mCtrlMode == 6 && mUnk560 >= 0x16 && mUnk560 <= 0x17) {
        mActionMode = 0;
    }
    if (mCtrlMode == 6 && mUnk560 == 0x17) {
        fn_8015E4B0(mUnk6B8, -1);
    }
    if (IsUnkI()) {
        if (!(mCtrlMode == 6 && (mUnk560 == 0x17 || mUnk560 == 0x3B))) {
            fn_8015E7A0(info.mUnk28 * 5.0f, -1, 0);
        }
        fn_800EB49C();
    }
}

void Em401_01_WhiteLeoPard::fn_8031FE4C() {
    if (mCtrlMode == 2) {
        mCtrlMode = 4;
    }
    switch (mActionMode) {
    case 6:
        if (--mUnk1570 < 0) {
            fn_803227A0();
        }
        if (mUnk1574 != 0) {
            mRotation.y = GetRotationY(mPosition, mUnk1574->mPosition);
        }
        break;
    case 7:
        fn_80322AD4();
        break;
    case 0:
        fn_803202E0();
        break;
    case 1:
        if (fn_80158BB4()) {
            int mode = mUnk560;
            mActionMode = 0;
            if (mode != 0x16 && mode != 0x17 && mode != 0x47 && mCtrlMode != 7) {
                fn_8016EB48(1, 1, 1);
                if (mCtrlMode == 2) {
                    mCtrlMode = 4;
                }
            }
        }
        fn_803202E0();
        if (BattleTask::instance_ != 0 && fn_80158CA4() && mUnk594 != 0) {
            fn_80144710();
            const db::Skill* skill = db::GetSkill(0x687);
            if (GameTask::instance_->GetLocalFlag(61) == 0) {
                int count = 3;
                for (int i = 0; i < 3; i++) {
                    if (GameTask::instance_->GetLocalFlag(sLocalFlags[i]) >= 200) {
                        count--;
                    }
                }
                switch (count) {
                case 3:
                    skill = db::GetSkill(0x687);
                    break;
                case 2:
                    skill = db::GetSkill(0x688);
                    break;
                default:
                    skill = db::GetSkill(0x689);
                    break;
                }
            }
            int hit = BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, mUnk594);
            if (mUnk594 > 0) {
                mUnk594 -= hit;
            }
        }
        break;
    case 2:
        if (!fn_8015EB2C()) {
            fn_803202E0();
        } else {
            mColliCapsule.ClearFlags(1);
            mUnk12A4_02 = 1;
            fn_800EAECC();
        }
        break;
    case 3:
    case 4:
        fn_803202E0();
        break;
    }
}

void Em401_01_WhiteLeoPard::fn_803202E0() {
    float speed = 0.0f;
    float rate = 1.0f;
    float distance = 1e16f;
    GameScene* scene = GameTask::GetInstance()->GetScene();
    atn::Vector3 rotation = mRotation;
    atn::Vector3 difference = lbl_807C7030;
    if (mAIData.mTarget != 0) {
        difference = mAIData.mTarget->mPosition - mPosition;
        difference.y = 0.0f;
        distance = difference.fn_801C3910();
    }
    if (mCtrlMode == 4) {
        if (scene->FindPoint(mUnk1568) == 0) {
            mPointMove.fn_8012539C();
            fn_80170A20(mAIData.mTarget, -1.0f, 0);
        } else if (GameTask::instance_->GetLocalFlag(61)) {
            mPointMove.fn_8012539C();
            fn_8017039C(mUnk1568, 0);
        }
    } else if (mCtrlMode == 7) {
        if (IsUnkI()) {
            speed = 0.0f;
            rotation = mRotation;
        } else {
            mPointMove.fn_80126214();
            atn::Vector3 direction = mPointMove.mUnk58;
            speed = direction.fn_8000D3A4();
            if (speed > 0.0001f) {
                rotation = atn::fn_80011034(direction.GetNormalize());
            } else {
                rotation = mRotation;
            }
        }
        if (GameTask::instance_->GetLocalFlag(61) == 0) {
            rate *= 0.7f;
            if (distance < mUnk1524 && mUnk1560 > mInterval) {
                fn_800EB270(200);
                mUnk1560 = 0;
                mUnk1564++;
                return;
            }
        } else if (mUnk1564 >= mAttackTime) {
            const gs::WarpPoint* point = scene->FindPoint(mUnk1568);
            if (point == 0) {
                mUnk1568 = sPointIds[rand() % 3];
                mPointMove.fn_8012539C();
                fn_8017039C(mUnk1568, 0);
                return;
            }
            if ((point->mPosition - mPosition).fn_801C3910() < mUnk14FC) {
                mPointMove.fn_8012539C();
                fn_80170A20(mAIData.mTarget, -1.0f, 0);
                mUnk1568 = 9999;
                mUnk1564 = 0;
                mUnk1560 = 0;
            }
        } else if (mUnk1560 > mInterval) {
            if (distance < mUnk1524) {
                fn_800EB270(200);
                mUnk1560 = 0;
                mUnk1564++;
                return;
            }
            if (distance > mUnk1528 && mUnk1560 > mInterval * 2) {
                CharaTask* target = mAIData.mTarget;
                if (target != 0) {
                    StartRush(target);
                    mUnk1560 = 0;
                    mUnk1564++;
                    return;
                }
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    ControlActionSub(speed, rotation, rate, 0);
}

void Em401_01_WhiteLeoPard::ControlActionSub(float a, const atn::Vector3& b, float c, int d) {
    fn_803209E0(a, b, mMoveSpeed * c, 0);
}

// CharaTask::fn_8013CB68 for this enemy.
void Em401_01_WhiteLeoPard::fn_803209E0(float speed, const atn::Vector3& direction, float moveSpeed, int a) {
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    float difference = atn::NormalizeAngle(direction.y - rotation.y);
    float step = atn::RenderConfig::instance_->GetFrameStep();
    moveSpeed *= step;
    float y = rotation.y;
    float turnRate = mUnk56C;
    float turnScale = fabsf(difference / (float)M_PI);
    turnScale *= 0.75f;
    turnRate *= 1.0f + turnScale;
    float turnAngle = difference * turnRate;
    y += turnAngle;
    rotation.y = y;
    mUnk570 *= 0.85f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    if (speed > 0.4f) {
        speed = (speed - 0.4f) / 0.6f;
        speed *= moveSpeed;
        float limit = 0.25f;
        if (mUnk570 < 0.5f) {
            limit = 0.0f;
        }
        float turn = fabsf(difference / (float)M_PI) - limit;
        if (turn < 0.0f) {
            turn = 0.0f;
        }
        turn /= 1.0f - limit;
        speed *= 1.0f - 1.5f * turn;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else {
        speed = 0.0f;
    }
    mUnk580 += 0.25f * (0.7f * difference) - 0.4f * mUnk580;
    if (fabsf(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mUnk570 += 0.26f * speed - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x *= 0.3f;
    mUnk574.z *= 0.3f;
    atn::Vector3 move;
    move.x = mUnk570 * sinf(rotation.y);
    move.y = 0.0f;
    move.z = mUnk570 * cosf(rotation.y);
    move *= step;
    if (mUnk570 > 1.0f) {
        move *= 2.0f;
    }
    if (!((mStatus.mUnkE8.mUnk9C & 1) == 1)) {
        mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    move += mUnk6B8;
    mUnk6B8.x *= 0.8f;
    mUnk6B8.z *= 0.8f;
    mUnk6B8.y = 0.0f;
    if (mUnk6B8.fn_8000D3A4() < 0.1f) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    move += mUnk574;
    if (move.y < -6.0f) {
        move.y = -6.0f;
    }
    if (mActionMode == 1 && mModel.GetMotionFrame(0) <= 24.0f) {
        atn::Vector3 front(0.0f, 0.0f, 20.0f / 24.0f);
        front.fn_80011410(atn::RotMatrix('y', mRotation.y));
        move += front;
    }
    bool isRotate = true;
    atn::Vector3 prevPosition = position;
    atn::ColliEntry entry;
    atn::Sphere shape = fn_80176548(position);
    unsigned int mask = a ? 0x80000000 : 0;
    if (mType == 0) {
        mask |= 0x20;
    } else if (mType == 3) {
        mask |= 0x40;
    } else if (mType == 2) {
        mask |= 0x80;
    }
    int hit = lbl_8087EE98->fn_8004D388(&entry, shape.mCenter, move, shape.mRadius, mask, &mColliCapsule, 0);
    position = entry.mPosition;
    position -= mUnk5A4;
    position.y -= shape.mRadius;
    if (hit && prevPosition.y - position.y < 0.95f * -move.y) {
        move.y = 0.0f;
    }
    mUnk12A7_08 = entry.mTransform != 0 && entry.mTransform->mField00 == 0x1A;
    atn::Vector3 actual = move + (position - prevPosition);
    float angle = 0.0f;
    if (actual.GetSquareLength() > 0.001f && speed > 0.001f) {
        angle = atn::NormalizeAngle(atn::fn_80011034(actual.GetNormalize()).y - mRotation.y);
    }
    angle *= 2.0f;
    mUnk584 = MAX(MIN(mUnk584 - 0.5f * angle, (float)M_PI / 3), -(float)M_PI / 3);
    mUnk584 *= 0.9f;
    if ((mUnk54C & 2) == 2 && position.y < 0.0f) {
        position.y = 0.0f;
    }
    mPosition = position;
    if (isRotate) {
        mRotation = rotation;
    }
    mUnk574 = move;
    mUnk574.x /= step;
    mUnk574.z /= step;
}

void Em401_01_WhiteLeoPard::ControlMotion() {
    if (mUnk12A7_40) {
        return;
    }
    if (mCtrlMode == 6 && mControl && !mControl->VFunc13()) {
        return;
    }
    if (mCtrlMode == 9 || mUnk12A7_04) {
        return;
    }
    if (mCtrlMode == 2 && mAIData.mUnkE2 >= 20 && mAIData.mUnkE2 <= 22 && !mAIData.mUnkE0_4000) {
        return;
    }
    float step = atn::RenderConfig::instance_->GetFrameStep();
    float walkLength = GetMotionLength(mModel, mUnk484[1]);
    if (0.0f == walkLength) {
        walkLength = 1.0f;
    }
    float runLength = GetMotionLength(mModel, mUnk484[3]);
    if (0.0f == runLength) {
        runLength = 1.0f;
    }
    float walk = mUnk500.x;
    float run = mUnk500.z;
    float speed = mUnk570 / step;
    float blend;
    float walkSpeed;
    float runSpeed;
    if (speed < walk) {
        blend = speed / walk;
        walkSpeed = 1.0f;
        runSpeed = 0.0f;
    } else if (speed < run) {
        blend = 1.0f;
        runSpeed = 0.0f;
        walkSpeed = 1.0f + (speed - walk) / (run - walk);
    } else {
        blend = 2.0f;
        walkSpeed = 0.0f;
        runSpeed = 0.1f * (speed / run - 1.0f) + 1.0f;
    }
    if ((atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength() > 250.0f * 250.0f) {
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        if (blend < 0.5f) {
            mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else if (blend < 1.5f) {
            mModel.SetMotion(0, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, walkSpeed);
        } else {
            mModel.SetMotion(0, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, runSpeed);
        }
    } else {
        mModel.mUnk34C = 3;
        float idleWeight = 1.0f - blend;
        if (idleWeight < 0.0f) {
            idleWeight = 0.0f;
        } else if (idleWeight > 1.0f) {
            idleWeight = 1.0f;
        }
        mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
        mModel.mMotionSets[0].mUnk20 = idleWeight;
        mModel.SetMotionSpeed(0, 1.0f);
        float walkWeight = 1.0f - fabsf(1.0f - blend);
        if (walkWeight < 0.0f) {
            walkWeight = 0.0f;
        } else if (walkWeight > 1.0f) {
            walkWeight = 1.0f;
        }
        mModel.SetMotion(1, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(1, walkSpeed);
        mModel.mMotionSets[1].mUnk20 = walkWeight;
        float runWeight = blend - 1.0f;
        if (runWeight < 0.0f) {
            runWeight = 0.0f;
        } else if (runWeight > 1.0f) {
            runWeight = 1.0f;
        }
        mModel.SetMotion(2, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(2, runSpeed);
        mModel.mMotionSets[2].mUnk20 = runWeight;
    }
}

// Motion callback: turns the neck and the spine.
void Em401_01_WhiteLeoPard::fn_80321724(atn::MotionBuffer* buffers, int count) {
    for (int i = 0; i < count; i++) {
        const char* name = mModel.mLod[0].mChunk->mNodes[i]->mName;
        if (strcmp(name, "neck") == 0) {
            if (mUnk648 == 0) {
                atn::Quaternion rotation;
                rotation = buffers[i].mRotation;
                Rotate(rotation, RotQuaternionX(mUnk580 - 0.7f * mUnk584));
                buffers[i].mRotation = rotation;
            }
        } else if (strcmp(name, "spine") == 0) {
            if (mUnk648 == 0 && !mUnk12A4_80 && !mUnk12A7_40) {
                atn::Quaternion rotation;
                rotation = buffers[i].mRotation;
                Rotate(rotation, RotQuaternionX(0.9f * mUnk580 + mUnk584));
                buffers[i].mRotation = rotation;
            }
        }
    }
}

// Node callback: turns the neck and the waist.
void Em401_01_WhiteLeoPard::fn_80321900(atn::Matrix3x4* matrix, const atn::NodeChunk& node) {
    if (mSightControl.fn_8012A288(matrix, node)) {
        return;
    }
    const char* name = node.mName;
    if (strcmp(name, "neck") == 0) {
        if (mUnk648 == 0) {
            atn::Vector3 translation = atn::GetTranslation(*matrix);
            SetTranslation(*matrix, 0.0f, 0.0f, 0.0f);
            Rotate(*matrix, atn::RotMatrix('y', mUnk580 - 0.7f * mUnk584));
            SetTranslation(*matrix, translation);
        }
    } else if (strcmp(name, "waist") == 0) {
        if (mCtrlMode != 8) {
            atn::Vector3 translation = atn::GetTranslation(*matrix);
            SetTranslation(*matrix, 0.0f, 0.0f, 0.0f);
            Rotate(*matrix, EulerMatrix(0.0f, mUnk14C4, 0.1f * mUnk14C4));
            SetTranslation(*matrix, translation);
        }
    }
}

void Em401_01_WhiteLeoPard::UpdateCollision() {
    mUnk614.mRadius = mUnk5B0;
    if (mUnk12A6_20) {
        if (mUnk648 != 0) {
            if (!GetUnk12A4_80()) {
                mUnk614.mRadius += 2.0f;
            }
        } else if (mUnk570 > 2.0f * mUnk500.x && mUnk500.z > 2.005f * mUnk500.x) {
            mUnk614.mRadius += 2.0f * ((mUnk570 - 2.0f * mUnk500.x) / (mUnk500.z - 2.0f * mUnk500.x));
        }
    }
    mUnk614.mRadius *= 1.5f;
    mUnk614.mCenter = mPosition + mUnk5A4;
    mUnk614.mCenter.y += mUnk614.mRadius;
    atn::Vector3 start(mPosition.x, mPosition.y + mUnk614.mRadius, mPosition.z);
    atn::Vector3 end;
    int nodeNo = mModel.GetNodeNoByName("tale", 0);
    if (nodeNo > -1) {
        end = atn::GetTranslation(mModel.mUnk008.mNodeMtx[nodeNo]);
        end.y -= 1.0f;
    } else {
        end = start;
        end.y += mUnk5B4 - 2.0f * mUnk614.mRadius;
    }
    mColliCapsule.Set(start, end, mUnk614.mRadius);
    mUnk148C = atn::GetTranslation(*mModel.GetNodeMatrix("neck"));
    mUnk1498 = 3.0f;
}

void Em401_01_WhiteLeoPard::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = 5.0f;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += sphere.mRadius;
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 5.0f;
    sphere.mPosition = atn::GetTranslation(*mModel.GetNodeMatrix("tale"));
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em401_01_WhiteLeoPard::UpdateDamageSphere() {
    if (mDamageSpheres.size() != 0) {
        mDamageSpheres[0].mRadius = 5.0f;
        mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
        mDamageSpheres[0].mPosition.y += mDamageSpheres[0].mRadius;
        mDamageSpheres[1].mRadius = 5.0f;
        mDamageSpheres[1].mPosition = atn::GetTranslation(*mModel.GetNodeMatrix("tale"));
        mDamageSpheres[1].mPosition.y -= 5.0f;
    }
}

void Em401_01_WhiteLeoPard::fn_803227A0() {
    mActionMode = 7;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 33, 0.0f, 1, 0, 0.1f, 1);
    if (mUnk1574 != 0) {
        mUnk157C = mUnk1574->mPosition - mPosition;
    } else {
        mUnk157C = fn_8014052C();
    }
    mUnk157C.y = 0.0f;
    mUnk1578 = mUnk157C.fn_8000D3A4();
    mUnk157C.fn_800F7FF0();
    mUnk1588 = 1.5f;
    mRotation.y = atn::fn_80011034(mUnk157C).y;
    mUnk1570 = 20;
}

void Em401_01_WhiteLeoPard::fn_80322AD4() {
    if (--mUnk1570 < 0) {
        mActionMode = 0;
        if (mCtrlMode == 6 && mUnk560 == 4) {
            SetControlMode(4);
        }
        mUnk1560 = 0;
        return;
    }
    mUnk1588 += 0.3f;
    mUnk1588 = MAX(mUnk1588, 6.0f);
    atn::Vector3 move = mUnk157C * mUnk1588;
    atn::ColliEntry entry;
    atn::Sphere shape = fn_80176548(mPosition);
    lbl_8087EE98->fn_8004D388(&entry, shape.mCenter, move, shape.mRadius, 0x80000080, &mColliCapsule, 0);
    mPosition = entry.mPosition;
    mPosition -= mUnk5A4;
    mPosition.y -= shape.mRadius;
    if (mUnk1588 >= 3.0f) {
        BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x686), mUnk590, 0.0f, 30, -1);
    }
}

// Removed by the linker. Reconstructed from the texts from "em401_01_WhiteLeoPard" at 0x80749A99 to "AttackTime", behind
// those of all other functions, from the six members after mUnk158C and from Em204BigMulue::SetMindows; the name and body
// are not proven.
void Em401_01_WhiteLeoPard::InitMindows() {
    atn::MindowsFolder* folder = mUnk158C.CreateFolder("em401_01_WhiteLeoPard");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddBool("DamageIgnore", &mDamageIgnore, 0, 0);
    folder->AddFloat("ReturnEndLength", &mReturnEndLength, 0.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddInt("UpPhysicalAttack", &mUpPhysicalAttack, 0, 10000, 1, 0, 0);
    folder->AddInt("interval", &mInterval, 0, 1000, 1, 0, 0);
    folder->AddInt("AttackTime", &mAttackTime, 0, 1000, 1, 0, 0);
}
