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

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Moves a sphere through the world.
// Draws a fan on the ground.
void fn_80063484(atn::DrawHelper* helper, int divisions, unsigned int color, float x, float y, float z, float rotation,
                 float a, float radius, float angle);
void fn_80091CFC(atn::Model* model, const char* nodeName);
void fn_800EB270(BattleCharaTask* chara, int skillId);
void fn_800EB49C(CharaTask* chara);  // calls SetDead
void fn_800F29D0(atn::Model* model, atn::Model::NodeCallback callback);
int fn_8012A288(CharaSightControl* sight, atn::Matrix3x4* matrix, const atn::NodeChunk& node);
int fn_80139F4C(const CharaStatus* status);
// The list of the characters that attack chara.
int fn_8016F67C(CharaTask* chara);  // is there a low wall in front of the character
}

QuadrupedTask::QuadrupedTask(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId),
      mUnk14B0(0.0f), mUnk14B4(0.0f), mUnk14B8(0.0f), mDebugDisp(0) {
    mUnk14F8 = 0.0f;
    mUnk14FC = 0.0f;
    mUnk1500 = 70.0f;
    mUnk1504 = 0.0f;
    mUnk1508 = 0.0f;
    mUnk150C = 45;
    mUnk1510 = 15;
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
            const atn::Matrix3x4* foot = mUnk524 < 0 ? 0 : &mModel.mUnk008.mNodeMtx[mUnk524];
            atn::Vector3 base = foot->GetTranslation();
            const atn::Matrix3x4* hand = node < 0 ? 0 : &mModel.mUnk008.mNodeMtx[node];
            atn::Vector3 position = hand->GetTranslation();
            mUnk14CC = position.y - base.y;
        }
        mUnk56C = 0.1f;
        mUnk500.x = 0.4f;
        mUnk500.z = 1.0f;
        fn_800F29D0(&mModel, boost::bind(&QuadrupedTask::fn_805688D0, this, _1, _2));
        fn_80091CFC(&mModel, "neck");
        fn_80091CFC(&mModel, "waist");
        mModel.fn_8031F2A4(boost::bind(&QuadrupedTask::fn_805686F4, this, _1, _2));
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x1C015;
        mStatus.mUnk18 |= 0x3000000;
        atn::Vector3 range((float)M_PI / 2, (float)M_PI, 0.0f);
        mSightControl.mUnk24 = range;
        return true;
    }
    return false;
}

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
    mUnk14B4 *= 0.8f;
    float angle = rotation.y + mUnk14B4 - mRotation.y;
    if ((float)__fabs(angle) > (float)M_PI / 4) {
        angle = (float)M_PI / 4 * (angle / (float)__fabs(angle));
    }
    mUnk14B4 = angle;
    if (mUnkFC0 != 0) {
        mUnk12A4_01 = 0;
        mSightControl.fn_80129978(&mUnkFC0->mModel, "neck", lbl_807C7030, 0.3f);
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
        fn_80063484(atn::DrawHelper::instance_, 20, 0xFFFF0000, mPosition.x, 3.0f + mPosition.y, mPosition.z,
                    mRotation.y, 0.0f, 12.0f, (float)M_PI / 2);
    }
}

void QuadrupedTask::Damaged(AttackInfo& info, int a) {
    fn_80151448(info);
    mSkill = 0;
    if (IsUnkI()) {
        if (mCtrlMode != 6 || (mUnk560 != 0x17 && mUnk560 != 0x3B)) {
            fn_8015E7A0(info.mUnk28 * 5.0f, -1, 0);
        }
        fn_800EB49C(this);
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
            if (mUnk570 > 0.1f && atn::fn_80011220(move.x) < 0.1f && atn::fn_80011220(move.y) < 0.1f &&
                atn::fn_80011220(move.z) < 0.1f) {
                if (++mAIData.mUnk2B0 > 3) {
                    if (fn_8016F67C(this)) {
                        atn::Vector3 front = fn_8014052C();
                    StartMountle(front);
                    }
                } else {
                    reset = false;
                }
            }
            if (reset) {
                mAIData.mUnk2B0 = 0;
            }
        } else if (mAIData.mUnkE2 == 4 && mAIData.mUnkE6 == 2) {
            fn_800EB270(this, 200);
        } else {
            atn::Vector3 move = mPosition;
            fn_80567600();
            move -= mPosition;
            if (mUnk570 > 0.1f && atn::fn_80011220(move.x) < 0.1f && atn::fn_80011220(move.y) < 0.1f &&
                atn::fn_80011220(move.z) < 0.1f) {
                if (++mAIData.mUnk2B0 > 3 && fn_8016F67C(this)) {
                    atn::Vector3 front = fn_8014052C();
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
            fn_80144710();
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
    int action = data->mUnkE2;
    if (data->mTarget != 0) {
        float distance = (chara->mPosition - data->mTarget->mPosition).fn_8000D3A4();
    }
    if (data->mUnk00 == 0) {
        pointMove->mUnk00 =
            scene->fn_803C1560(chara->mPosition, chara->fn_80179D44(), 0, 0, -1.0f, 1);
    }
    if (data->mUnkC0 >= 1) {
        if (data->mUnkE0_4000) {
            switch (data->mUnkE2) {
            case 0:
                mAIData.fn_8011C044(3);
                if (mAIData.mUnkBC <= 0) {
                    mAIData.mUnkBC = mUnk150C + rand() % mUnk1510;
                }
                break;
            case 1:
                mAIData.fn_8011C044(4);
                break;
            case 3:
                mAIData.fn_8011C044(4);
                break;
            case 4:
                mAIData.fn_8011C044(3);
                if (mAIData.mUnkBC <= 0) {
                    mAIData.mUnkBC = mUnk150C + rand() % mUnk1510;
                }
                break;
            }
        }
    } else {
        mAIData.fn_8011C044(0);
        mAIData.mUnkBC = 30;
    }
    if (action != data->mUnkE2) {
        data->mUnkE0_4000 = 0;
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
        if (mAIData.mUnk00 == 0) {
            fn_80567428(this);
        }
        fn_80567428(this);
        switch (mAIData.mUnkE2) {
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
        if (mAIData.mUnkE2 == 3 || mAIData.mUnkE2 == 4) {
            if (atn::fn_80011220(angle) >= atn::math::DegreeToRadian(75.0f)) {
                fn_8016D454(angle);
                return;
            }
        } else if (mAIData.mUnkE2 == 1) {
            if (atn::fn_80011220(angle) >= atn::math::DegreeToRadian(45.0f)) {
                fn_8016D454(MAX(atn::math::DegreeToRadian(-90.0f), MIN(atn::math::DegreeToRadian(90.0f), angle)));
                return;
            }
        }
    } else if (mCtrlMode == 7) {
        if (fn_80139F4C(&mStatus)) {
            speed = 0.0f;
            rotation = mRotation;
        } else {
            mPointMove.fn_80126214();
            atn::Vector3 direction = mPointMove.GetUnk58();
            speed = direction.fn_8000D3A4();
            if (speed > 0.0001f) {
                rotation = atn::fn_80011034(direction.GetNormalize());
            } else {
                rotation = mRotation;
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    motionSpeed *= mStatus.fn_8012DB04();
    ControlActionSub(speed, rotation, motionSpeed, 0);
}

void QuadrupedTask::ControlActionSub(float a, const atn::Vector3& b, float c, int d) {
    fn_8056796C(a, b, mMoveSpeed * c, 0);
}

void QuadrupedTask::fn_8056796C(float a, const atn::Vector3& direction, float moveSpeed, int b) {
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    float angle = atn::NormalizeAngle(direction.y - rotation.y);
    float step = atn::RenderConfig::instance_->mFrameStep;
    moveSpeed *= step;
    float rate = 0.75f * (float)__fabs(angle / (float)M_PI);
    float turnSpeed = mUnk56C;
    turnSpeed *= 1.0f + rate;
    float rotationSpeed = angle * turnSpeed;
    rotation.y += rotationSpeed;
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
        float rate = (float)__fabs(angle / (float)M_PI) - limit;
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
    if ((float)__fabs(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mUnk570 += 0.26f * a - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x *= 0.3f;
    mUnk574.z *= 0.3f;

    atn::Vector3 velocity;
    velocity.x = mUnk570 * (float)sin(rotation.y);
    velocity.y = 0.0f;
    velocity.z = mUnk570 * (float)cos(rotation.y);
    velocity *= step;
    if (mUnk570 > 1.0f) {
        velocity *= 2.0f;
    }
    if (!CharaStatus().mUnkE8.fn_801404E0(1)) {
        mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    velocity += mUnk6B8;
    mUnk6B8.x *= 0.8f;
    mUnk6B8.y = 0.0f;
    mUnk6B8.z *= 0.8f;
    if (mUnk6B8.fn_8000D3A4() < 0.1f) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    velocity += mUnk574;
    if (velocity.y < -6.0f) {
        velocity.y = -6.0f;
    }
    if (mActionMode == 1 && mModel.GetMotionFrame(0) <= 24.0f) {
        atn::Vector3 front(0.0f, 0.0f, 0.8333333f);
        front.fn_80011410(atn::RotMatrixY(mRotation.y));
        velocity += front * mStatus.fn_8012DB04();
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
    int hit = lbl_8087EE98->fn_8004D388(&entry, sphere.mCenter, velocity, sphere.mRadius, mask, &mColliCapsule, 0);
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
        turn = atn::NormalizeAngle(atn::fn_80011034(move.GetNormalize()).y - mRotation.y);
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
    if (mCtrlMode == 2 && mAIData.mUnkE2 >= 20 && mAIData.mUnkE2 <= 22 && !mAIData.mUnkE0_4000) {
        return;
    }
    float step = atn::RenderConfig::instance_->mFrameStep;
    atn::Motion* walkMotion = mModel.GetMotion(mUnk484[1]);
    float walkEnd = walkMotion != 0 ? walkMotion->fn_800A08D4() : 30.0f;
    if (0.0f == walkEnd) {
        walkEnd = 30.0f;
    }
    atn::Motion* runMotion = mModel.GetMotion(mUnk484[3]);
    float runEnd = runMotion != 0 ? runMotion->fn_800A08D4() : 30.0f;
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
        float blend = 1.0f - rate;
        if (blend < 0.0f) {
            blend = 0.0f;
        } else if (blend > 1.0f) {
            blend = 1.0f;
        }
        mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetUnk20(0, blend);

        blend = 1.0f - (float)__fabs(1.0f - rate);
        if (blend < 0.0f) {
            blend = 0.0f;
        } else if (blend > 1.0f) {
            blend = 1.0f;
        }
        mModel.SetMotion(1, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(1, walkSpeed);
        mModel.SetUnk20(1, blend);

        blend = rate - 1.0f;
        if (blend < 0.0f) {
            blend = 0.0f;
        } else if (blend > 1.0f) {
            blend = 1.0f;
        }
        mModel.SetMotion(2, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(2, runSpeed);
        mModel.SetUnk20(2, blend);
    }
}

void QuadrupedTask::fn_805686F4(atn::MotionBuffer* buffers, int count) {
    for (int i = 0; i < count; i++) {
        const char* name = mModel.mLod[0].mChunk->mNodes[i]->mName;
        if (strcmp(name, "neck") == 0) {
            if (mUnk648 == 0) {
                atn::Quaternion rotation = buffers[i].mRotation;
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
    if (fn_8012A288(&mSightControl, matrix, node)) {
        return;
    }
    const char* name = node.mName;
    if (strcmp(name, "neck") == 0) {
        if (mUnk648 == 0) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            atn::Matrix3x4 rotation = atn::RotMatrixY(mUnk580 - 0.7f * mUnk584);
            PSMTXConcat(rotation.m, matrix->m, matrix->m);
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "waist") == 0) {
        if (mCtrlMode != 8) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            atn::Matrix3x4 rotation = atn::EulerMatrix(atn::Vector3(0.0f, mUnk14B4, 0.1f * mUnk14B4));
            PSMTXConcat(rotation.m, matrix->m, matrix->m);
            matrix->SetTranslation(translation);
        }
    }
}

void QuadrupedTask::UpdateCollision() {
    mUnk620 = mUnk5B0;
    if (mUnk12A6_20) {
        if (mUnk648 != 0) {
            if (!GetUnk12A4_80()) {
                mUnk620 += 2.0f;
            }
        } else {
            if (mUnk570 > 2.0f * mUnk500.x && mUnk500.z > 2.005f * mUnk500.x) {
                mUnk620 += 2.0f * ((mUnk570 - 2.0f * mUnk500.x) / (mUnk500.z - 2.0f * mUnk500.x));
            }
        }
    }
    mUnk620 *= 1.5f;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start(mPosition.x, mPosition.y + mUnk620, mPosition.z);
    atn::Vector3 end;
    int node = mModel.GetNodeNoByName("tale", 0);
    if (node > -1) {
        end = mModel.mUnk008.mNodeMtx[node].GetTranslation();
        end.y -= 1.0f;
    } else {
        end = start;
        end.y += mUnk5B4 - 2.0f * mUnk620;
    }
    mColliCapsule.Set(start, end, mUnk620);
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
    if (mAIData.mUnkBC > 0) {
        mAIData.mUnkBC--;
    }
    if (mAIData.mUnkBC <= 0) {
        mAIData.mUnkE0_4000 = 1;
    }
}

void QuadrupedTask::fn_80568F14(float* speed, atn::Vector3* rotation) {
    *speed = 0.5f;
    atn::Vector3 direction = mAIData.fn_8011BF3C(0) - mPosition;
    *rotation = atn::fn_80011034(direction);
    if ((float)__fabs(atn::NormalizeAngle(rotation->y - mRotation.y)) > (float)M_PI / 4) {
        *rotation = atn::fn_80011034(direction);
    } else {
        *rotation = mRotation;
    }
    if (mAIData.mTarget != 0) {
        if (mAIData.mUnkBC > 0) {
            mAIData.mUnkBC--;
        }
        if (mAIData.mUnkBC <= 0) {
            mAIData.mUnkE0_4000 = 1;
        }
    }
}

void QuadrupedTask::fn_805693D0(float* speed, atn::Vector3* rotation) {
    CharaPointMove* pointMove = &mAIData.mPointMove;
    pointMove->fn_80126214();
    if (pointMove->GetUnk2C()) {
        mAIData.mUnkE0_4000 = 1;
    }
    atn::Vector3 direction = pointMove->GetUnk58();
    *speed = direction.fn_8000D3A4();
    if (*speed > 0.0001f) {
        atn::Vector3 normal = direction.GetNormalize();
        *rotation = atn::fn_80011034(normal);
    } else {
        *rotation = mRotation;
    }
}

void QuadrupedTask::fn_80569664(float* speed, atn::Vector3* rotation) {
    if (mAIData.mTarget != 0) {
        if (mAIData.mUnkBC > 0) {
            mAIData.mUnkBC--;
        }
        if (mAIData.mUnkBC <= 0) {
            if (mAIData.mTarget->fn_8016F4D8(this) ? true : mAIData.mTarget->fn_8016F530(0) != 0) {
                mAIData.mUnkE0_4000 = 1;
                mAIData.mTarget->fn_8016F530(this);
            }
        }
        atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
        *speed = direction.fn_8000D3A4();
        if (*speed < 0.00001f) {
            *speed = 0.0f;
            *rotation = mRotation;
            mAIData.mUnkE0_4000 = 1;
            return;
        }
        direction.fn_800F7FF0();
        if (*speed < 0.8f * mUnk1500) {
            *speed = MIN(1.0f, MAX(mUnk1500 - *speed, 0.41f));
            *rotation = atn::fn_80011034(-direction);
            rotation->y -= (float)M_PI / 4;
        } else if (*speed > 1.2f * mUnk1500) {
            *speed = 0.5f;
            atn::Vector3 toTarget = mAIData.fn_8011BF3C(0) - mPosition;
            *rotation = atn::fn_80011034(toTarget);
            if ((float)__fabs(atn::NormalizeAngle(rotation->y - mRotation.y)) > (float)M_PI / 4) {
                *rotation = atn::fn_80011034(toTarget);
            } else {
                *rotation = mRotation;
            }
        } else {
            *speed = 0.5f;
            *rotation = atn::fn_80011034(direction);
            rotation->y += (float)M_PI / 2;
        }
    } else {
        mAIData.mUnkE0_4000 = 1;
    }
}

void QuadrupedTask::fn_8056A040(float* speed, atn::Vector3* rotation) {
    CharaPointMove* pointMove = &mAIData.mPointMove;
    if (mAIData.mTarget != 0) {
        if (mAIData.mUnkE6 == 0) {
            pointMove->fn_80126214();
            if (pointMove->mUnk04 == pointMove->mUnk08) {
                pointMove->fn_80127D8C(0, 0, 0);
            } else {
                atn::Vector3 direction = pointMove->GetUnk58();
                *speed = direction.fn_8000D3A4();
                if (*speed > 0.0001f) {
                    *rotation = atn::fn_80011034(direction.GetNormalize());
                } else {
                    *rotation = mRotation;
                }
            }
            if (pointMove->GetUnk2C()) {
                mAIData.mUnkE6 = 1;
            }
        } else if (mAIData.mUnkE6 == 1) {
            mAIData.mUnkE8++;
            atn::Vector3 direction = mAIData.fn_8011BF3C(0) - mPosition;
            direction.y = 0.0f;
            *speed = direction.fn_8000D3A4();
            float radius = mAIData.mTarget->mUnk5B0;
            *speed -= radius;
            if (*speed > mStatus.mUnkE8.mUnk28) {
                *rotation = atn::fn_80011034(direction);
            } else {
                *speed = 0.0f;
                *rotation = mRotation;
                mAIData.mUnkE6 = 2;
            }
        } else if (mAIData.mUnkE6 == 2) {
            mAIData.mUnkE8 = 0;
            mAIData.mUnkE6 = 3;
            mAIData.mTarget->fn_8016F5EC(this);
        } else if (mAIData.mUnkE6 == 3) {
            *speed = 2.0f;
            *rotation = mRotation;
            atn::Vector3 direction = mAIData.fn_8011BF3C(0) - mPosition;
            if (atn::NormalizeAngle(rotation->y - atn::fn_80011034(direction).y) > 0.0f) {
                rotation->y += 2.0f * (float)M_PI / 180.0f;
            } else {
                rotation->y -= 2.0f * (float)M_PI / 180.0f;
            }
            if (++mAIData.mUnkE8 > 30) {
                mAIData.mUnkE8 = 0;
                mAIData.mUnkE0_4000 = 1;
            }
        }
    } else {
        mAIData.mUnkE0_4000 = 1;
    }
}
