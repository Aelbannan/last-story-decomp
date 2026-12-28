#include "QuadrupedTask.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <boost/bind.hpp>

#include "BattleTask.h"
#include "Config.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "MemoryTag.h"
#include "atn/ColliBase.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/ModelChunk.h"
#include "atn/Motion.h"
#include "atn/NodeChunk.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlMountle.h"

QuadrupedTask::QuadrupedTask(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId),
      mUnk14B0(0.0f), mBodyTurn(0.0f), mUnk14B8(0.0f), mDebugDisp(0) {
    mUnk14F8 = 0.0f;
    mUnk14FC = 0.0f;
    mTargetDistance = 70.0f;
    mUnk1504 = 0.0f;
    mUnk1508 = 0.0f;
    mWaitFrameMin = 45;
    mWaitFrameRand = 15;
    mUnk1514 = 0;
    mUnk1518 = 0;
    mUnk151C = 300.0f;
    mUnk1520 = 150.0f;
    mUnk1524 = 30.0f;
    mUnk1528 = 70.0f;
    mUnk152C = 10000.0f;
    mUnk1530 = 10000.0f;
    mUnk14A8_80 = 1;
}

QuadrupedTask::~QuadrupedTask() {}

bool QuadrupedTask::Query() {
    bool result = true;
    if (IsLoading()) {
        result = false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        result = false;
    }
    if (result) {
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        int node = mModel.GetNodeNoByName("lefthand", 0);
        if (node >= 0) {
            const atn::Matrix3x4* foot = mModel.GetNodeMatrix(mUnk524);
            atn::Vector3 base = foot->GetTranslation();
            const atn::Matrix3x4* hand = mModel.GetNodeMatrix(node);
            atn::Vector3 position = hand->GetTranslation();
            mHandHeight = position.y - base.y;
        }
        mUnk56C = 0.1f;
        mUnk500.x = 0.4f;
        mUnk500.z = 1.0f;
        mModel.SetNodeCallback(boost::bind(&QuadrupedTask::fn_805688D0, this, _1, _2));
        mModel.AddCallbackNode("neck");
        mModel.AddCallbackNode("waist");
        mModel.fn_8031F2A4(boost::bind(&QuadrupedTask::fn_805686F4, this, _1, _2));
        mStatus.mImmuneCondition |= 0x1C0;
        mStatus.mImmuneCondition |= 0x1C015;
        mStatus.mImmuneCondition |= 0x3000000;
        atn::Vector3 range((float)M_PI / 2, (float)M_PI, 0.0f);
        mSightControl.SetUnk24(range);
        return true;
    }
    return false;
}

// Removed by the linker. Reconstructed from the texts "Quadruped" and "DebugDisp" at 0x8075FE44, from the members mFolder
// and mDebugDisp and from Em203GreaterDaemonRed::SetMindows; the name and body are not proven.
void QuadrupedTask::InitMindows() {
    atn::MindowsFolder* folder = mFolder.CreateFolder("Quadruped");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
}

void QuadrupedTask::LoopExecute() {
    if (mCtrlMode == 2) {
        mCtrlMode = 4;
    }
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    fn_8014C540();
    if (IsUnkI() && mActionMode != 2) {
        SetDead();
    }
    fn_80566FB8();
    mBodyTurn *= 0.8f;
    float angle = rotation.y + mBodyTurn - mRotation.y;
    if (fabsf(angle) > (float)M_PI / 4) {
        angle = (float)M_PI / 4 * (angle / fabsf(angle));
    }
    mBodyTurn = angle;
    if (mUnkFC0 != 0) {
        mUnk12A4_01 = 0;
        mSightControl.SetTargetNode(&mUnkFC0->mModel, "neck", atn::constant::VEC3_ZERO, 0.3f);
    } else {
        mUnk12A4_01 = 1;
    }
    if (!IsDeletedTask() && !mUnk12A4_02) {
        Update();
    } else {
        float distance = (atn::RenderManager::instance_->mCamera.mPosition - mPosition).GetSquareLength();
        fn_80148B38(distance);
    }
}

void QuadrupedTask::Draw() {
    DrawRegister();
    if (Config::instance_->mDrawCharaColli) {
        atn::DrawHelper::instance_->DrawFan(mPosition.x, 3.0f + mPosition.y, mPosition.z, mRotation.y, 0.0f, 12.0f, (float)M_PI / 2, 20, 0xFFFF0000);
    }
}

void QuadrupedTask::Damaged(AttackInfo& info, int a) {
    fn_80151448(info);
    mSkill = 0;
    if (IsUnkI()) {
        if (mCtrlMode != 6 || (mUnk560 != 0x17 && mUnk560 != 0x3B)) {
            StartKnockdown(info.mUnk28 * 5.0f, -1, 0);
        }
        fn_800EB49C();
    }
}

void QuadrupedTask::fn_80566FB8() {
    switch (mActionMode) {
    case 0:
        if (mCtrlMode == 6 &&
            (mUnk560 == 2 || mUnk560 == 3 || mUnk560 == 0x11 || mUnk560 == 0x12 || mUnk560 == 0x13 ||
             mUnk560 == 0x16 || mUnk560 == 0x17 || mUnk560 == 0x27 || mUnk560 == 0x34 || mUnk560 == 0x35 ||
             mUnk560 == 0x41 || mUnk560 == 0x47)) {
            mAIData.mUnk2B0 = 0;
            fn_80567600();
        } else if (mCtrlMode == 7) {
            atn::Vector3 move = mPosition;
            fn_80567600();
            move -= mPosition;
            bool reset = true;
            if (mUnk570 > 0.1f && atn::Abs(move.x) < 0.1f && atn::Abs(move.y) < 0.1f &&
                atn::Abs(move.z) < 0.1f) {
                if (++mAIData.mUnk2B0 > 3) {
                    if (fn_8016F67C()) {
                        atn::Vector3 front = GetFront();
                    StartMountle(front);
                    }
                } else {
                    reset = false;
                }
            }
            if (reset) {
                mAIData.mUnk2B0 = 0;
            }
        } else if (mAIData.mActMode == 4 && mAIData.mActModeSub == 2) {
            fn_800EB270(200);
        } else {
            atn::Vector3 move = mPosition;
            fn_80567600();
            move -= mPosition;
            if (mUnk570 > 0.1f && atn::Abs(move.x) < 0.1f && atn::Abs(move.y) < 0.1f &&
                atn::Abs(move.z) < 0.1f) {
                if (++mAIData.mUnk2B0 > 3 && fn_8016F67C()) {
                    atn::Vector3 front = GetFront();
                    StartMountle(front);
                    mAIData.mUnk2B0 = 0;
                }
            } else {
                mAIData.mUnk2B0 = 0;
            }
        }
        break;
    case 1:
        if (fn_80158BB4()) {
            mActionMode = 0;
            if (mUnk560 != 0x16 && mUnk560 != 0x17 && mUnk560 != 0x47 && mCtrlMode != 7) {
                fn_8016EB48(1, 1, 1);
                if (mCtrlMode == 2) {
                    mCtrlMode = 4;
                }
            }
        }
        fn_80567600();
        if (BattleTask::instance_ != 0 && fn_80158CA4() && mUnk594 != 0) {
            CalcBaseMatrix();
            int hits = BattleTask::instance_->Attack(0, 0, this, mSkill, mUnk590, 0.0f, 30, mUnk594);
            if (mUnk594 > 0) {
                mUnk594 -= hits;
            }
        }
        break;
    case 2:
        if (!fn_8015EB2C()) {
            fn_80567600();
        } else {
            mColliCapsule.ClearFlags(1);
            mUnk12A4_02 = 1;
            fn_800EAECC();
        }
        break;
    case 3:
    case 4:
        fn_80567600();
        break;
    }
}

bool QuadrupedTask::fn_80567428(CharaTask* chara) {
    GameScene* scene = GameTask::instance_->mUnk10D8;
    CharaAIData* data = chara->GetAIData();
    CharaPointMove* pointMove = &data->mPointMove;
    if (scene == 0) {
        return false;
    }
    int action = data->mActMode;
    if (data->mTarget != 0) {
        float distance = (chara->mPosition - data->mTarget->mPosition).GetLength();
    }
    if (data->mState == 0) {
        pointMove->mNow =
            scene->FindMovePoint(chara->mPosition, chara->GetColliMask(), 0, 0, -1.0f, 1);
    }
    if (data->mUnkC0 >= 1) {
        if (data->mActEndFlg) {
            switch (data->mActMode) {
            case 0:
                mAIData.SetAction(3);
                if (mAIData.mTime <= 0) {
                    mAIData.mTime = mWaitFrameMin + rand() % mWaitFrameRand;
                }
                break;
            case 1:
                mAIData.SetAction(4);
                break;
            case 3:
                mAIData.SetAction(4);
                break;
            case 4:
                mAIData.SetAction(3);
                if (mAIData.mTime <= 0) {
                    mAIData.mTime = mWaitFrameMin + rand() % mWaitFrameRand;
                }
                break;
            }
        }
    } else {
        mAIData.SetAction(0);
        mAIData.mTime = 30;
    }
    if (action != data->mActMode) {
        data->mActEndFlg = 0;
    }
    return true;
}

void QuadrupedTask::fn_80567600() {
    atn::Vector3 rotation = mRotation;
    float speed = 0.0f;
    float motionSpeed = 1.0f;
    if (mCtrlMode == 0 || mCtrlMode == 5 || mCtrlMode == 9 || mUnk12A7_04) {
        rotation = mRotation;
    } else if (mCtrlMode == 1) {
        rotation = mRotation;
    } else if (mCtrlMode == 4) {
        speed = 0.0f;
        rotation = mRotation;
        if (mAIData.mState == 0) {
            fn_80567428(this);
        }
        fn_80567428(this);
        switch (mAIData.mActMode) {
        case 0:
            fn_80568EE4(&speed, &rotation);
            break;
        case 1:
            fn_80568F14(&speed, &rotation);
            break;
        case 2:
            fn_805693D0(&speed, &rotation);
            break;
        case 3:
            fn_80569664(&speed, &rotation);
            break;
        case 4:
            fn_8056A040(&speed, &rotation);
            break;
        }
        float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
        if (mAIData.mActMode == 3 || mAIData.mActMode == 4) {
            if (atn::Abs(angle) >= atn::math::DegreeToRadian(75.0f)) {
                fn_8016D454(angle);
                return;
            }
        } else if (mAIData.mActMode == 1) {
            if (atn::Abs(angle) >= atn::math::DegreeToRadian(45.0f)) {
                fn_8016D454(MAX(atn::math::DegreeToRadian(-90.0f), MIN(atn::math::DegreeToRadian(90.0f), angle)));
                return;
            }
        }
    } else if (mCtrlMode == 7) {
        if (mStatus.GetCondition_20()) {
            speed = 0.0f;
            rotation = mRotation;
        } else {
            mPointMove.Update();
            atn::Vector3 direction = mPointMove.GetUnk58();
            speed = direction.GetLength();
            if (speed > 0.0001f) {
                rotation = atn::GetRotationFromDirection(direction.GetNormalize());
            } else {
                rotation = mRotation;
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    motionSpeed *= mStatus.GetMotionSpeedRate();
    ControlActionSub(speed, rotation, motionSpeed, 0);
}

void QuadrupedTask::ControlActionSub(float a, const atn::Vector3& b, float c, int d) {
    fn_8056796C(a, b, mMoveSpeed * c, 0);
}

void QuadrupedTask::fn_8056796C(float a, const atn::Vector3& direction, float moveSpeed, int b) {
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    float angle = atn::NormalizeAngle(direction.y - rotation.y);
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    moveSpeed *= step;
    float y = rotation.y;
    float turnSpeed = mUnk56C;
    float rate = fabsf(angle / (float)M_PI);
    rate *= 0.75f;
    turnSpeed *= 1.0f + rate;
    float rotationSpeed = angle * turnSpeed;
    y += rotationSpeed;
    rotation.y = y;
    mUnk570 *= 0.85f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (a > 1.0f) {
        a = 1.0f;
    }
    if (a > 0.4f) {
        a = (a - 0.4f) / 0.6f;
        a *= moveSpeed;
        float limit = 0.25f;
        if (mUnk570 < 0.5f) {
            limit = 0.0f;
        }
        float rate = fabsf(angle / (float)M_PI) - limit;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        rate /= 1.0f - limit;
        a *= 1.0f - 1.5f * rate;
        if (a < 0.0f) {
            a = 0.0f;
        }
    } else {
        a = 0.0f;
    }
    mUnk580 += 0.25f * (0.7f * angle) - 0.4f * mUnk580;
    if (fabsf(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mUnk570 += 0.26f * a - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x *= 0.3f;
    mUnk574.z *= 0.3f;

    atn::Vector3 velocity;
    velocity.x = mUnk570 * sinf(rotation.y);
    velocity.y = 0.0f;
    velocity.z = mUnk570 * cosf(rotation.y);
    velocity *= step;
    if (mUnk570 > 1.0f) {
        velocity *= 2.0f;
    }
    if (!CharaStatus().mBaseParam.CheckParamFlag(1)) {
        mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    velocity += mUnk6B8;
    mUnk6B8.x *= 0.8f;
    mUnk6B8.z *= 0.8f;
    mUnk6B8.y = 0.0f;
    if (mUnk6B8.GetLength() < 0.1f) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    velocity += mUnk574;
    if (velocity.y < -6.0f) {
        velocity.y = -6.0f;
    }
    if (mActionMode == 1 && mModel.GetMotionFrame(0) <= 24.0f) {
        atn::Vector3 front(0.0f, 0.0f, 0.8333333f);
        front.Transform(atn::RotMatrixY(mRotation.y));
        velocity += front * mStatus.GetMotionSpeedRate();
    }

    atn::Vector3 oldPosition = position;
    atn::ColliEntry entry;
    int rotate = 1;
    atn::Sphere sphere = fn_80176548(position);
    unsigned int mask = b != 0 ? 0x80000000 : 0;
    if (mType == 0) {
        mask |= 0x20;
    } else if (mType == 3) {
        mask |= 0x40;
    } else if (mType == 2) {
        mask |= 0x80;
    }
    int hit = lbl_8087EE98->FindSphereHit(&entry, sphere.mCenter, velocity, sphere.mRadius, mask, &mColliCapsule, 0);
    position = entry.mPosition;
    position -= mUnk5A4;
    position.y -= sphere.mRadius;
    if (hit && oldPosition.y - position.y < 0.95f * -velocity.y) {
        velocity.y = 0.0f;
    }
    mUnk12A7_08 = entry.mTransform != 0 && entry.mTransform->mField00 == 0x1A;

    atn::Vector3 move = velocity + (position - oldPosition);
    float turn = 0.0f;
    if (move.GetSquareLength() > 0.001f && a > 0.001f) {
        turn = atn::NormalizeAngle(atn::GetRotationFromDirection(move.GetNormalize()).y - mRotation.y);
    }
    turn *= 2.0f;
    mUnk584 = MAX(MIN(mUnk584 - 0.5f * turn, (float)M_PI / 3), -(float)M_PI / 3);
    mUnk584 *= 0.9f;
    if ((mUnk54C & 2) == 2 && position.y < 0.0f) {
        position.y = 0.0f;
    }
    mPosition = position;
    if (rotate) {
        mRotation = rotation;
    }
    mUnk574 = velocity;
    mUnk574.x /= step;
    mUnk574.z /= step;
}

void QuadrupedTask::ControlMotion() {
    if (mUnk12A7_40) {
        return;
    }
    if (mCtrlMode == 6 && mControl && !mControl->VFunc13()) {
        return;
    }
    if (mCtrlMode == 9 || mUnk12A7_04) {
        return;
    }
    if (mCtrlMode == 2 && mAIData.mActMode >= 20 && mAIData.mActMode <= 22 && !mAIData.mActEndFlg) {
        return;
    }
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    const atn::Motion* walkMotion = mModel.GetMotion(mUnk484[1]);
    float walkEnd = walkMotion != 0 ? walkMotion->GetLastFrame() : 30.0f;
    if (0.0f == walkEnd) {
        walkEnd = 30.0f;
    }
    const atn::Motion* runMotion = mModel.GetMotion(mUnk484[3]);
    float runEnd = runMotion != 0 ? runMotion->GetLastFrame() : 30.0f;
    if (0.0f == runEnd) {
        runEnd = 30.0f;
    }
    float walk = mUnk500.x;
    float run = mUnk500.z;
    float speed = mUnk570 / step;
    float rate;
    float walkSpeed;
    float runSpeed;
    if (speed < walk) {
        rate = speed / walk;
        walkSpeed = 1.0f;
        runSpeed = 0.0f;
    } else if (speed < run) {
        rate = 1.0f;
        walkSpeed = 1.0f + (speed - walk) / (run - walk);
        runSpeed = 0.0f;
    } else {
        rate = 2.0f;
        walkSpeed = 0.0f;
        runSpeed = 0.1f * (speed / run - 1.0f) + 1.0f;
    }
    if ((atn::RenderManager::instance_->mCamera.mPosition - mPosition).GetSquareLength() > 62500.0f) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        if (rate < 0.5f) {
            mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else if (rate < 1.5f) {
            mModel.SetMotion(0, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, walkSpeed);
        } else {
            mModel.SetMotion(0, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, runSpeed);
        }
    } else {
        mModel.SetUnk34C(3);
        float idleBlend = 1.0f - rate;
        if (idleBlend < 0.0f) {
            idleBlend = 0.0f;
        } else if (idleBlend > 1.0f) {
            idleBlend = 1.0f;
        }
        mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetUnk20(0, idleBlend);

        float walkBlend = 1.0f - fabsf(1.0f - rate);
        if (walkBlend < 0.0f) {
            walkBlend = 0.0f;
        } else if (walkBlend > 1.0f) {
            walkBlend = 1.0f;
        }
        mModel.SetMotion(1, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(1, walkSpeed);
        mModel.SetUnk20(1, walkBlend);

        float runBlend = rate - 1.0f;
        if (runBlend < 0.0f) {
            runBlend = 0.0f;
        } else if (runBlend > 1.0f) {
            runBlend = 1.0f;
        }
        mModel.SetMotion(2, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(2, runSpeed);
        mModel.SetUnk20(2, runBlend);
    }
}

void QuadrupedTask::fn_805686F4(atn::MotionBuffer* buffers, int count) {
    for (int i = 0; i < count; i++) {
        const char* name = mModel.mLod[0].mChunk->mNodes[i]->mName;
        if (strcmp(name, "neck") == 0) {
            if (mUnk648 == 0) {
                atn::Quaternion rotation;
                rotation = buffers[i].mRotation;
                rotation *= atn::RotQuaternionX(mUnk580 - 0.7f * mUnk584);
                buffers[i].mRotation = rotation;
            }
        } else if (strcmp(name, "spine") == 0) {
            if (mUnk648 == 0 && !mUnk12A4_80 && !mUnk12A7_40) {
                atn::Quaternion rotation = buffers[i].mRotation;
                rotation *= atn::RotQuaternionX(0.9f * mUnk580 + mUnk584);
                buffers[i].mRotation = rotation;
            }
        }
    }
}

void QuadrupedTask::fn_805688D0(atn::Matrix3x4* matrix, const atn::NodeChunk& node) {
    if (mSightControl.fn_8012A288(matrix, node)) {
        return;
    }
    const char* name = node.mName;
    if (strcmp(name, "neck") == 0) {
        if (mUnk648 == 0) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->ClearTranslation();
            atn::Matrix3x4 rotation = atn::RotMatrixY(mUnk580 - 0.7f * mUnk584);
            PSMTXConcat(rotation.m, matrix->m, matrix->m);
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "waist") == 0) {
        if (mCtrlMode != 8) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->ClearTranslation();
            atn::Matrix3x4 rotation = atn::EulerMatrix(0.0f, mBodyTurn, 0.1f * mBodyTurn);
            PSMTXConcat(rotation.m, matrix->m, matrix->m);
            matrix->SetTranslation(translation);
        }
    }
}

void QuadrupedTask::UpdateCollision() {
    mUnk614.mRadius = mUnk5B0;
    if (mUnk12A6_20) {
        if (mUnk648 != 0) {
            if (!GetUnk12A4_80()) {
                mUnk614.mRadius += 2.0f;
            }
        } else {
            if (mUnk570 > 2.0f * mUnk500.x && mUnk500.z > 2.005f * mUnk500.x) {
                mUnk614.mRadius += 2.0f * ((mUnk570 - 2.0f * mUnk500.x) / (mUnk500.z - 2.0f * mUnk500.x));
            }
        }
    }
    mUnk614.mRadius *= 1.5f;
    mUnk614.mCenter = mPosition + mUnk5A4;
    mUnk614.mCenter.y += mUnk614.mRadius;
    atn::Vector3 start(mPosition.x, mPosition.y + mUnk614.mRadius, mPosition.z);
    atn::Vector3 end;
    int node = mModel.GetNodeNoByName("tale", 0);
    if (node > -1) {
        end = mModel.mUnk008.mNodeMtx[node].GetTranslation();
        end.y -= 1.0f;
    } else {
        end = start;
        end.y += mUnk5B4 - 2.0f * mUnk614.mRadius;
    }
    mColliCapsule.Set(start, end, mUnk614.mRadius);
    mUnk148C = mModel.GetNodeMatrix("neck")->GetTranslation();
    mUnk1498 = 3.0f;
}

void QuadrupedTask::StartMountle(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMountleQuadruped(this, a, 2.5f));
}

void QuadrupedTask::StartDropDown(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDropDownQuadruped(this, a));
}

void QuadrupedTask::fn_80568EE4(float* speed, atn::Vector3* rotation) {
    if (mAIData.mTime > 0) {
        mAIData.mTime--;
    }
    if (mAIData.mTime <= 0) {
        mAIData.mActEndFlg = 1;
    }
}

void QuadrupedTask::fn_80568F14(float* speed, atn::Vector3* rotation) {
    *speed = 0.5f;
    atn::Vector3 direction = mAIData.GetTargetPosition(0) - mPosition;
    *rotation = atn::GetRotationFromDirection(direction);
    if (fabsf(atn::NormalizeAngle(rotation->y - mRotation.y)) > (float)M_PI / 4) {
        *rotation = atn::GetRotationFromDirection(direction);
    } else {
        *rotation = mRotation;
    }
    if (mAIData.mTarget != 0) {
        if (mAIData.mTime > 0) {
            mAIData.mTime--;
        }
        if (mAIData.mTime <= 0) {
            mAIData.mActEndFlg = 1;
        }
    }
}

void QuadrupedTask::fn_805693D0(float* speed, atn::Vector3* rotation) {
    CharaPointMove* pointMove = &mAIData.mPointMove;
    pointMove->Update();
    if (pointMove->GetUnk2C()) {
        mAIData.mActEndFlg = 1;
    }
    atn::Vector3 direction = pointMove->GetUnk58();
    *speed = direction.GetLength();
    if (*speed > 0.0001f) {
        atn::Vector3 normal = direction.GetNormalize();
        *rotation = atn::GetRotationFromDirection(normal);
    } else {
        *rotation = mRotation;
    }
}

void QuadrupedTask::fn_80569664(float* speed, atn::Vector3* rotation) {
    if (mAIData.mTarget != 0) {
        if (mAIData.mTime > 0) {
            mAIData.mTime--;
        }
        if (mAIData.mTime <= 0) {
            if (mAIData.mTarget->HasAttacker(this) ? true : mAIData.mTarget->AddAttacker(0) != 0) {
                mAIData.mActEndFlg = 1;
                mAIData.mTarget->AddAttacker(this);
            }
        }
        atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
        *speed = direction.GetLength();
        if (*speed < 0.00001f) {
            *speed = 0.0f;
            *rotation = mRotation;
            mAIData.mActEndFlg = 1;
            return;
        }
        direction.Normalize();
        if (*speed < 0.8f * mTargetDistance) {
            *speed = MIN(1.0f, MAX(mTargetDistance - *speed, 0.41f));
            *rotation = atn::GetRotationFromDirection(-direction);
            rotation->y -= (float)M_PI / 4;
        } else if (*speed > 1.2f * mTargetDistance) {
            *speed = 0.5f;
            atn::Vector3 toTarget = mAIData.GetTargetPosition(0) - mPosition;
            *rotation = atn::GetRotationFromDirection(toTarget);
            if (fabsf(atn::NormalizeAngle(rotation->y - mRotation.y)) > (float)M_PI / 4) {
                *rotation = atn::GetRotationFromDirection(toTarget);
            } else {
                *rotation = mRotation;
            }
        } else {
            *speed = 0.5f;
            *rotation = atn::GetRotationFromDirection(direction);
            rotation->y += (float)M_PI / 2;
        }
    } else {
        mAIData.mActEndFlg = 1;
    }
}

void QuadrupedTask::fn_8056A040(float* speed, atn::Vector3* rotation) {
    CharaPointMove* pointMove = &mAIData.mPointMove;
    if (mAIData.mTarget != 0) {
        if (mAIData.mActModeSub == 0) {
            pointMove->Update();
            if (pointMove->mNext == pointMove->mDest) {
                pointMove->Stop(0, 0, 0);
            } else {
                atn::Vector3 direction = pointMove->GetUnk58();
                *speed = direction.GetLength();
                if (*speed > 0.0001f) {
                    *rotation = atn::GetRotationFromDirection(direction.GetNormalize());
                } else {
                    *rotation = mRotation;
                }
            }
            if (pointMove->GetUnk2C()) {
                mAIData.mActModeSub = 1;
            }
        } else if (mAIData.mActModeSub == 1) {
            mAIData.mUnkE8++;
            atn::Vector3 direction = mAIData.GetTargetPosition(0) - mPosition;
            direction.y = 0.0f;
            *speed = direction.GetLength();
            float radius = mAIData.mTarget->mUnk5B0;
            *speed -= radius;
            if (*speed > mStatus.mBaseParam.mRange) {
                *rotation = atn::GetRotationFromDirection(direction);
            } else {
                *speed = 0.0f;
                *rotation = mRotation;
                mAIData.mActModeSub = 2;
            }
        } else if (mAIData.mActModeSub == 2) {
            mAIData.mUnkE8 = 0;
            mAIData.mActModeSub = 3;
            mAIData.mTarget->RemoveAttacker(this);
        } else if (mAIData.mActModeSub == 3) {
            *speed = 2.0f;
            *rotation = mRotation;
            atn::Vector3 direction = mAIData.GetTargetPosition(0) - mPosition;
            if (atn::NormalizeAngle(rotation->y - atn::GetRotationFromDirection(direction).y) > 0.0f) {
                rotation->y += 2.0f * (float)M_PI / 180.0f;
            } else {
                rotation->y -= 2.0f * (float)M_PI / 180.0f;
            }
            if (++mAIData.mUnkE8 > 30) {
                mAIData.mUnkE8 = 0;
                mAIData.mActEndFlg = 1;
            }
        }
    } else {
        mAIData.mActEndFlg = 1;
    }
}
