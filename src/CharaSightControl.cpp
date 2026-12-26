#include "CharaSightControl.h"

#include "CharaTask.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/ModelBase.h"
#include "atn/NodeChunk.h"

#include <string.h>

// 0x8012980C
CharaSightControl::CharaSightControl()
    : mOwner(0),
      mType(0),
      mUnk08(0),
      mOffset(0.0f, 0.0f, 0.0f),
      mUnk18(0.0f, 0.0f, 0.0f),
      mUnk24(0.62831855f, 0.7853982f, 0.0f),
      mUnk30(0),
      mUnk34(0),
      mUnk35(0),
      mUnk36(1),
      mSpeed(0.3f),
      mEyeType(0),
      mUnk50(0),
      mEyeOffset(0.0f, 0.0f, 0.0f),
      mEyeSpeed(0.3f) {
    mUnk3C = 0.0f;
    mUnk40 = 0.0f;
    mUnk44 = 0.0f;
    mUnk48 = 0.0f;
    for (int i = 0; i < 2; i++) {
        mUnk60[i].Set(0.0f, 0.0f, 0.0f);
    }
}

// 0x801298AC
CharaSightControl::~CharaSightControl() {}

// 0x801298EC
void CharaSightControl::fn_801298EC(CharaTask* owner) {
    mOwner = owner;
    mUnk30 = owner->mModel.GetNodeNoByName("neck", 0);
}

// 0x80129930
void CharaSightControl::fn_80129930(const atn::Vector3& offset, float speed) {
    mOffset = offset;
    mType = 2;
    mSpeed = speed;
}

// 0x80129954
void CharaSightControl::fn_80129954(const atn::Vector3& offset, float speed) {
    mOffset = offset;
    mType = 3;
    mSpeed = speed;
}

// 0x80129978
void CharaSightControl::fn_80129978(atn::ModelBase* model, const char* node, const atn::Vector3& offset, float speed) {
    if (node != 0) {
        mUnk08 = model->GetNodeMatrix(node);
        mOffset = offset;
        mType = 1;
        mSpeed = speed;
    } else {
        mUnk08 = &model->mUnk008.mMtx;
        mOffset = offset;
        mType = 1;
        mSpeed = speed;
    }
}

// 0x80129A48
void CharaSightControl::fn_80129A48(float speed) {
    mUnk08 = 0;
    mOffset.Set(0.0f, 0.0f, 0.0f);
    mType = 0;
    mSpeed = speed;
}

// 0x80129A6C
void CharaSightControl::fn_80129A6C() {
    atn::Vector3 targetRot(0.0f, 0.0f, 0.0f);
    atn::Vector3 maxAngle(mUnk24);

    mUnk3C = 0.0f;
    mUnk40 = 0.0f;
    mUnk44 = 0.0f;
    mUnk48 = 0.0f;

    switch (mUnk36) {
        case 0:
            mUnk3C = 1.0f;
            break;
        case 1:
            mUnk3C = 0.5f;
            mUnk40 = 0.5f;
            break;
        case 2:
            mUnk3C = 0.4f;
            mUnk40 = 0.4f;
            mUnk44 = 0.2f;
            maxAngle *= 1.5f;
            break;
        case 3:
            mUnk3C = 0.35f;
            mUnk40 = 0.35f;
            mUnk44 = 0.1f;
            maxAngle *= 2.0f;
            break;
    }

    if (mType == 3) {
        targetRot = mOffset;
        if (atn::fn_80013404(targetRot.y) > mUnk24.y) {
            targetRot.y = targetRot.y > 0.0f ? mUnk24.y : -mUnk24.y;
        }
        if (atn::fn_80013404(targetRot.x) > mUnk24.x) {
            targetRot.x = targetRot.x > 0.0f ? mUnk24.x : -mUnk24.x;
        }
    } else if (mType != 0) {
        atn::Vector3 targetPos(mOffset);
        if (mType == 1 && mUnk08 != 0) {
            targetPos += mUnk08->GetTranslation();
        }
        atn::Vector3 dir;
        if (mUnk30 < 0) {
            targetRot = mOwner->GetDirection();
        } else {
            dir = targetPos - mOwner->GetModel()->GetNodeMatrix(mUnk30)->GetTranslation();
            if (dir.IsZero()) {
                targetRot = mOwner->GetDirection();
            } else {
                dir.fn_800F7FF0();
                targetRot = atn::fn_80011034(dir);
            }
        }
        targetRot.fn_8012A218(atn::NormalizeAngle);
        targetRot.y -= mOwner->GetDirection().y;
        targetRot.fn_8012A218(atn::NormalizeAngle);
        targetRot *= 0.7f;
        if (targetRot.x > 0.0f) {
            targetRot.x *= 0.8f;
        }
        if (atn::fn_80013404(targetRot.y) > maxAngle.y) {
            targetRot.y = targetRot.y > 0.0f ? maxAngle.y : -maxAngle.y;
        }
        if (atn::fn_80013404(targetRot.x) > maxAngle.x) {
            targetRot.x = targetRot.x > 0.0f ? maxAngle.x : -maxAngle.x;
        }
    }

    mUnk18 = atn::Lerp(mUnk18, targetRot, mSpeed);
    mUnk34 = 0;
    if (mType == 3) {
        mUnk34 = 1;
    } else if (atn::fn_80013404(mUnk18.x) > 0.001f || atn::fn_80013404(mUnk18.y) > 0.001f) {
        mUnk34 = 1;
    }

    atn::Vector3 eyeMax(atn::math::DegreeToRadian(10.0f), atn::math::DegreeToRadian(25.0f), 0.0f);
    atn::Vector3 eyeMin(atn::math::DegreeToRadian(-15.0f), atn::math::DegreeToRadian(-25.0f), 0.0f);
    atn::Vector3 eyeTargetRot[2];
    if (mEyeType == 3) {
        eyeTargetRot[0] = mEyeOffset;
        eyeTargetRot[1] = mEyeOffset;
    } else if (mEyeType != 0) {
        atn::Vector3 eyeTargetPos(mEyeOffset);
        if (mEyeType == 1 && mUnk50 != 0) {
            eyeTargetPos += mUnk50->GetTranslation();
        }
        int eyeNodeNo[2];
        eyeNodeNo[0] = mOwner->GetModel()->GetNodeNoByName("eye_L", 0);
        eyeNodeNo[1] = mOwner->GetModel()->GetNodeNoByName("eye_R", 0);
        for (int i = 0; i < 2; i++) {
            atn::Vector3 dir;
            if (eyeNodeNo[i] < 0) {
                eyeTargetRot[i] = mOwner->GetDirection();
            } else {
                dir = eyeTargetPos - mOwner->GetModel()->GetNodeMatrix(eyeNodeNo[i])->GetTranslation();
                if (dir.IsZero()) {
                    eyeTargetRot[i] = mOwner->GetDirection();
                } else {
                    dir.fn_800F7FF0();
                    eyeTargetRot[i] = atn::fn_80011034(dir);
                }
            }
            eyeTargetRot[i].fn_8012A218(atn::NormalizeAngle);
            atn::Vector3 headDir(0.0f, 0.0f, 10.0f);
            headDir.fn_80011410(atn::GetRotationMatrix(*mOwner->GetModel()->GetNodeMatrix("head")));
            atn::Vector3 headRot = atn::fn_80011034(headDir);
            headRot.fn_8012A218(atn::NormalizeAngle);
            eyeTargetRot[i].y -= headRot.y;
            eyeTargetRot[i].fn_8012A218(atn::NormalizeAngle);
            eyeTargetRot[i] *= 0.9f;
            eyeTargetRot[i].y = MIN(eyeMax.y, MAX(eyeMin.y, eyeTargetRot[i].y));
            eyeTargetRot[i].x = MIN(eyeMax.x, MAX(eyeMin.x, eyeTargetRot[i].x));
        }
    } else {
        eyeTargetRot[0].Set(0.0f, 0.0f, 0.0f);
        eyeTargetRot[1].Set(0.0f, 0.0f, 0.0f);
    }

    mUnk35 = 0;
    for (int i = 0; i < 2; i++) {
        mUnk60[i] = atn::Lerp(mUnk60[i], eyeTargetRot[i], mEyeSpeed);
        if (mEyeType == 3) {
            mUnk35 = 1;
        } else if (atn::fn_80013404(mUnk60[i].x) > 0.001f || atn::fn_80013404(mUnk60[i].y) > 0.001f) {
            mUnk35 = 1;
        }
    }
}

// 0x8012A288
int CharaSightControl::fn_8012A288(atn::Matrix3x4* matrix, const atn::NodeChunk& node) {
    if (mUnk34 != 0) {
        if (strcmp(node.mName, "head") == 0) {
            atn::Matrix3x4 m(*matrix);
            m.fn_80149624(-mUnk18.x * mUnk3C);
            if (mType == 3) {
                m.fn_80144ED4(mUnk18.z * mUnk3C);
            }
            *matrix = m;
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            matrix->fn_801495E8(atn::RotMatrixY(mUnk18.y * mUnk3C));
            matrix->SetTranslation(translation);
            return 1;
        } else if (mUnk36 >= 1 && strcmp(node.mName, "neck") == 0) {
            atn::Matrix3x4 m(*matrix);
            m.fn_80149624(-mUnk18.x * mUnk40);
            if (mType == 3) {
                m.fn_80144ED4(mUnk18.z * mUnk40);
            }
            *matrix = m;
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            matrix->fn_801495E8(atn::RotMatrixY(mUnk18.y * mUnk40));
            matrix->SetTranslation(translation);
            return 1;
        } else if (mUnk36 >= 2 && strcmp(node.mName, "spine1") == 0) {
            atn::Matrix3x4 m(*matrix);
            m.fn_80149624(-mUnk18.x * mUnk44);
            *matrix = m;
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            matrix->fn_801495E8(atn::RotMatrixY(mUnk18.y * mUnk44));
            matrix->SetTranslation(translation);
            return 1;
        } else if (mUnk36 >= 3 && strcmp(node.mName, "spine") == 0) {
            atn::Matrix3x4 m(*matrix);
            m.fn_80149624(-mUnk18.x * mUnk48);
            *matrix = m;
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            matrix->fn_801495E8(atn::RotMatrixY(mUnk18.y * mUnk48));
            matrix->SetTranslation(translation);
            return 1;
        }
    }
    if (mUnk35 != 0) {
        if (strcmp(node.mName, "eye_L") == 0) {
            atn::Matrix3x4 m(*matrix);
            m.RotateX(mUnk60[0].x);
            if (mType == 3) {
                m.fn_80144ED4(mUnk60[0].z);
            }
            m.fn_80149624(mUnk60[0].y);
            *matrix = m;
            return 1;
        } else if (strcmp(node.mName, "eye_R") == 0) {
            atn::Matrix3x4 m(*matrix);
            m.RotateX(mUnk60[1].x);
            if (mType == 3) {
                m.fn_80144ED4(mUnk60[1].z);
            }
            m.fn_80149624(mUnk60[1].y);
            *matrix = m;
            return 1;
        }
    }
    return 0;
}

// 0x8012ABD0
void CharaSightControl::fn_8012ABD0(const atn::Vector3& offset, float speed) {
    mEyeOffset = offset;
    mEyeType = 3;
    mSpeed = speed;
}

// 0x8012ABF4
void CharaSightControl::SetEyeTargetPoint(const atn::Vector3& offset, float speed) {
    mEyeOffset = offset;
    mEyeType = 2;
    mEyeSpeed = speed;
}

// 0x8012AC18
void CharaSightControl::fn_8012AC18(const atn::Matrix3x4* matrix, const atn::Vector3& offset, float speed) {
    mUnk50 = matrix;
    mEyeOffset = offset;
    mEyeType = 1;
    mEyeSpeed = speed;
}

// 0x8012AC40
void CharaSightControl::ClearEyeTarget(float speed) {
    mUnk50 = 0;
    mEyeOffset.Set(0.0f, 0.0f, 0.0f);
    mEyeType = 0;
    mEyeSpeed = speed;
}

// 0x8012AC64
void CharaSightControl::fn_8012AC64(atn::MindowsListener* listener, int** value) {
    CharaSightControl* self = (CharaSightControl*)listener;
    float speed = self->mSpeed;
    float eyeSpeed = self->mEyeSpeed;
    self->mSpeed = 1.0f;
    self->mEyeSpeed = 1.0f;
    self->fn_80129A6C();
    self->mOwner->mModel.fn_8000D430(0);
    self->mSpeed = speed;
    self->mEyeSpeed = eyeSpeed;
}

// 0x8012AD20
void CharaSightControl::fn_8012AD20(atn::MindowsFolder* folder) {
    atn::MindowsFolder* sightFolder = folder->AddFolder("Sight");
    sightFolder->AddInt("type", &mType, 0, 3, 1, fn_8012AC64, (atn::MindowsListener*)this);
    sightFolder->AddVector3("offset", &mOffset, -100000.0f, 100000.0f, 1.0f, fn_8012AC64, (atn::MindowsListener*)this);
    sightFolder->AddFloat("speed", &mSpeed, 0.0f, 1.0f, 0.1f, 0, 0);
    sightFolder->AddInt("eyeType", &mEyeType, 0, 3, 1, fn_8012AC64, (atn::MindowsListener*)this);
    sightFolder->AddVector3("eyeOffset", &mEyeOffset, -100000.0f, 100000.0f, 1.0f, fn_8012AC64,
                            (atn::MindowsListener*)this);
    sightFolder->AddFloat("eyeSpeed", &mEyeSpeed, 0.0f, 1.0f, 0.1f, 0, 0);
}
