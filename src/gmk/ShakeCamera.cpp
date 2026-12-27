#include "gmk/ShakeCamera.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "Random.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"

extern "C" double sqrt(double x);

inline float sqrtf(float x) {
    return (float)sqrt(x);
}


namespace gmk {

ShakeCamera* ShakeCamera::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) ShakeCamera(parent, point);
    }
    return 0;
}

ShakeCamera::~ShakeCamera() {
}

bool ShakeCamera::Query() {
    return !CheckCommonState();
}

void ShakeCamera::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.y = mPoint->mRotationY;
    mShakeX = mPoint->mFloatParams[0];
    mShakeY = mPoint->mFloatParams[1];
    mField104 = mPoint->mIntParams[0];
    mDivisor108 = mPoint->mIntParams[1];
    mField10C = mPoint->mIntParams[2];
    mFloat110 = 1.0f;
    mFloat114 = 0.0f;

    ScriptParam param(1);
    ScriptTrigger(&param);
}

void ShakeCamera::LoopExecute() {
    if (mState == 1) {
        return;
    }
    if (mState == 2) {
        if (--mTimer < 0) {
            mTimer = mField10C + rand() % mDivisor108;
            float rate = GetRandom(mFloat110, mFloat114);
            float x = mShakeX * rate;
            float y = mShakeY * rate;
            GameTask::instance_->mCamera.SetShake(mField104, x, y);
            if (GameTask::instance_->mUnk54E4 == 0) {
                atn::SoundHandle sound =
                    atn::SE::Play("SE_DGCOM_008", MIN(sqrtf(rate) * sqrtf(x * x + y * y), 1.5f), 0, -1);
                sound.SetPitch(atn::SoundManager::instance_->GetRandomPitch(), 0);
            }
        }
    }
}

void ShakeCamera::Draw() {
}

int ShakeCamera::ScriptTrigger(ScriptParam* param) {
    int value;

    if (param == 0) {
        return 0;
    }
    value = param->mState;
    if (value == 1 || value == 2) {
        mState = value;
        mTimer = mField10C + rand() % mDivisor108;
    }
    return mState;
}

bool ShakeCamera::Slot22() {
    bool result = false;
    if (mState >= 2 && mPoint->mUnk7C != 0) {
        result = true;
    }
    return result;
}

void ShakeCamera::Slot25(atn::MindowsFolder* folder) {
    char name[0x28];

    MakeNameKey(name);
    folder = mFolder.CreateFolder(folder, name);

    folder->AddInt("state", &mState, 0, 99, 1, 0, 0);
    folder->AddFloat("shake_x", &mShakeX, 0.0f, 1000.0f, 0.1f, 0, 0);
    folder->AddFloat("shake_y", &mShakeY, 0.0f, 1000.0f, 0.1f, 0, 0);
    folder->AddInt("shake_frame", &mField104, 0, 100000, 1, 0, 0);
    folder->AddInt("wait_frame", &mDivisor108, 0, 100000, 1, 0, 0);
    folder->AddInt("wait_frame_min", &mField10C, 0, 100000, 1, 0, 0);
    folder->AddFloat("rate_max", &mFloat110, 0.0f, 1000.0f, 0.01f, 0, 0);
    folder->AddFloat("rate_min", &mFloat114, 0.0f, 1000.0f, 0.01f, 0, 0);
}

} // namespace gmk
