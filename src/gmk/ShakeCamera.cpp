#include "gmk/ShakeCamera.h"

extern "C" int rand(void);
extern "C" double sqrt(double x);

extern "C" const float lbl_808865F8; // 1.0f
extern "C" const float lbl_808865FC; // 0.0f
extern "C" const float lbl_80886600; // 1000.0f
extern "C" const float lbl_80886604; // 1.5f
extern "C" const float lbl_80886608; // 0.5f
extern "C" const float lbl_8088660C; // 0.1f
extern "C" const float lbl_80886610; // 0.01f

extern "C" void fn_800C31F4(gmk::ShakeSoundParam*, const char*, int, int);
extern "C" void fn_800CB688(gmk::ShakeSoundParam*, float, int);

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
    float minF;
    float maxF;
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
        ShakeCameraGlobal* globalObj;
        maxF = mFloat114;
        minF = mFloat110;
        frac = (float)(rand() % 1001) / lbl_80886600;
        globalObj = lbl_8087F430;
        globalObj->mField96C %= 2;
        globalObj->mField970 = mField104;
        minF = (maxF - minF) * frac + minF;
        sx = mShakeX * minF;
        sy = mShakeY * minF;
        globalObj->mField974 = sx;
        globalObj->mField978 = sy;
        if (lbl_8087F430->mField54E4 != 0) {
            return;
        }
    }

    len = sqrt(sx * sx + sy * sy);
    len2 = sqrt(minF);
    if (len2 * len < lbl_80886604) {
        len = sqrt(sx * sx + sy * sy);
        len2 = sqrt(minF);
    }

    fn_800C31F4(&soundParam, "SE_DGCOM_008", 0, -1);
    ShakeCameraGlobal2* global2 = lbl_8087EFE8;
    frac = (float)(rand() % 1001) / lbl_80886600;
    pitch = global2->mField34CC * frac - global2->mField34CC * lbl_80886608 + lbl_808865F8;
    fn_800CB688(&soundParam, pitch, 0);
    DestroyPlayEffectSub(&soundParam, -1);
}

void ShakeCamera::Slot8() {
    GimmickParam16 localParam;
    ShakeCameraModel* model;
    float one = lbl_808865F8;
    float zero = lbl_808865FC;

    model = mModel;
    __vec2x32float__ pair = *(__vec2x32float__*)&model->mVec04;
    float z = model->mVec04.z;
    mPoseObj.mVec0C.z = z;
    *(__vec2x32float__*)&mPoseObj.mVec0C = pair;
    mPoseObj.mFloats18[1] = model->mField14;
    mShakeX = model->mField40;
    mShakeY = model->mField44;
    mField104 = model->mField20;
    mDivisor108 = model->mField24;
    mField10C = model->mField28;
    mFloat110 = one;
    mFloat114 = zero;

    localParam.mField00 = 1;
    localParam.mField04 = 0;
    localParam.mField08 = 0;
    localParam.mField0C = 0;
    localParam.mField10 = 0;
    localParam.mFloat14 = zero;
    localParam.mFloat18 = zero;
    localParam.mFloat1C = zero;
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
    GetScriptParamFloat(obj, "shake_x", &mShakeX, lbl_808865FC, lbl_80886600, lbl_8088660C, 0, 0);
    GetScriptParamFloat(obj, "shake_y", &mShakeY, lbl_808865FC, lbl_80886600, lbl_8088660C, 0, 0);
    GetScriptParamInt(obj, "shake_frame", &mField104, 0, 100000, 1, 0, 0);
    GetScriptParamInt(obj, "wait_frame", &mDivisor108, 0, 100000, 1, 0, 0);
    GetScriptParamInt(obj, "wait_frame_min", &mField10C, 0, 100000, 1, 0, 0);
    GetScriptParamFloat(obj, "rate_min", &mFloat110, lbl_808865FC, lbl_80886600, lbl_80886610, 0, 0);
    GetScriptParamFloat(obj, "rate_max", &mFloat114, lbl_808865FC, lbl_80886600, lbl_80886610, 0, 0);
}

} // namespace gmk
