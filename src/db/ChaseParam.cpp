#include <string.h>

#include "Config.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/Loader.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"

// Reads /boot/chase_param.csv into Config. The file name is descriptive.
extern "C" void fn_8020A90C() {
    int size = 0;
    char* data = atn::Loader::sInstance->ReadFile("/boot/chase_param.csv", &size, 0x20);
    atn::Csv csv(data, size);
    while (csv.NextLine()) {
        const char* name = csv.GetNextCell();
        if (strcmp(name, "visSearchDistance") == 0) {
            Config::GetInstance()->mChase.mVisSearchDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "visChaseDistance") == 0) {
            Config::GetInstance()->mChase.mVisChaseDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "visAngle") == 0) {
            Config::GetInstance()->mChase.mVisAngle = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
        }
        if (strcmp(name, "hearWalk") == 0) {
            Config::GetInstance()->mChase.mHearWalk = atn::atof(csv.GetNextCell());
        }
        if (strcmp(name, "hearRun") == 0) {
            Config::GetInstance()->mChase.mHearRun = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "catchDistance") == 0) {
            Config::GetInstance()->mChase.mCatchDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "scanRate") == 0) {
            Config::GetInstance()->mChase.mScanRate = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
        } else if (strcmp(name, "walkSpeed") == 0) {
            Config::GetInstance()->mChase.mWalkSpeed = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "runSpeed") == 0) {
            Config::GetInstance()->mChase.mRunSpeed = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "lostSpeed") == 0) {
            Config::GetInstance()->mChase.mLostSpeed = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "returnSpeed") == 0) {
            Config::GetInstance()->mChase.mReturnSpeed = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chaseDelay") == 0) {
            Config::GetInstance()->mChase.mChaseDelay = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "loseTime") == 0) {
            Config::GetInstance()->mChase.mLoseTime = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "findTime") == 0) {
            Config::GetInstance()->mChase.mFindTime = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "waitTime") == 0) {
            Config::GetInstance()->mChase.mWaitTime = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "catchDelay") == 0) {
            Config::GetInstance()->mChase.mCatchDelay = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "catchDamage") == 0) {
            Config::GetInstance()->mChase.mCatchDamage = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "releaseSwingCount") == 0) {
            Config::GetInstance()->mChase.mReleaseSwingCount = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "capturedTime") == 0) {
            Config::GetInstance()->mChase.mCapturedTime = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "chWalkSpeed") == 0) {
            Config::GetInstance()->mChaseNpc.mWalkSpeed = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chMinSpeed") == 0) {
            Config::GetInstance()->mChaseNpc.mMinSpeed = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chMaxSpeed") == 0) {
            Config::GetInstance()->mChaseNpc.mMaxSpeed = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chRunToWalkFrames") == 0) {
            Config::GetInstance()->mChaseNpc.mRunToWalkFrames = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "chRunToWalkDistance") == 0) {
            Config::GetInstance()->mChaseNpc.mRunToWalkDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chSeeRunDistance") == 0) {
            Config::GetInstance()->mChaseNpc.mSeeRunDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chMinRunDistance") == 0) {
            Config::GetInstance()->mChaseNpc.mMinRunDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chRunStopDistance") == 0) {
            Config::GetInstance()->mChaseNpc.mRunStopDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chCatchDistance") == 0) {
            Config::GetInstance()->mChaseNpc.mCatchDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chCatchRest") == 0) {
            Config::GetInstance()->mChaseNpc.mCatchRest = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "chAcceleration") == 0) {
            Config::GetInstance()->mChaseNpc.mAcceleration = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chDeceleration") == 0) {
            Config::GetInstance()->mChaseNpc.mDeceleration = atn::atof(csv.GetNextCell());
        } else if (strcmp(name, "chDecelerationFrames") == 0) {
            Config::GetInstance()->mChaseNpc.mDecelerationFrames = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "chRunnerHit") == 0) {
            Config::GetInstance()->mChaseNpc.mRunnerHit = atn::atoi(csv.GetNextCell());
        } else if (strcmp(name, "chPlayerHit") == 0) {
            Config::GetInstance()->mChaseNpc.mPlayerHit = atn::atoi(csv.GetNextCell());
        }
    }
    atn::FileFreeBuffer(data, false);
}
