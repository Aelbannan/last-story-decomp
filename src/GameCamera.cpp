#include "GameCamera.h"

#include <string.h>

#include "atn/GraphicsDevice.h"

extern "C" {
float fn_80076FF8(atn::GraphicsDevice* device);  // screen width / height, corrected for 4:3 and 16:9
}

// 0x8037D8B8
GameCamera::GameCamera()
    : mCamera(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0),
      mUnk1F4(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0), mDrawDebugInfo(0), mUnk7F4(0), mMode(0),
      mUnk804(0), mUnk808(0), mTarget(0), mUnk838(0), mUnk83C(0), mUnk840(0.0f, 0.0f, 0.0f),
      mUnk84C(0.0f, 0.0f, 0.0f), mUnk858(0), mUnk880(0), mUnk884(0.0f, 0.0f, 0.0f), mUnk890(0.0f, 0.0f, 0.0f),
      mUnk89C(0), mUnk8A0(3.1415927f), mUnk8A4(0.0f), mUnk8A8(0.0f), mUnk8AC(0.0f), mUnk8B0(0.0f), mUnk8B4(0.0f),
      mUnk8B8(0.0f), mUnk8BC(0.0f), mUnk8C0(0.0f), mUnk8C4(0.0f), mUnk8C8(0.0f), mUnk8CC(0), mUnk8D0(-1), mUnk8D4(0),
      mBirdViewLockOnSpeed(0.03f), mBirdViewLockOnLength(16.0f), mUnk8E0(1), mUnk8E4(0), mUnk8E8(0), mUnk8EC(0),
      mUnk8F0(0), mUnk8F4(0), mUnk8F8(0.0f), mUnk8FC(1.0f), mUnk958(0.0f), mUnk95C(1.0f), mUnk96C(0.0f), mUnk970(0.0f),
      mUnk974(0.0f), mUnk984(0), mUnk988(0.0f), mInterpSpeed(0.25f), mInterpFrame(10), mCollisionMode(1),
      mPadDisableAngle(0.69813174f), mPadDisableFrame(15), mUnkA0C(0.0f), mUnkA10(0.0f), mUnkA14(0.0f), mUnkA18(0.0f),
      mUnkA1C(0.0f), mUnkA20(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0), mUnkC14(-1.0f), mUnkC1C(0.0f),
      mUnkC20(0), mUnkC84(0), mUnkCA0(0.0f), mUnkCA4(0.0f), mUnkCA8(1.0f) {
    mCamera.SetAspectRate(fn_80076FF8(atn::GraphicsDevice::instance_));
    mPrevMode = mMode;
    memset(&mFixProgramParam, 0, sizeof(mFixProgramParam));
    fn_8037DD00();
    fn_8037E9E0();

    mUnkC54.mUnk10 = 400.0f;
    mUnkC54.mUnk14 = 500.0f;
    mUnkC54.mUnk18 = 30.0f;
    mUnkC54.mUnk1C = 10.0f;
    for (int i = 0; i < 3; i++) {
        mUnkC88[i].x = mUnkC88[i].y = 0.0f;
    }
    for (int i = 0; i < 8; i++) {
        mUnk98C[i].x = mUnk98C[i].y = mUnk98C[i].z = 0.0f;
    }
}

// 0x8037DC68
GameCamera::~GameCamera() {}
