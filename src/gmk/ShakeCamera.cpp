#include "gmk/ShakeCamera.h"

extern "C" int rand(void);

const char* const gShakeCameraEmptyName = "";

namespace gmk {

ShakeCamera::~ShakeCamera() {
}

bool ShakeCamera::Query() {
    return !CheckCommonState();
}

void ShakeCamera::Draw() {
}

void ShakeCamera::LoopExecute() {
    float maxF;
    float minF;
    float t;
    float frac;
    float sx;
    float sy;
    float len;
    float len2;
    float pitch;
    ShakeSoundParam soundParam;

    if (mState == 1) {
        return;
    }
    if (mState != 2) {
        return;
    }
    mTimer--;
    if (mTimer >= 0) {
        return;
    }

    mTimer = mField10C + rand() % mDivisor108;
    {
        maxF = mFloat114;
        minF = mFloat110;
        ShakeCameraGlobal* globalObj;
        frac = (float)(rand() % 1001) / 1000.0f;
        globalObj = gShakeCameraGlobal;
        globalObj->mField96C %= 2;
        globalObj->mField970 = mField104;
        t = minF + (maxF - minF) * frac;
        sx = mShakeX * t;
        sy = mShakeY * t;
        globalObj->mField974 = sx;
        globalObj->mField978 = sy;
        if (globalObj->mField54E4 != 0) {
            return;
        }
    }

    len = SqrtFloat(sx * sx + sy * sy);
    len2 = SqrtFloat(t);
    if (len2 * len < 1.5f) {
        len = SqrtFloat(sx * sx + sy * sy);
        len2 = SqrtFloat(t);
    }

    PlayShakeSound(&soundParam, "SE_DGCOM_008", 0, -1);
    frac = (float)(rand() % 1001) / 1000.0f;
    pitch = 0.5f * gShakeCameraGlobal2->mField34CC - gShakeCameraGlobal2->mField34CC * frac + 0.0f;
    SetShakeSoundPitch(&soundParam, pitch, -1);
    DestroyShakeSound(&soundParam, -1);
}

void ShakeCamera::Slot8(GimmickParam16* param) {
    GimmickParam16 localParam;
    ShakeCameraModel* model;

    (void)param;
    model = mModel;
    mPoseObj.mVec0C = model->mVec04;
    mPoseObj.mFloats18[1] = model->mField14;
    mShakeX = model->mField40;
    mShakeY = model->mField44;
    mField104 = model->mField20;
    mDivisor108 = model->mField24;
    mField10C = model->mField28;
    mFloat110 = 1.0f;
    mFloat114 = 0.0f;

    localParam.mField00 = 1;
    localParam.mField04 = 0;
    localParam.mField08 = 0;
    localParam.mField0C = 0;
    localParam.mField10 = 0;
    localParam.mFloat14 = 0.0f;
    localParam.mFloat18 = 0.0f;
    localParam.mFloat1C = 0.0f;
    Slot14(&localParam.mField00);
}

int ShakeCamera::Slot14(int* arg) {
    int value;

    if (arg == 0) {
        return 0;
    }
    value = *arg;
    if (value == 1 || value == 2) {
        mState = value;
        mTimer = mField10C + rand() % mDivisor108;
    }
    return mState;
}

bool ShakeCamera::Slot22() {
    bool result = false;
    if (mState >= 2 && mModel->mField7C != 0) {
        result = true;
    }
    return result;
}

void ShakeCamera::Slot25(atn::Task* arg) {
    char nameBuf[0x28];
    atn::Task* obj;

    MakeNameKey(nameBuf);
    if (mFieldF0 == 0 && arg != 0 && gShakeCameraScriptObject != 0) {
        obj = GetScriptObject(arg, nameBuf);
        mFieldF0 = obj;
    } else {
        obj = 0;
    }

    GetScriptParamInt(obj, "state", &mState, 0, 99, 1, 0, 0);
    GetScriptParamFloat(obj, "shake_x", &mShakeX, 0.0f, 1000.0f, 0.1f, 0, 0);
    GetScriptParamFloat(obj, "shake_y", &mShakeY, 0.0f, 1000.0f, 0.1f, 0, 0);
    GetScriptParamInt(obj, "shake_frame", &mField104, 0, 100000, 1, 0, 0);
    GetScriptParamInt(obj, "wait_frame", &mDivisor108, 0, 100000, 1, 0, 0);
    GetScriptParamInt(obj, "wait_frame_min", &mField10C, 0, 100000, 1, 0, 0);
    GetScriptParamFloat(obj, "rate_min", &mFloat110, 0.0f, 1000.0f, 0.01f, 0, 0);
    GetScriptParamFloat(obj, "rate_max", &mFloat114, 0.0f, 1000.0f, 0.01f, 0, 0);
}

} // namespace gmk
