#include "GameCamera.h"

#include <string.h>

#include "BattleCharaTask.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "ChaseManager.h"
#include "CharaTaskUnk680.h"
#include "Config.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "Random.h"
#include "SetConfig.h"
#include "TacView.h"
#include "TownTask.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/StringUtil.h"
#include "atn/XSCameraAnimation.h"
#include "MP/Manager2.h"
#include "chr/ControlMagic.h"

extern "C" {
float fn_80076FF8(atn::GraphicsDevice* device);  // screen width / height, corrected for 4:3 and 16:9
const atn::XSCameraAnimation* fn_805BDCC0(const atn::XscaData* data, unsigned int index);
}

// The next two are inlined where the camera collides; the names are descriptive.
static inline bool HasCeiling() {
    return GameTask::instance_ && GameTask::instance_->GetCurrentMap() && GameTask::instance_->GetCurrentMap()->mUnk0EC;
}

static inline float GetBirdViewHeight() {
    if (GameTask::instance_ && GameTask::instance_->GetCurrentMap()) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        if (map->mId == 3) {
            return 10.0f;
        }
        if (map->mId == 17 && map->mSubId == 2) {
            return 8.0f;
        }
    }
    return 30.0f;
}

// Center of the sphere that moves with the bird view, inlined in 0x80390A88. The name is descriptive.
static inline atn::Vector3 GetBirdViewCenter(const atn::Vector3& position) {
    float radius = Config::instance_->mUnk08C;
    atn::Vector3 center = position;
    center.y += radius;
    if (!HasCeiling()) {
        center.y += GetBirdViewHeight();
    }
    return center;
}

// The stick has left the direction that it had in the last three frames. Inlined in 0x8037F9AC, the name is descriptive.
static inline bool HasTurned(const atn::Vector2& stick, const atn::Vector2* history) {
    bool result = false;
    for (int i = 0; i < 3; i++) {
        if (!(stick.Dot(history[i]) > 0.0f)) {
            result = true;
            break;
        }
    }
    return result;
}

// Inlined in 0x8037F9AC, the name is descriptive.
static inline int Clamp(int value, int min, int max) {
    int result = value;
    if (value < min) {
        result = min;
    }
    if (value > max) {
        result = max;
    }
    return result;
}

// Weight of the uniform cubic B-spline. Inlined in 0x8037F9AC, the name is descriptive.
static inline float GetSplineWeight(float t) {
    if (t < 0.0f) {
        t = -t;
    }
    if (t < 1.0f) {
        return (3.0f * t * t * t - 6.0f * t * t + 4.0f) / 6.0f;
    }
    if (t < 2.0f) {
        float rest = t - 2.0f;
        return -rest * rest * rest / 6.0f;
    }
    return 0.0f;
}

// Both are inlined in 0x80390A88, the names are descriptive.
static inline bool HasTacViewUnk15AC() {
    return lbl_8087F9F8 && lbl_8087F9F8->mUnk15AC;
}

static inline bool HasUnk15AC() {
    return HasTacViewUnk15AC() && !lbl_8087F9F8->mUnk15AC->IsUnk48();
}

// Attribute of the floor below a position, inlined in 0x80387DE4. The name is descriptive.
static inline int GetFloor(const atn::Vector3& position) {
    int floor = -1;
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 5.0f;
    end.y -= 5.0f;
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x8000000, 0, 0)) {
        if (entry.mTransform) {
            floor = entry.mTransform->mField00;
        }
    } else if (lbl_8087EE98->fn_8004D388(&entry, position, atn::Vector3(0.0f, 0.0f, 0.0f), 20.0f, 0x8000000, 0, 0)) {
        if (entry.mTransform) {
            floor = entry.mTransform->mField00;
        }
    }
    return floor;
}

// 0x8037D8B8
GameCamera::GameCamera()
    : mCamera(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0),
      mUnk1F4(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0), mDrawDebugInfo(0), mUnk7F4(0), mMode(0),
      mUnk804(0), mUnk808(0), mTarget(0), mUnk838(0), mUnk83C(0), mUnk840(0.0f, 0.0f, 0.0f),
      mUnk84C(0.0f, 0.0f, 0.0f), mUnk858(0), mUnk880(0), mUnk884(0.0f, 0.0f, 0.0f), mUnk890(0.0f, 0.0f, 0.0f),
      mUnk89C(0), mUnk8A0(3.1415927f), mUnk8A4(0.0f, 0.0f, 0.0f), mUnk8B0(0.0f, 0.0f, 0.0f),
      mUnk8BC(0.0f, 0.0f, 0.0f), mUnk8C8(0.0f), mUnk8CC(0), mUnk8D0(-1), mUnk8D4(0),
      mBirdViewLockOnSpeed(0.03f), mBirdViewLockOnLength(16.0f), mUnk8E0(1), mUnk8E4(0), mUnk8E8(0), mUnk8EC(0),
      mUnk8F0(0), mUnk8F4(0), mUnk8F8(0.0f), mUnk8FC(1.0f), mUnk958(0.0f), mUnk95C(1.0f), mUnk96C(0.0f), mUnk970(0.0f),
      mUnk974(0.0f), mUnk984(0), mUnk988(0.0f), mInterpSpeed(0.25f), mInterpFrame(10), mCollisionMode(1),
      mPadDisableAngle(atn::math::DegreeToRadian(40.0f)), mPadDisableFrame(15), mUnkA0C(0.0f), mUnkA10(0.0f), mUnkA14(0.0f), mUnkA18(0.0f),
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

// 0x8037DD00
void GameCamera::fn_8037DD00() {
    mDefaultParam.mLength = 32.0f;
    mDefaultParam.mAngleOfView = atn::math::DegreeToRadian(65.0f);
    mDefaultParam.mPitch = atn::math::DegreeToRadian(5.0f);
    mDefaultParam.mOffsetX = 5.0f;
    mDefaultParam.mOffsetY = 16.0f;
    mDefaultParam.mOffsetZ = 0.0f;
    mDefaultParam.mCrouchOffset = 0.0f;
    mDefaultParam.mMoveSpeed = 0.4f;
    mDefaultParam.mPitchSpeed = 0.3f;
    mDefaultParam.mZoomSpeed = 0.1f;
    mDefaultParam.mRollSpeed = 0.3f;
    mDefaultParam.mAutoRollSpeed = 0.03f;
    mDefaultParam.mAutoLockOnSpeed = 0.04f;
    mDefaultParam.mUnk38 = 1;

    mControlParam.mLength = 50.0f;
    mControlParam.mAngleOfView = atn::math::DegreeToRadian(60.0f);
    mControlParam.mPitch = 0.0f;
    mControlParam.mOffsetX = 0.0f;
    mControlParam.mOffsetY = 15.0f;
    mControlParam.mOffsetZ = 0.0f;
    mControlParam.mCrouchOffset = 0.0f;
    mControlParam.mMoveSpeed = 0.05f;
    mControlParam.mPitchSpeed = 0.0f;
    mControlParam.mZoomSpeed = 0.1f;
    mControlParam.mRollSpeed = 0.0f;
    mControlParam.mAutoRollSpeed = 0.0f;
    mControlParam.mAutoLockOnSpeed = 0.0f;
    mControlParam.mUnk38 = 0;

    mHideParam.mLength = 15.0f;
    mHideParam.mAngleOfView = atn::math::DegreeToRadian(45.0f);
    mHideParam.mPitch = 0.0f;
    mHideParam.mOffsetX = 5.0f;
    mHideParam.mOffsetY = 15.0f;
    mHideParam.mOffsetZ = 0.0f;
    mHideParam.mCrouchOffset = 5.0f;
    mHideParam.mMoveSpeed = 0.4f;
    mHideParam.mPitchSpeed = 0.3f;
    mHideParam.mZoomSpeed = 0.1f;
    mHideParam.mRollSpeed = 0.3f;
    mHideParam.mAutoRollSpeed = 0.01f;
    mHideParam.mAutoLockOnSpeed = 0.0f;
    mHideParam.mUnk38 = 1;

    mShootParam.mLength = 50.0f;
    mShootParam.mAngleOfView = atn::math::DegreeToRadian(45.0f);
    mShootParam.mPitch = 0.0f;
    mShootParam.mOffsetX = 4.0f;
    mShootParam.mOffsetY = 6.5f;
    mShootParam.mOffsetZ = -6.0f;
    mShootParam.mCrouchOffset = 0.0f;
    mShootParam.mMoveSpeed = 0.05f;
    mShootParam.mPitchSpeed = 0.0f;
    mShootParam.mZoomSpeed = 0.1f;
    mShootParam.mRollSpeed = 0.0f;
    mShootParam.mAutoRollSpeed = 0.01f;
    mShootParam.mAutoLockOnSpeed = 0.0f;
    mShootParam.mUnk38 = 1;

    mCrouchParam.mLength = 50.0f;
    mCrouchParam.mAngleOfView = atn::math::DegreeToRadian(45.0f);
    mCrouchParam.mPitch = 0.0f;
    mCrouchParam.mOffsetX = 4.0f;
    mCrouchParam.mOffsetY = 18.0f;
    mCrouchParam.mOffsetZ = -10.0f;
    mCrouchParam.mCrouchOffset = 7.0f;
    mCrouchParam.mMoveSpeed = 0.05f;
    mCrouchParam.mPitchSpeed = 0.0f;
    mCrouchParam.mZoomSpeed = 0.1f;
    mCrouchParam.mRollSpeed = 0.0f;
    mCrouchParam.mAutoRollSpeed = 0.01f;
    mCrouchParam.mAutoLockOnSpeed = 0.0f;
    mCrouchParam.mUnk38 = 1;

    mChantParam.mLength = 20.0f;
    mChantParam.mAngleOfView = atn::math::DegreeToRadian(50.0f);
    mChantParam.mPitch = 0.0f;
    mChantParam.mOffsetX = 8.0f;
    mChantParam.mOffsetY = 60.0f;
    mChantParam.mOffsetZ = -15.0f;
    mChantParam.mCrouchOffset = 40.0f;
    mChantParam.mMoveSpeed = 0.1f;
    mChantParam.mPitchSpeed = 0.0f;
    mChantParam.mZoomSpeed = 0.0f;
    mChantParam.mRollSpeed = 0.0f;
    mChantParam.mAutoRollSpeed = 0.01f;
    mChantParam.mAutoLockOnSpeed = 0.0f;
    mChantParam.mUnk38 = 1;

    mBirdViewParam.mLength = 120.0f;
    mBirdViewParam.mAngleOfView = atn::math::DegreeToRadian(60.0f);
    mBirdViewParam.mPitch = atn::math::DegreeToRadian(70.0f);
    mBirdViewParam.mOffsetX = 0.0f;
    mBirdViewParam.mOffsetY = 0.0f;
    mBirdViewParam.mOffsetZ = 0.0f;
    mBirdViewParam.mCrouchOffset = 0.0f;
    mBirdViewParam.mMoveSpeed = 0.4f;
    mBirdViewParam.mPitchSpeed = 0.3f;
    mBirdViewParam.mZoomSpeed = 0.1f;
    mBirdViewParam.mRollSpeed = 0.3f;
    mBirdViewParam.mAutoRollSpeed = 0.01f;
    mBirdViewParam.mAutoLockOnSpeed = 0.0f;
    mBirdViewParam.mUnk38 = 0;

    mWallUpParam.mOffsetX = 0.0f;
    mWallUpParam.mOffsetY = 30.0f;
    mWallUpParam.mOffsetZ = 20.0f;
    mWallUpParam.mAngleOfView = atn::math::DegreeToRadian(65.0f);

    mChaseParam.mLength = 38.0f;
    mChaseParam.mAngleOfView = atn::math::DegreeToRadian(65.0f);
    mChaseParam.mPitch = atn::math::DegreeToRadian(20.0f);
    mChaseParam.mOffsetX = 5.0f;
    mChaseParam.mOffsetY = 16.0f;
    mChaseParam.mOffsetZ = 0.0f;
    mChaseParam.mCrouchOffset = 0.0f;
    mChaseParam.mMoveSpeed = 0.4f;
    mChaseParam.mPitchSpeed = 0.3f;
    mChaseParam.mZoomSpeed = 0.1f;
    mChaseParam.mRollSpeed = 0.3f;
    mChaseParam.mAutoRollSpeed = 0.03f;
    mChaseParam.mAutoLockOnSpeed = 0.04f;
    mChaseParam.mUnk38 = 1;

    mChaseRearParam = mChaseParam;
    mChaseRearParam.mOffsetX = 0.0f;
    mChaseRearParam.mAutoRollSpeed = 0.1f;

    mFixParam = mDefaultParam;
    mFixParam.mOffsetX = 0.0f;
    mFixParam.mOffsetY = 30.0f;
    mFixParam.mOffsetZ = 0.0f;
    mFixParam.mCrouchOffset = 16.0f;

    mFixRotYParam = mDefaultParam;
    mFixRotYParam.mRollSpeed = 0.0f;

    mUnk8F4 = 0;
    mUnk8FC = 1.0f;
    mUnk8F8 = 0.0f;
    mUnk424.mState = 0;
}

// 0x8037E12C
void GameCamera::fn_8037E12C(const char* data, unsigned int size, int id, int frame) {
    Param prevParam = mDefaultParam;
    atn::Csv csv(data, size);
    do {
        if (id != atoi(csv.GetNextCell())) {
            continue;
        }

        const char* cell = csv.GetNextCell();
        int type = -1;
        int mode = -1;
        if (strcmp(cell, "gun") == 0) {
            type = -1;
        } else if (strcmp(cell, "sword") == 0) {
            type = 1;
        }
        if (type < 0) {
            continue;
        }

        cell = csv.GetNextCell();
        if (strcmp(cell, "default") == 0) {
            mode = MODE_DEFAULT;
        } else if (strcmp(cell, "hide") == 0) {
            mode = MODE_HIDE;
        } else if (strcmp(cell, "shoot") == 0) {
            mode = MODE_SHOOT;
        } else if (strcmp(cell, "crouch") == 0) {
            mode = MODE_CROUCH;
        } else if (strcmp(cell, "control") == 0) {
            mode = MODE_CONTROL;
        } else if (strcmp(cell, "chant") == 0) {
            mode = MODE_CHANT;
        } else if (strcmp(cell, "birdView") == 0) {
            mode = MODE_BIRD_VIEW;
        } else if (strcmp(cell, "chase") == 0) {
            mode = MODE_CHASE;
        } else if (strcmp(cell, "chaseRear") == 0) {
            mode = MODE_CHASE_REAR;
        } else if (strcmp(cell, "fix") == 0) {
            mode = MODE_FIX;
        } else if (strcmp(cell, "fixRotY") == 0) {
            mode = MODE_FIX_ROT_Y;
        }
        if (mode < 0) {
            continue;
        }

        Param param;
        param.mLength = atn::atof(csv.GetNextCell());
        param.mAngleOfView = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
        param.mPitch = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
        param.mOffsetX = atn::atof(csv.GetNextCell());
        param.mOffsetY = atn::atof(csv.GetNextCell());
        param.mOffsetZ = atn::atof(csv.GetNextCell());
        param.mCrouchOffset = atn::atof(csv.GetNextCell());
        param.mMoveSpeed = atn::atof(csv.GetNextCell());
        param.mPitchSpeed = atn::atof(csv.GetNextCell());
        param.mZoomSpeed = atn::atof(csv.GetNextCell());
        param.mRollSpeed = atn::atof(csv.GetNextCell());
        param.mAutoRollSpeed = atn::atof(csv.GetNextCell());
        param.mAutoLockOnSpeed = atn::atof(csv.GetNextCell());
        param.mUnk38 = mode != MODE_BIRD_VIEW;
        fn_8038EF94(param, mode);

        if (mode == MODE_DEFAULT) {
            Config::PlayerConfig player = Config::instance_->mPlayer;
            player.mLockOnLen = 60.0f + atn::atof(csv.GetNextCell());
            player.mLockOnReleaseLen = 60.0f + atn::atof(csv.GetNextCell());
            Config::instance_->mPlayer = player;
        }
        if (mode == MODE_FIX_ROT_Y) {
            frame = 30;
            if (GameTask::instance_ && !GameTask::instance_->mUnk54EC) {
                frame = 0;
            }
            mUnk424.mState = 0;
        }
        if (mMode != mode) {
            mUnk424.mState = 0;
        }
    } while (csv.NextLine());

    if (frame > 0) {
        mUnk424.Start(1, prevParam, 1.0f / frame);
    }
}

// 0x8037E9E0
void GameCamera::fn_8037E9E0() {
    atn::MindowsFolder* folder = mMindows.CreateFolder("GameCamera");
    fn_8037ECF0("Default", folder, &mDefaultParam);
    fn_8037ECF0("Hide", folder, &mHideParam);
    fn_8037ECF0("Shoot", folder, &mShootParam);
    fn_8037ECF0("Crouch", folder, &mCrouchParam);
    fn_8037ECF0("Control", folder, &mControlParam);
    fn_8037ECF0("Chant", folder, &mChantParam);
    fn_8037ECF0("BirdView", folder, &mBirdViewParam);
    fn_8037ECF0("WallUp", folder, &mWallUpParam);
    fn_8037ECF0("Chase", folder, &mChaseParam);
    fn_8037ECF0("ChaseRear", folder, &mChaseRearParam);
    fn_8037ECF0("Fix", folder, &mFixParam);
    fn_8037ECF0("FixRotY", folder, &mFixRotYParam);
    folder->AddBool("DrawDebugInfo", &mDrawDebugInfo, 0, 0);
    folder->AddRadian("PadDisableAngle", &mPadDisableAngle, 0.0f, 180.0f, 1.0f, 0, 0);
    folder->AddInt("PadDisableFrame", &mPadDisableFrame, 0, 300, 1, 0, 0);
    folder->AddFloat("BirdViewLockOnSpeed", &mBirdViewLockOnSpeed, 0.0f, 100.0f, 0.01f, 0, 0);
    folder->AddFloat("BirdViewLockOnLength", &mBirdViewLockOnLength, 0.0f, 100.0f, 0.01f, 0, 0);
    folder->AddInt("CollisionMode", &mCollisionMode, 0, 2, 1, 0, 0);
    folder->AddInt("InterpFrame", &mInterpFrame, 1, 999, 1, 0, 0);
    folder->AddFloat("InterpSpeed", &mInterpSpeed, 0.0f, 1.0f, 0.001f, 0, 0);

    atn::MindowsFolder* fixProgram = folder->AddFolder("FixProgram");
    fixProgram->AddVector3("Position", &mFixProgramParam.mPosition, -10000.0f, 10000.0f, 1.0f, 0, 0);
    fixProgram->AddVector3("Target", &mFixProgramParam.mTarget, -10000.0f, 10000.0f, 1.0f, 0, 0);
    fixProgram->AddRadian("AngleOfView", &mFixProgramParam.mAngleOfView, -10000.0f, 10000.0f, 1.0f, 0, 0);
    fixProgram->AddBool("PlayerOffset", &mFixProgramParam.mPlayerOffset, 0, 0);
}

// 0x8037ECF0
void GameCamera::fn_8037ECF0(const char* name, atn::MindowsFolder* parent, Param* param) {
    atn::MindowsFolder* folder = parent->AddFolder(name);
    folder->AddFloat("Length", &param->mLength, 1.0f, 10000.0f, 5.0f, 0, 0);
    folder->AddRadian("AngleOfView", &param->mAngleOfView, 0.0f, 90.0f, 5.0f, 0, 0);
    folder->AddRadian("Pitch", &param->mPitch, -90.0f, 90.0f, 5.0f, 0, 0);
    folder->AddFloat("OffsetX", &param->mOffsetX, -1000.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddFloat("OffsetY", &param->mOffsetY, -1000.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddFloat("OffsetZ", &param->mOffsetZ, -1000.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddFloat("CrouchOffset", &param->mCrouchOffset, -1000.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddFloat("MoveSpeed", &param->mMoveSpeed, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("PitchSpeed", &param->mPitchSpeed, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("ZoomSpeed", &param->mZoomSpeed, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("RollSpeed", &param->mRollSpeed, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("AutoRollSpeed", &param->mAutoRollSpeed, 0.0f, 1.0f, 0.001f, 0, 0);
    folder->AddFloat("AutoLockOnSpeed", &param->mAutoLockOnSpeed, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddRadian("OffsetRotY", &param->mOffsetRotY, -180.0f, 180.0f, 1.0f, 0, 0);
}

// 0x8037EF30
void GameCamera::StartRollBack(int immediate, int reset, float speed) {
    StartRollBack(PlayerManager::instance_->GetHead(), immediate, reset, speed);
}

// 0x8037EF48
void GameCamera::StartRollBack(const CharaTask* player, int immediate, int reset, float speed) {
    if (mMode == MODE_DEFAULT || mMode == MODE_CHASE) {
        mUnk7F4 = 1;
        mUnkCA8 = speed;
        if (mUnkCA8 < 0.0f) {
            mUnkCA8 = SetConfig::instance_->mUnk40.mUnk04;
        }

        mUnk7F8 = player->mRotation.y;
        if (player->mUnk12A4_80 || player->mModel.GetMotionNo(0) == 85) {
            mUnk7F8 += (float)M_PI;
        }
        CharaTask* target = player->mUnkFC4 ? player->mUnkFC4 : player->mUnkFC0;
        if (target) {
            atn::Vector3 direction = target->mPosition - player->mPosition;
            if (direction.GetSquareLength() > 0.00001f) {
                direction.fn_800F7FF0();
                atn::DirectionToRotation(direction);
                mUnk7F8 = direction.y;
            }
        }
        mUnk7F8 = atn::NormalizeAngle(mUnk7F8);

        if (reset) {
            mUnkA0C = 0.0f;
            mUnkA10 = 0.0f;
            mUnkA14 = 0.0f;
        }
        if (Config::instance_->mPlayer.mAlwaysBirdview && !reset) {
            mUnk7F4 = 0;
        }

        if (immediate) {
            atn::Vector3 position = mCamera.mPosition;
            atn::Vector3 target = mCamera.mTarget;
            target = player->mPosition;
            target.y += mDefaultParam.mOffsetY;
            mUnk868 = target;
            target.x += mDefaultParam.mOffsetX * cosf((float)M_PI + player->mRotation.y);
            target.z += -mDefaultParam.mOffsetX * sinf((float)M_PI + player->mRotation.y);
            position.Set(0.0f, 0.0f, 1.0f);
            position.fn_80011410(
                atn::EulerMatrix(-mDefaultParam.mPitch, (float)M_PI + player->mRotation.y, 0.0f));
            position *= mDefaultParam.mLength;
            position += target;
            atn::ColliEntry entry;
            if (lbl_8087EE98->fn_8004ED34(&entry, target, position, 0x80000008, 0, 0)) {
                position = entry.mPosition;
            }
            mCamera.SetPosition(position);
            mCamera.SetTarget(target);
            mCamera.SetAngleOfView(mDefaultParam.mAngleOfView);
            mCamera.CalcMatrix();
            fn_80392964();
            Config::instance_->mUnk48C.fn_80124BE4();
        }
        mUnk880 = 0;
    }
}

// 0x8037F690
void GameCamera::fn_8037F690(const atn::Vector3& position) {
    mUnk838 = 1;
    mUnk83C = 0;
    mUnk840 = position;
    mUnk84C = mCamera.GetTarget();
    mUnk85C = mCamera.GetAngleOfView();
    mUnk860 = 0;
}

// 0x8037F6D8
void GameCamera::fn_8037F6D8(const atn::Vector3& position) {
    mUnk858 = 1;
    mUnk838 = 1;
    mUnk83C = 0;
    mUnk840 = position;
    mUnk84C = mCamera.GetTarget();
    mUnk85C = mCamera.GetAngleOfView();
    mUnk860 = 0;
}

// 0x8037F724
void GameCamera::fn_8037F724(const atn::Vector3& position) {
    mUnk840 = position;
    mUnk860 = 0;
}

// 0x8037F744
void GameCamera::Update() {
    typedef void (GameCamera::*Function)(const CharaTask*);
    static const Function start[MODE_MAX] = {
        &GameCamera::fn_80389A00, &GameCamera::fn_8038A200, &GameCamera::fn_8038A5F0, &GameCamera::fn_8038B148,
        &GameCamera::fn_8038B650, &GameCamera::fn_8038BD78, &GameCamera::fn_8038C070, &GameCamera::fn_8038C5B0,
        &GameCamera::fn_8038A1D8, &GameCamera::fn_8038A1B8, &GameCamera::fn_8038C928, &GameCamera::fn_8038CD94,
        &GameCamera::fn_8038D1C0, &GameCamera::fn_8038D4D4, &GameCamera::fn_8038D854, &GameCamera::fn_8038DBE4,
        &GameCamera::fn_80389A00, &GameCamera::fn_80389A00, &GameCamera::fn_8038DDE0, &GameCamera::fn_8038DDE0,
        &GameCamera::fn_8038DF5C,
    };
    static const Function update[MODE_MAX] = {
        &GameCamera::fn_8037F9AC, &GameCamera::fn_803830A8, &GameCamera::fn_8038378C, &GameCamera::fn_80384188,
        &GameCamera::fn_80385B48, &GameCamera::fn_80387548, &GameCamera::fn_80387910, &GameCamera::fn_803884B8,
        &GameCamera::fn_8037F9AC, &GameCamera::fn_80382A1C, &GameCamera::fn_80388A88, &GameCamera::fn_80388C44,
        &GameCamera::fn_80389060, &GameCamera::fn_80389210, &GameCamera::fn_803893A0, &GameCamera::fn_8038952C,
        &GameCamera::fn_8037F9AC, &GameCamera::fn_8037F9AC, &GameCamera::fn_80389678, &GameCamera::fn_80389678,
        &GameCamera::fn_803897EC,
    };

    const CharaTask* player = PlayerManager::instance_->GetHead();
    mCamera.SetNearClip(atn::RenderConfig::instance_->mCameraNearClip);
    mCamera.SetFarClip(atn::RenderConfig::instance_->mCameraFarClip);
    if (mPrevMode != mMode) {
        (this->*start[mMode])(player);
    } else {
        (this->*update[mMode])(player);
    }

    if (mShake.mUnk00 < mShake.mFrame) {
        mShake.mUnk00++;
    }
    if (mAttention.mEnable) {
        mAttention.mTime = MIN(mAttention.mTime + 1, mAttention.mDuration);
    } else {
        mAttention.mTime = MAX(mAttention.mTime - 2, 0);
    }
}

// 0x8037F830
void GameCamera::Param::Lerp(const Param& a, const Param& b, float rate) {
    mLength = atn::Lerp(a.mLength, b.mLength, rate);
    mAngleOfView = atn::Lerp(a.mAngleOfView, b.mAngleOfView, rate);
    mPitch = atn::Lerp(a.mPitch, b.mPitch, rate);
    mOffsetX = atn::Lerp(a.mOffsetX, b.mOffsetX, rate);
    mOffsetY = atn::Lerp(a.mOffsetY, b.mOffsetY, rate);
    mOffsetZ = atn::Lerp(a.mOffsetZ, b.mOffsetZ, rate);
    mCrouchOffset = atn::Lerp(a.mCrouchOffset, b.mCrouchOffset, rate);
    mMoveSpeed = atn::Lerp(a.mMoveSpeed, b.mMoveSpeed, rate);
    mPitchSpeed = atn::Lerp(a.mPitchSpeed, b.mPitchSpeed, rate);
    mZoomSpeed = atn::Lerp(a.mZoomSpeed, b.mZoomSpeed, rate);
    mRollSpeed = atn::Lerp(a.mRollSpeed, b.mRollSpeed, rate);
    mAutoRollSpeed = atn::Lerp(a.mAutoRollSpeed, b.mAutoRollSpeed, rate);
    mAutoLockOnSpeed = atn::Lerp(a.mAutoLockOnSpeed, b.mAutoLockOnSpeed, rate);
    mUnk38 = a.mUnk38;
    mOffsetRotY = atn::Lerp(a.mOffsetRotY, b.mOffsetRotY, rate);
}

// 0x8037F9AC
void GameCamera::fn_8037F9AC(const CharaTask* player) {
    if (Config::instance_->mPlayer.mAlwaysBirdview) {
        fn_80387DE4(player);
        return;
    }

    const Param* param = &mDefaultParam;
    if (mMode == MODE_CHASE) {
        param = &mChaseParam;
    }
    if (mUnk424.mState) {
        mUnk424.Update();
        mUnk3E8.Lerp(*param, mUnk424.mParam, mUnk424.mRate);
        param = &mUnk3E8;
        if (mUnk424.mRate < mUnk424.mStep) {
            mUnk424.mState = 0;
        }
    }
    if (mUnk46C.mState) {
        mUnk46C.Update();
        mUnk3E8.Lerp(mUnk46C.mParam, *param, mUnk46C.mRate);
        param = &mUnk3E8;
    }

    atn::Vector3 oldPosition = mCamera.GetPosition();
    atn::Vector3 position = oldPosition;
    for (int i = 0; i < 8; i++) {
        if (0.0f == mUnk98C[i].x) {
            mUnk98C[i] = oldPosition;
        }
    }
    for (int i = 7; i > 0; i--) {
        mUnk98C[i] = mUnk98C[i - 1];
    }
    if (mUnk880 > 0) {
        position = mUnk978;
    }
    atn::Vector3 target = mUnk868;
    atn::Vector3 center;
    atn::Vector3 direction = target - position;
    float length = direction.fn_8000D3A4();
    float angle = mCamera.GetAngleOfView();
    if (length > 0.0001f) {
        direction.fn_800F7FF0();
    } else {
        position.z += 1.0f;
        direction.Set(0.0f, 0.0f, -1.0f);
    }
    atn::Vector3 rotation = atn::fn_80011034(-direction);
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    angle += (param->mAngleOfView - angle) * param->mZoomSpeed;

    const atn::Vector3& playerPosition = player->fn_80178088();
    atn::Vector3 playerRotation = player->GetDirection();
    target = playerPosition;
    target.y += param->mOffsetY;
    center = target;
    mUnk868 = target;
    if (player->mUnk12A4_80 || player->mModel.GetMotionNo(0) == 85) {
        playerRotation.y += (float)M_PI;
    }
    if (mUnk8EC) {
        rotation.y += (float)M_PI;
    }

    atn::Vector3 newRotation(-(param->mPitch + mUnkA0C), rotation.y, 0.0f);
    atn::Vector3 offset(0.0f, 0.0f, param->mLength);
    offset.fn_80011410(atn::EulerMatrix(newRotation));
    atn::Vector3 newPosition;
    newPosition = offset + target;

    float moveX = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    float moveY = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    if (atn::fn_80011220(moveX) > 0.2f || atn::fn_80011220(moveY) > 0.2f) {
        mUnk984++;
        if (mUnk984 >= 40) {
            mUnk984 = 40;
        }
    } else {
        mUnk984--;
        if (mUnk984 <= 0) {
            mUnk984 = 0;
        }
    }

    // Turns behind the player.
    const CharaTask* lockTarget = player->mUnkFC4 ? player->mUnkFC4 : player->mUnkFC0;
    if (lockTarget || mTarget) {
        const CharaTask* lookAt = mTarget ? mTarget : lockTarget;
        atn::Vector3 lockDirection = lookAt->mPosition - player->mPosition;
        lockDirection.y = 0.0f;
        float distance = lockDirection.fn_8000D3A4();
        if (distance > 0.001f && atn::fn_80011220(0.5f * param->mOffsetX / distance) < 1.0f) {
            lockDirection.fn_800F7FF0();
            atn::DirectionToRotation(lockDirection);
            float side = 4.0f * (float)asin(0.5f * param->mOffsetX / distance);
            lockDirection.y += MIN(atn::math::DegreeToRadian(15.0f), MAX(-atn::math::DegreeToRadian(15.0f), side));
            float turn =
                -atn::NormalizeAngle(newRotation.y - atn::NormalizeAngle((float)M_PI + lockDirection.y));
            atn::Vector3 newOffset = position - target;
            newOffset.fn_80011410(atn::RotMatrix('y', -newRotation.y));
            float speed = mUnk7F4 ? param->mRollSpeed : param->mAutoLockOnSpeed;
            if (mTarget) {
                speed *= 1.5f;
            }
            float frames = SetConfig::instance_->mUnk40.mUnk14 / 10.0f;
            mUnkCA4 += 1.0f / frames;
            if (mUnkCA4 > (float)M_PI) {
                mUnkCA4 = (float)M_PI;
            }
            if (atn::fn_80011220(turn) > mUnkCA4) {
                if (turn >= 0.0f) {
                turn = mUnkCA4;
            } else {
                turn = -mUnkCA4;
            }
            }
            mUnk96C = turn * speed;
            mUnk970 = 0.0f;
            newRotation.y += mUnk96C;
            newOffset.fn_80011410(atn::RotMatrix('y', newRotation.y));
            newPosition = newOffset + target;
            if (mUnk7F4 && atn::fn_80011220(turn) < 0.2f) {
                mUnk7F4 = 0;
            }
        }
    } else if (mUnk7F4) {
        float turn = -atn::NormalizeAngle(newRotation.y - atn::NormalizeAngle((float)M_PI + mUnk7F8));
        atn::Vector3 newOffset = newPosition - target;
        newOffset.fn_80011410(atn::RotMatrix('y', -newRotation.y));
        float frames = SetConfig::instance_->mUnk40.mUnk14 / 10.0f;
        mUnkCA4 += 1.0f / frames;
        if (mUnkCA4 > (float)M_PI) {
            mUnkCA4 = (float)M_PI;
        }
        if (atn::fn_80011220(turn) > mUnkCA4) {
            if (turn >= 0.0f) {
                turn = mUnkCA4;
            } else {
                turn = -mUnkCA4;
            }
        }
        mUnk96C = mUnkCA8 * (turn * param->mRollSpeed);
        mUnk970 = 0.0f;
        newRotation.y += mUnk96C;
        newOffset.fn_80011410(atn::RotMatrix('y', newRotation.y));
        newPosition = newOffset + target;
        if (atn::fn_80011220(turn) < 0.05f) {
            mUnk7F4 = 0;
            mUnkCA4 = 0.0f;
        }
    } else if (player->GetUnk12A7_20() || player->GetUnk12A7_10()) {
        float turn = -atn::NormalizeAngle(newRotation.y - atn::NormalizeAngle((float)M_PI + playerRotation.y));
        atn::Vector3 newOffset = newPosition - target;
        newOffset.fn_80011410(atn::RotMatrix('y', -newRotation.y));
        float frames = SetConfig::instance_->mUnk40.mUnk14 / 10.0f;
        mUnkCA4 += 1.0f / frames;
        if (mUnkCA4 > (float)M_PI) {
            mUnkCA4 = (float)M_PI;
        }
        if (atn::fn_80011220(turn) > mUnkCA4) {
            if (turn >= 0.0f) {
                turn = mUnkCA4;
            } else {
                turn = -mUnkCA4;
            }
        }
        mUnk96C = turn * param->mAutoLockOnSpeed;
        mUnk970 = 0.0f;
        newRotation.y += mUnk96C;
        newRotation.y += turn * param->mAutoLockOnSpeed;
        newOffset.fn_80011410(atn::RotMatrix('y', newRotation.y));
        newPosition = newOffset + target;
    } else {
        float maxSpeed = 0.0375f;
        float unit = atn::math::DegreeToRadian(1.0f);
        float step = 0.1f;
        float playerSpeed = player->mUnk570;
        mUnk988 += 0.2f * (playerSpeed - mUnk988);
        float speedRate = mUnk988 - 0.5f;
        speedRate *= 1.0f / 0.6f;
        maxSpeed *= 0.5f * MAX(0.0f, MIN(1.0f, speedRate)) + 0.65f;
        if (playerSpeed < 0.2f) {
            maxSpeed = 0.0f;
        }
        float turn = -atn::NormalizeAngle(newRotation.y - atn::NormalizeAngle((float)M_PI + playerRotation.y));
        float dead = 1.0f;
        dead = 1.0f - dead;  // always 0, the subtraction is in 0x80380B78
        float range = 30.0f;
        if (mUnk984 >= 0 && mUnk984 <= 20) {
            maxSpeed *= 0.25f;
        }
        if (SetConfig::instance_) {
            maxSpeed *= SetConfig::instance_->mUnk40.mUnk08;
        }

        // Waits until the stick has kept its direction for a while.
        float x = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
        if (atn::fn_80011220(x) <= 0.2f) {
            x = 0.0f;
        }
        float y = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
        if (atn::fn_80011220(y) <= 0.2f) {
            y = 0.0f;
        }
        atn::Vector2 stick(x, y);
        stick.Normalize();
        if (!HasTurned(stick, mUnkC88)) {
            mUnkCA0 += 1.0f / SetConfig::instance_->mUnk40.mUnk14;
        } else {
            mUnkCA0 = 0.0f;
        }
        if (mUnkCA0 >= 1.0f) {
            mUnkCA0 = 1.0f;
        }
        maxSpeed *= mUnkCA0;
        for (int i = 2; i > 0; i--) {
            mUnkC88[i] = mUnkC88[i - 1];
        }
        mUnkC88[0] = stick;

        if (atn::fn_80011220(turn) < atn::math::DegreeToRadian(range * dead)) {
            turn = 0.0f;
        }
        if (atn::fn_80011220(turn) > atn::math::DegreeToRadian(180.0f - range)) {
            turn = 0.0f;
        }
        if (atn::fn_80011220(turn) > atn::fn_80011220(mUnk974)) {
            mUnk974 += 0.2f * (turn - mUnk974);
        } else {
            mUnk974 += 0.4f * (turn - mUnk974);
        }
        maxSpeed *= mUnk974;
        if (atn::fn_80011220(mUnk96C) < atn::fn_80011220(maxSpeed)) {
            if (maxSpeed >= 0.0f) {
                mUnk970 += step;
                if (mUnk970 > 1.0f) {
                    mUnk970 = 1.0f;
                }
                mUnk96C += mUnk970 * unit;
                if (mUnk96C > maxSpeed) {
                    mUnk96C = maxSpeed;
                    mUnk970 = 0.0f;
                }
            } else {
                mUnk970 -= step;
                if (mUnk970 < -1.0f) {
                    mUnk970 = -1.0f;
                }
                mUnk96C += mUnk970 * unit;
                if (mUnk96C < maxSpeed) {
                    mUnk96C = maxSpeed;
                    mUnk970 = 0.0f;
                }
            }
        } else {
            if (maxSpeed >= 0.0f) {
                mUnk970 -= step;
                if (mUnk970 < -1.0f) {
                    mUnk970 = -1.0f;
                }
                mUnk96C += mUnk970 * unit;
                if (mUnk96C < maxSpeed) {
                    mUnk96C = maxSpeed;
                    mUnk970 = 0.0f;
                }
            } else {
                mUnk970 += step;
                if (mUnk970 > 1.0f) {
                    mUnk970 = 1.0f;
                }
                mUnk96C += mUnk970 * unit;
                if (mUnk96C > maxSpeed) {
                    mUnk96C = maxSpeed;
                    mUnk970 = 0.0f;
                }
            }
        }
        if (mUnk96C > atn::math::DegreeToRadian(4.5f)) {
            mUnk96C = atn::math::DegreeToRadian(4.5f);
        }
        if (mUnk96C < -atn::math::DegreeToRadian(4.5f)) {
            mUnk96C = -atn::math::DegreeToRadian(4.5f);
        }
        atn::Vector3 newOffset = newPosition - target;
        newOffset.fn_80011410(atn::RotMatrix('y', -newRotation.y));
        newRotation.y += mUnk96C;
        newOffset.fn_80011410(atn::RotMatrix('y', newRotation.y));
        newPosition = newOffset + target;
    }
    if (0.0f != param->mOffsetRotY) {
        atn::Vector3 newOffset = newPosition - target;
        newOffset.fn_80011410(atn::RotMatrix('y', -newRotation.y));
        newRotation.y += param->mOffsetRotY;
        newOffset.fn_80011410(atn::RotMatrix('y', newRotation.y));
        newPosition = newOffset + target;
    }

    // The player turns the camera.
    float x = 0.0f;
    float y = 0.0f;
    if (atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0)) {
        x = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_2, 0);
        y = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_3, 0);
    }
    if (lbl_8087F610 && player->GetActionMode() == 2 && player->fn_8015EB2C()) {
        x += atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
        y += atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    }
    if (atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
        x -= 0.9f;
    } else if (atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
        x += 0.9f;
    }
    const SetConfig::Unk40& config = SetConfig::instance_->mUnk40;
    if (config.IsFlag(2)) {
        x *= -1.0f;
    }
    if (config.IsFlag(1)) {
        y *= -1.0f;
    }
    float strength = atn::fn_80011220(x);
    if (strength > 0.2f) {
        float sign = x > 0.0f ? 1.0f : -1.0f;
        float value = sign * ((strength - 0.2f) / 0.8f);
        mUnkA14 += -value * atn::math::DegreeToRadian(1.0f);
        mUnkA14 = MAX(-atn::math::DegreeToRadian(5.0f), MIN(atn::math::DegreeToRadian(5.0f), mUnkA14));
        mUnkA14 *= atn::fn_80011220(value);
    } else {
        mUnkA14 *= 0.7f;
        if (atn::fn_80011220(mUnkA14) < atn::math::DegreeToRadian(0.01f)) {
            mUnkA14 = 0.0f;
        }
    }
    if (0.0f != mUnkA14) {
        atn::Vector3 newOffset = newPosition - target;
        newOffset.fn_80011410(atn::RotMatrix('y', -newRotation.y));
        newRotation.y += mUnkA14;
        newOffset.fn_80011410(atn::RotMatrix('y', newRotation.y));
        newPosition = newOffset + target;
    }
    strength = atn::fn_80011220(y);
    if (strength > 0.2f) {
        float sign = y > 0.0f ? 1.0f : -1.0f;
        float value = sign * ((strength - 0.2f) / 0.8f);
        mUnkA10 += -value * atn::math::DegreeToRadian(0.8f);
        mUnkA10 = MAX(-atn::math::DegreeToRadian(4.0f), MIN(atn::math::DegreeToRadian(4.0f), mUnkA10));
        mUnkA10 *= atn::fn_80011220(value);
    } else {
        mUnkA10 *= 0.6f;
        if (atn::fn_80011220(mUnkA10) < atn::math::DegreeToRadian(0.01f)) {
            mUnkA10 = 0.0f;
        }
    }
    mUnkA0C += mUnkA10;
    float pitch = param->mPitch + mUnkA0C;
    pitch = MAX(-atn::math::DegreeToRadian(25.0f), MIN(atn::math::DegreeToRadian(45.0f), pitch));
    if (player->mUnk12A7_08 || (player->mUnk54C & 0x200000) == 0x200000) {
        if (pitch < atn::math::DegreeToRadian(5.0f)) {
            pitch = MIN(atn::math::DegreeToRadian(5.0f), pitch + atn::math::DegreeToRadian(5.0f));
        }
    }
    mUnkA0C = pitch - param->mPitch;

    // Walls between the target and the new position.
    offset = target - newPosition;
    if (offset.fn_8000D3A4() > 0.00001f) {
        offset.fn_800F7FF0();
    } else {
        newPosition.z += 1.0f;
        offset.Set(0.0f, 0.0f, -1.0f);
    }
    atn::ColliEntry entry;
    if (mCollisionMode >= 1 && !player->mUnk12A7_20) {
        atn::ColliEntry wallEntry;
        if (lbl_8087EE98->fn_8004ED34(&entry, target, newPosition, 0x80000008, 0, 0) && !mUnk8F0) {
            if (!lbl_8087EE98->fn_8004ED34(&wallEntry, position, entry.mPosition, 0x80000008, 0, 0)) {
                newPosition = entry.mPosition;
                atn::Vector3 move = target - newPosition;
                if (move.GetSquareLength() > 0.01f) {
                    newPosition += move.GetNormalize() * 0.1f;
                }
                offset = target - newPosition;
                length = offset.fn_8000D3A4();
                offset.fn_800F7FF0();
            }
        }
    } else if (lbl_8087EE98->fn_8004ED34(&entry, target, newPosition, 0x80000008, 0, 0) && !mUnk8F0) {
        newPosition = entry.mPosition;
        atn::Vector3 move = target - newPosition;
        if (move.GetSquareLength() > 0.01f) {
            newPosition += move.GetNormalize() * 0.1f;
        }
    }

    offset = target - newPosition;
    newRotation = atn::fn_80011034(-offset);
    float newPitch = -(param->mPitch + mUnkA0C);
    float pitchMove = newPitch - rotation.x;
    pitchMove *= param->mPitchSpeed;
    rotation.x += pitchMove;
    rotation.y = newRotation.y;
    rotation.z = newRotation.z;
    direction = atn::Vector3(0.0f, 0.0f, param->mLength);
    direction.fn_80011410(atn::EulerMatrix(rotation));
    position = direction + target;

    // The camera moves with a special attack.
    if (player->mCtrlMode == 6 && player->mUnk560 == 0x4B) {
        atn::Vector3 move = mUnk960;
        move.fn_80011410(atn::RotMatrix('y', mUnk958 * atn::math::DegreeToRadian(150.0f)));
        move += move * (0.5f * mUnk958);
        move.y += -3.0f * mUnk958;
        position = target + move * mUnk95C;
    }
    mUnk978 = position;

    if (mCollisionMode >= 1 && !player->mUnk12A7_20) {
        // Moves a sphere from the target to the camera in eight steps.
        float stepLength = (center - position).fn_8000D3A4() / 8.0f;
        atn::Vector3 spherePosition = center;
        atn::Vector3 move;
        int hitCount = 0;
        for (int i = 1; i <= 8; i++) {
            atn::Vector3 rest = position - spherePosition;
            if (atn::fn_80011220(rest.GetSquareLength()) < FLT_EPSILON) {
                rest.Set(0.0f, 0.0f, 0.1f);
            }
            move = rest.GetNormalize() * stepLength;
            if (lbl_8087EE98->fn_8004D388(&entry, spherePosition, move, 3.5f, 0x80000008, 0, 0)) {
                hitCount++;
                spherePosition.x = entry.mPosition.x;
                spherePosition.y = (spherePosition.y + entry.mPosition.y) / 2.0f;
                spherePosition.z = entry.mPosition.z;
            } else {
                spherePosition = entry.mPosition;
            }
        }
        position = spherePosition;
        if (mCollisionMode == 2) {
            mUnk98C[0] = position;
            float smoothX = 0.0f;
            float smoothY = 0.0f;
            float smoothZ = 0.0f;
            for (int i = -2; i < 10; i++) {
                int index = Clamp(i, 0, 7);
                float weight = GetSplineWeight(1.0f - i);
                smoothX += weight * mUnk98C[index].x;
                smoothY += weight * mUnk98C[index].y;
                smoothZ += weight * mUnk98C[index].z;
            }
            position.x = smoothX;
            position.y = smoothY;
            position.z = smoothZ;
        } else if (hitCount > 0) {
            mUnk880 = mInterpFrame;
            if ((position - oldPosition).GetSquareLength() > 0.00001f) {
                position = atn::Lerp(oldPosition, position, mInterpSpeed);
            }
        } else if (mUnk880 > 0) {
            mUnk880--;
            if ((position - oldPosition).GetSquareLength() > 0.00001f) {
                position = atn::Lerp(oldPosition, position, 1.0f - (float)mUnk880 / (float)mInterpFrame);
            }
        }
        offset = target - position;
        newRotation = atn::fn_80011034(-offset);
        rotation.y = newRotation.y;
        rotation.z = newRotation.z;
    } else if (lbl_8087EE98->fn_8004ED34(&entry, target, position, 0x80000008, 0, 0) && !mUnk8F0) {
        atn::Vector3 hitOffset = target - entry.mPosition;
        if (hitOffset.GetSquareLength() > 0.0001f) {
            position = entry.mPosition;
            position += (target - position).GetNormalize() * 0.1f;
            mUnk880 = mInterpFrame;
            if ((position - oldPosition).GetSquareLength() > 0.00001f) {
                position = atn::Lerp(oldPosition, position, mInterpSpeed);
            }
        }
        if (lbl_8087EE98->fn_8004D388(&entry, position, lbl_807C7030, 3.0f, 0x80000008, 0, 0)) {
            position = entry.mPosition;
        }
    } else if (mUnk880 > 0) {
        mUnk880--;
        if ((position - oldPosition).GetSquareLength() > 0.00001f) {
            position = atn::Lerp(oldPosition, position, 1.0f - (float)mUnk880 / (float)mInterpFrame);
        }
    }

    length = (target - position).fn_8000D3A4();
    float sideRate = length / param->mLength;
    sideRate = MIN(sideRate, 1.0f);
    float side = cosf(rotation.y);
    target.x += side * (param->mOffsetX * sideRate);
    sideRate = length / param->mLength;
    sideRate = MIN(sideRate, 1.0f);
    side = sinf(rotation.y);
    target.z += side * (-param->mOffsetX * sideRate);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.SetUpVector(up);
    mCamera.CalcMatrix();
    fn_80392964();
    mUnk8EC = 0;
}

// 0x80382A1C
void GameCamera::fn_80382A1C(const CharaTask* player) {
    atn::Vector3 position = mCamera.GetPosition();
    atn::Vector3 target = mUnk868;
    atn::Vector3 direction = target - position;
    float length = direction.fn_8000D3A4();
    float angle = mCamera.GetAngleOfView();
    direction.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(-direction);
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    angle += (mChaseRearParam.mAngleOfView - angle) * mChaseRearParam.mZoomSpeed;

    const atn::Vector3& playerPosition = player->fn_80178088();
    atn::Vector3 playerRotation = player->GetDirection();
    target = playerPosition;
    target.y += mChaseRearParam.mOffsetY;
    mUnk868 = target;
    if (mUnk8EC) {
        rotation.y = playerRotation.y;
    }
    float pitch = -mChaseRearParam.mPitch;
    if (TownTask::GetInstance()) {
        atn::Vector3 offset = playerPosition - TownTask::GetInstance()->fn_805B81F4(3, 2);
        offset.y = 0.0f;
        if (playerPosition.y < 30.0f && offset.GetSquareLength() < 350.0f * 350.0f) {
            pitch *= 0.25f;
        }
    }

    // Turns towards the back of the player.
    atn::Vector3 newRotation(pitch, rotation.y, 0.0f);
    atn::Vector3 offset(0.0f, 0.0f, mChaseRearParam.mLength);
    offset.fn_80011410(atn::EulerMatrix(newRotation));
    atn::Vector3 newPosition;
    newPosition = offset + target;
    float turn = -atn::NormalizeAngle(newRotation.y - atn::NormalizeAngle(playerRotation.y));
    atn::Vector3 newOffset = newPosition - target;
    newOffset.fn_80011410(atn::RotMatrixY(-newRotation.y));
    newRotation.y += turn * mChaseRearParam.mAutoRollSpeed;
    newOffset.fn_80011410(atn::RotMatrixY(newRotation.y));
    newPosition = newOffset + target;

    offset = target - newPosition;
    length = offset.fn_8000D3A4();
    offset.fn_800F7FF0();
    atn::ColliEntry entry;
    offset = target - newPosition;
    newRotation = atn::fn_80011034(-offset);
    float pitchMove = pitch - rotation.x;
    rotation.x += pitchMove;
    rotation.y = newRotation.y;
    rotation.z = newRotation.z;
    direction = atn::Vector3(0.0f, 0.0f, mChaseRearParam.mLength);
    direction.fn_80011410(atn::EulerMatrix(rotation));
    position = direction + target;

    if (fn_801404F8()->fn_8004ED34(&entry, target, position, 0x80000008, 0, 0)) {
        atn::Vector3 hitOffset = target - entry.mPosition;
        if (hitOffset.GetSquareLength() > 0.0001f) {
            position = entry.mPosition;
            position += (target - position).GetNormalize() * 0.1f;
            mUnk880 = 10;
            if ((position - mCamera.GetPosition()).GetSquareLength() > 0.00001f && !mUnk8EC) {
                position = atn::Lerp(mCamera.GetPosition(), position, 0.25f);
            }
        }
    } else if (mUnk880 > 0) {
        mUnk880--;
        if ((position - mCamera.GetPosition()).GetSquareLength() > 0.00001f) {
            position = atn::Lerp(mCamera.GetPosition(), position, 1.0f - mUnk880 / 10.0f);
        }
    }
    if (fn_801404F8()->fn_8004D388(&entry, position, lbl_807C7030, 3.0f, 0x80000008, 0, 0)) {
        position = entry.mPosition;
    }

    length = (target - position).fn_8000D3A4();
    target.x += mChaseRearParam.mOffsetX * (length / mChaseRearParam.mLength) * cosf(rotation.y);
    target.z += -mChaseRearParam.mOffsetX * (length / mChaseRearParam.mLength) * sinf(rotation.y);
    if ((target - position).fn_801C3910() < 1.0f) {
        if (offset.fn_8000D3A4() > 0.1f) {
            position -= offset.GetNormalize();
        } else {
            position.z += 1.0f;
        }
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.SetUpVector(up);
    mCamera.CalcMatrix();
    fn_80392964();
    mUnk8EC = 0;
}

// 0x803830A8
void GameCamera::fn_803830A8(const CharaTask* player) {
    if (++mUnk808 < 15) {
        return;
    }
    if (mUnk838) {
        if (mUnk83C < 6) {
            mUnk83C++;
            float rate = mUnk83C / 6.0f;
            mCamera.SetTarget(atn::Lerp(mUnk84C, mUnk840, rate));
            mCamera.SetAngleOfView(atn::Lerp(mUnk85C, 0.5f * mControlParam.mAngleOfView, rate));
        }
    } else {
        atn::Vector3 position = mCamera.GetPosition();
        atn::Vector3 target = mCamera.GetTarget();
        atn::Vector3 up = mCamera.GetUpVector();
        atn::Vector3 direction = mCamera.fn_80383728();
        atn::Vector3 side = direction.CrossProduct(up);
        atn::Vector3 backupDirection = mBackupParam.mTarget - mBackupParam.mPosition;
        backupDirection.fn_800F7FF0();
        if (side.GetSquareLength() < 0.01f) {
            side.Set(0.0f, 0.0f, 1.0f);
        }

        float stick = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
        if (atn::fn_80011220(stick) > 0.2f) {
            float value = (stick - (stick > 0.0f ? 0.2f : -0.2f)) / 0.8f;
            value *= atn::fn_80011220(value);
            atn::Matrix3x4 matrix = atn::RotMatrix(up, -value * mControlParam.mMoveSpeed);
            target = matrix * (target - position) + position;
        }
        stick = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
        if (atn::fn_80011220(stick) > 0.2f) {
            float value = (stick - (stick > 0.0f ? 0.2f : -0.2f)) / 0.8f;
            value *= atn::fn_80011220(value);
            atn::Matrix3x4 matrix = atn::RotMatrix(side, value * mControlParam.mMoveSpeed);
            target = matrix * (target - position) + position;
        }

        // Not further up or down than this.
        direction = target - position;
        direction.fn_800F7FF0();
        if (atn::fn_80011220(direction.y) > 0.9f) {
            position = mCamera.GetPosition();
            target = mCamera.GetTarget();
            direction = mCamera.fn_80383728();
        }

        atn::Vector3 playerPosition = player->mPosition;
        atn::Vector3 playerRotation = player->mRotation;
        atn::Vector3 offset(0.0f, mControlParam.mOffsetY, 0.0f);
        offset.fn_80011410(atn::RotMatrix('y', playerRotation.y));
        playerPosition += offset;
        position = playerPosition;
        target = direction * mControlParam.mLength + position;
        mCamera.SetPosition(position);
        mCamera.SetTarget(target);
    }
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
}

// 0x8038378C
void GameCamera::fn_8038378C(const CharaTask* player) {
    if (Config::instance_->mPlayer.mAlwaysBirdview) {
        fn_80387DE4(player);
        return;
    }

    atn::Vector3 normal = player->mUnkC14.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
    normal.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(normal);
    rotation.x += mHideParam.mPitch;

    // The side offset depends on the place between the two ends of the cover.
    float side = 0.0f;
    unsigned int flags = player->mUnkC44;
    float length = (player->mUnkC20 - player->mUnkC2C).fn_8000D3A4();
    float length0 = (player->mPosition - player->mUnkC20).fn_8000D3A4();
    float length1 = (player->mPosition - player->mUnkC2C).fn_8000D3A4();
    float sideRate = MIN(1.0f, length0 / length);
    if ((flags & 1) == 1) {
        if ((flags & 2) == 2) {
            side = atn::Lerp(-mHideParam.mOffsetX, mHideParam.mOffsetX, sideRate);
        } else {
            side = atn::Lerp(-mHideParam.mOffsetX, 0.0f, sideRate);
        }
    } else if ((flags & 2) == 2) {
        side = atn::Lerp(0.0f, mHideParam.mOffsetX, sideRate);
    }

    float height = mHideParam.mOffsetY;
    if (player->mUnk12A4_40) {
        height -= mHideParam.mCrouchOffset;
    }
    atn::Vector3 target = player->mPosition;
    target.y += height;
    mUnk868 = target;
    target.x += side * cosf(rotation.y);
    target.z += -side * sinf(rotation.y);
    atn::Vector3 position(0.0f, 0.0f, 1.0f);
    position.fn_80011410(atn::EulerMatrix(rotation));
    position *= -mHideParam.mLength;
    position += target;

    atn::Vector3 direction = target - position;
    float height2 = direction.y;
    direction.y = 0.0f;
    float distance = direction.fn_8000D3A4();
    direction.fn_800F7FF0();
    atn::Vector3 front = mCamera.fn_80383728();
    front.y = 0.0f;
    front.fn_800F7FF0();
    direction += front * 3.0f;
    direction.fn_800F7FF0();
    direction *= -distance;
    direction.y = -height2;
    position = target + direction;

    float angle = mHideParam.mAngleOfView;
    fn_8038E23C(player, mHideParam, position, target);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 1);
}

// 0x80383F7C
void GameCamera::fn_80383F7C(float& speed, atn::Vector3& target, const atn::Vector3& center, const atn::Vector3& axis,
                             const Param& param, int slow, float stick, float rate) {
    if (atn::fn_80011220(stick) > 0.2f) {
        float value = (stick - (stick > 0.0f ? 0.2f : -0.2f)) / 0.8f;
        value *= rate;
        value *= slow ? 0.5f : 1.0f;
        value *= param.mMoveSpeed;
        value = 1.2f * value;
        speed += 0.15f * value;
        float limit = atn::fn_80011220(value);
        speed = MIN(limit, MAX(-limit, speed));
        atn::Matrix3x4 matrix = atn::RotMatrix(axis, speed);
        target = matrix * (target - center) + center;
        if (speed > 0.0f) {
            speed = MAX(0.0f, speed - 0.01f * param.mMoveSpeed);
        } else if (speed < 0.0f) {
            speed = MIN(0.0f, speed + 0.01f * param.mMoveSpeed);
        }
    } else {
        speed = 0.0f;
    }
}

// 0x80384188
void GameCamera::fn_80384188(const CharaTask* player) {
    if (++mUnk808 < 0) {
        return;
    }
    if (mUnk858 || player->mCtrlMode == 5) {
        if (mUnk838) {
            mUnk83C++;
            if (mUnk83C > 6) {
                mUnk83C = 6;
            }
            float rate = mUnk83C / 6.0f;
            mCamera.SetTarget(atn::Lerp(mUnk84C, mUnk840, rate));
            mCamera.SetAngleOfView(atn::Lerp(mUnk85C, 0.6f * mShootParam.mAngleOfView, rate));
            mCamera.CalcMatrix();
            fn_80392964(1, 1, 0, 0);
        }
        return;
    }

    int zoom = 0;
    if (Config::instance_->mUnk48C.fn_801240B4(0x24) && !Config::instance_->mUnk48C.fn_801231D0(0x24)) {
        zoom = 1;
    }
    atn::Vector3 position = mCamera.GetPosition();
    atn::Vector3 target = mCamera.GetTarget();
    atn::Vector3 up = mCamera.GetUpVector();
    atn::Vector3 direction = mCamera.fn_80383728();
    atn::Vector3 side = direction.CrossProduct(up);
    atn::Vector3 backupDirection = mBackupParam.mTarget - mBackupParam.mPosition;
    atn::Vector3 aimRotation = atn::fn_80011034(player->mUnkFA4);
    backupDirection.fn_800F7FF0();
    if (side.GetSquareLength() < 0.01f) {
        side.Set(0.0f, 0.0f, 1.0f);
    }

    float x = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    if (atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0)) {
        x += atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_2, 0);
    }
    const SetConfig::Unk40& configX = SetConfig::instance_->mUnk40;
    if ((configX.mUnk10 & 8) == 8) {
        x *= -1.0f;
    }
    if (SetConfig::GetInstance()) {
        x *= 1.0f + 0.3f * (configX.mUnk0C - 1.0f);
    }
    x = MIN(1.0f, MAX(-1.0f, x));
    float y = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    if (atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0)) {
        y += atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_3, 0);
    }
    const SetConfig::Unk40& configY = SetConfig::instance_->mUnk40;
    if ((configY.mUnk10 & 4) == 4) {
        y *= -1.0f;
    }
    if (SetConfig::GetInstance()) {
        y *= 1.0f + 0.3f * (configY.mUnk0C - 1.0f);
    }
    y = MIN(1.0f, MAX(-1.0f, y));
    float rate = x * x + y * y;
    fn_80383F7C(mUnkA18, target, position, -up, mCrouchParam, zoom, x, rate);
    fn_80383F7C(mUnkA1C, target, position, side, mCrouchParam, zoom, y, rate);

    // Turns to the target that the player aims at.
    if (player->mCtrlMode == 6 && player->mUnk560 == 29 && BattleTask::instance_ &&
        Config::instance_->mUnk48C.fn_801231D0(0x24)) {
        mUnk860 = BattleTask::instance_->fn_801002DC(player, position, direction, 1000000.0f,
                                                     0.3f * (float)M_PI, 1);
        if (mUnk860) {
            mUnk840 = (mUnk860->mColliCapsule.GetStart() + mUnk860->mColliCapsule.GetEnd()) * 0.5f;
            mUnk864 = 0.0f;
        }
    }
    if (mUnk860) {
        mUnk864 += 0.1f;
        target = atn::Lerp(target, mUnk840, MIN(1.0f, mUnk864));
        if (mUnk864 > 1.0f) {
            mUnk860 = 0;
        }
    }

    direction = target - position;
    direction.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(direction);
    float limit = atn::math::DegreeToRadian(70.0f);
    if (atn::fn_80011220(rotation.x) > limit) {
        rotation.x = rotation.x > 0.0f ? limit : -limit;
        direction.Set(0.0f, 0.0f, 1.0f);
        direction.fn_80011410(atn::EulerMatrix(rotation));
        target = direction * mCamera.fn_80385B40();
    }

    float offsetX = mUnk874;
    float offsetY = mUnk878;
    atn::Vector3 center = mUnk9F8;
    atn::Vector3 offset(offsetX, offsetY, mShootParam.mOffsetZ);
    float step = -2.0f;
    if (GameTask::instance_ && GameTask::instance_->GetGlobalFlag(0x6A)) {
        step = 2.0f;
    }
    mUnkC1C += step;
    mUnkC1C = MIN(MAX(0.0f, mUnkC1C), 10.0f);
    offset.z += mUnkC1C;
    offset.fn_80011410(atn::EulerMatrix(rotation));
    position = center + offset;
    target = direction * mShootParam.mLength + position;

    // Room beside the character.
    atn::Vector3 start = center;
    start.y += offsetY;
    atn::ColliEntry entry;
    atn::Vector3 sideOffset(offsetX > 0.0f ? 3.0f + offsetX : offsetX - 3.0f, 0.0f, 0.0f);
    sideOffset.fn_80011410(atn::RotMatrix('y', rotation.y));
    atn::Vector3 end = start + sideOffset;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
        float length = MAX(0.01f, (entry.mUnk04 - start).fn_8000D3A4() - 3.0f);
        offset.Set(offsetX > 0.0f ? length : -length, offsetY, (mShootParam.mOffsetZ + mUnkC1C) * atn::fn_80011220(length / offsetX));
        offset.fn_80011410(atn::EulerMatrix(rotation));
        position = center + offset;
        target = direction * mShootParam.mLength + position;
    }

    // Room behind the character.
    atn::Vector3 horizontal(direction.x, 0.0f, direction.z);
    if (horizontal.GetSquareLength() > 0.00001f) {
        horizontal.fn_800F7FF0();
        atn::ColliRay ray;
        ray.mOrigin = position;
        ray.mDirection = horizontal;
        atn::Vector3 nearest;
        atn::fn_80050900(center, ray, &nearest);
        start = nearest;
        end = position;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
            position = entry.mUnk04 + entry.mUnk28;
            target = direction * mShootParam.mLength + position;
        }
        if (lbl_8087EE98->fn_8004D388(&entry, position, lbl_807C7030, 2.0f, 0x80000008, 0, 0)) {
            position = entry.mPosition;
            target = direction * mShootParam.mLength + position;
        }
    }

    start = direction * -(mShootParam.mOffsetZ + mUnkC1C) + position;
    end = position;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
        position = entry.mUnk04 + entry.mUnk28;
        target = direction * mShootParam.mLength + position;
    }
    if (lbl_8087EE98->fn_8004D388(&entry, position, lbl_807C7030, 3.0f, 0x80000008, 0, 0)) {
        position = entry.mPosition;
        target = direction * mShootParam.mLength + position;
    }

    // Keeps the head of the character out of the line of sight.
    if (player->mUnk520 >= 0) {
        atn::Vector3 oldPosition = position;
        atn::ColliSegment segment;
        segment.mStart = position;
        segment.mEnd = target;
        atn::Sphere head;
        head.mCenter = player->mModel.GetNodeMatrix(player->mUnk520)->GetTranslation();
        head.mRadius = 2.1f;
        if (atn::fn_80051B70(segment, head)) {
            atn::Vector3 front = head.mCenter + player->fn_8014052C() * head.mRadius;
            atn::Vector3 move = front - position;
            float length = move.fn_8000D3A4();
            if (length > 0.0001f) {
                move.fn_800F7FF0();
                if (!lbl_8087EE98->fn_8004ED34(0, oldPosition, position, 0x80000008, 0, 0)) {
                    position += direction * length * direction.fn_801A03E8(move);
                    target = direction * mShootParam.mLength + position;
                }
            }
        }
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);

    float angle = mCamera.GetAngleOfView();
    if (zoom) {
        angle -= 0.1f * mShootParam.mAngleOfView;
        if (angle < 0.6f * mShootParam.mAngleOfView) {
            angle = 0.6f * mShootParam.mAngleOfView;
        }
    } else {
        angle += 0.1f * mShootParam.mAngleOfView;
        if (angle > mShootParam.mAngleOfView) {
            angle = mShootParam.mAngleOfView;
        }
    }
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
}

// 0x80385B48
void GameCamera::fn_80385B48(const CharaTask* player) {
    if (++mUnk808 < 0) {
        return;
    }
    if (mUnk858 || player->mCtrlMode == 5) {
        if (mUnk838) {
            mUnk83C++;
            if (mUnk83C > 6) {
                mUnk83C = 6;
            }
            float rate = mUnk83C / 6.0f;
            mCamera.SetTarget(atn::Lerp(mUnk84C, mUnk840, rate));
            mCamera.SetAngleOfView(atn::Lerp(mUnk85C, 0.6f * mCrouchParam.mAngleOfView, rate));
            mCamera.CalcMatrix();
            fn_80392964(1, 1, 0, 0);
        }
        return;
    }

    int zoom = 0;
    if (Config::instance_->mUnk48C.fn_801240B4(0x24) && !Config::instance_->mUnk48C.fn_801231D0(0x24)) {
        zoom = 1;
    }
    atn::Vector3 position = mCamera.GetPosition();
    atn::Vector3 target = mCamera.GetTarget();
    atn::Vector3 up = mCamera.GetUpVector();
    atn::Vector3 direction = mCamera.fn_80383728();
    atn::Vector3 side = direction.CrossProduct(up);
    atn::Vector3 backupDirection = mBackupParam.mTarget - mBackupParam.mPosition;
    backupDirection.fn_800F7FF0();
    if (side.GetSquareLength() < 0.01f) {
        side.Set(0.0f, 0.0f, 1.0f);
    }

    float x = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    if (atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0)) {
        x += atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_2, 0);
    }
    const SetConfig::Unk40& configX = SetConfig::instance_->mUnk40;
    if ((configX.mUnk10 & 8) == 8) {
        x *= -1.0f;
    }
    if (SetConfig::GetInstance()) {
        x *= 1.0f + 0.3f * (configX.mUnk0C - 1.0f);
    }
    x = MIN(1.0f, MAX(-1.0f, x));
    float y = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    if (atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0)) {
        y += atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_3, 0);
    }
    const SetConfig::Unk40& configY = SetConfig::instance_->mUnk40;
    if ((configY.mUnk10 & 4) == 4) {
        y *= -1.0f;
    }
    if (SetConfig::GetInstance()) {
        y *= 1.0f + 0.3f * (configY.mUnk0C - 1.0f);
    }
    y = MIN(1.0f, MAX(-1.0f, y));

    int disabled = 0;
    if (player->mCtrlMode == 6) {
        switch (player->mUnk560) {
            case 30:
                if (player->GetControl() && static_cast<chr::ControlMagic*>(player->GetControl())->IsUnk1D()) {
                    disabled = 1;
                }
                break;
            case 31:
                disabled = 1;
                break;
        }
    }
    if (disabled) {
        y = x = 0.0f;
        zoom = 0;
    }
    float rate = x * x + y * y;
    fn_80383F7C(mUnkA18, target, position, -up, mCrouchParam, zoom, x, rate);
    fn_80383F7C(mUnkA1C, target, position, side, mCrouchParam, zoom, y, rate);

    // Turns to the target that the player aims at.
    if (player->mCtrlMode == 6 && player->mUnk560 == 29 && BattleTask::instance_ &&
        Config::instance_->mUnk48C.fn_801231D0(0x24)) {
        mUnk860 = BattleTask::instance_->fn_801002DC(player, position, direction, 1000000.0f,
                                                     0.3f * (float)M_PI, 1);
        if (mUnk860) {
            mUnk840 = (mUnk860->mColliCapsule.GetStart() + mUnk860->mColliCapsule.GetEnd()) * 0.5f;
            mUnk864 = 0.0f;
        }
    }
    if (mUnk860) {
        mUnk864 += 0.1f;
        target = atn::Lerp(target, mUnk840, MIN(1.0f, mUnk864));
        if (mUnk864 > 1.0f) {
            mUnk860 = 0;
        }
    }

    direction = target - position;
    direction.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(direction);
    float limit = atn::math::DegreeToRadian(70.0f);
    if (atn::fn_80011220(rotation.x) > limit) {
        rotation.x = rotation.x > 0.0f ? limit : -limit;
        direction.Set(0.0f, 0.0f, 1.0f);
        direction.fn_80011410(atn::EulerMatrix(rotation));
        target = direction * mCamera.fn_80385B40();
    }

    const atn::Vector3& center = player->mPosition;
    float offsetX = mUnk874;
    float offsetY = mUnk878;
    if (player->mUnk12A7_40 && player->mUnk674 >= 0) {
        offsetY -= mCrouchParam.mCrouchOffset;
    }
    atn::Vector3 offset(offsetX, offsetY, mUnk87C);
    float step = -2.0f;
    if (GameTask::instance_ && GameTask::instance_->GetGlobalFlag(0x6A)) {
        step = 2.0f;
    }
    mUnkC1C += step;
    mUnkC1C = MIN(MAX(0.0f, mUnkC1C), 10.0f);
    offset.z += mUnkC1C;
    offset.fn_80011410(atn::EulerMatrix(0.5f * rotation.x, player->mRotation.y, 0.0f));
    position = center + offset;
    target = direction * mCrouchParam.mLength + position;

    // Room beside the character.
    atn::Vector3 start = center;
    start.y += offsetY;
    atn::ColliEntry entry;
    atn::Vector3 sideOffset(offsetX > 0.0f ? 3.0f + offsetX : offsetX - 3.0f, 0.0f, 0.0f);
    sideOffset.fn_80011410(atn::RotMatrix('y', player->mRotation.y));
    atn::Vector3 end = start + sideOffset;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
        float length = MAX(0.01f, (entry.mUnk04 - start).fn_8000D3A4() - 3.0f);
        offset.Set(offsetX > 0.0f ? length : -length, offsetY, (mUnk87C + mUnkC1C) * atn::fn_80011220(length / offsetX));
        offset.fn_80011410(atn::EulerMatrix(0.5f * rotation.x, player->mRotation.y, 0.0f));
        position = center + offset;
        target = direction * mCrouchParam.mLength + position;
    }

    // Room behind the character.
    atn::Vector3 horizontal(direction.x, 0.0f, direction.z);
    if (horizontal.GetSquareLength() > 0.00001f) {
        horizontal.fn_800F7FF0();
        atn::ColliRay ray;
        ray.mOrigin = position;
        ray.mDirection = horizontal;
        atn::Vector3 nearest;
        atn::fn_80050900(center, ray, &nearest);
        start = nearest;
        end = position;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
            position = entry.mUnk04 + entry.mUnk28;
            target = direction * mCrouchParam.mLength + position;
        }
        if (lbl_8087EE98->fn_8004D388(&entry, position, lbl_807C7030, 2.0f, 0x80000008, 0, 0)) {
            position = entry.mPosition;
            target = direction * mCrouchParam.mLength + position;
        }
    }

    start = position;
    end = direction * -(mUnk87C + mUnkC1C) + position;
    atn::Vector3 back = end;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
        back = entry.mUnk04 + entry.mUnk28;
    }
    start = back;
    end = position;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
        position = entry.mUnk04 + entry.mUnk28;
        target = direction * mCrouchParam.mLength + position;
    }
    if (lbl_8087EE98->fn_8004D388(&entry, position, lbl_807C7030, 3.0f, 0x80000008, 0, 0)) {
        position = entry.mPosition;
        target = direction * mCrouchParam.mLength + position;
    }

    // Keeps the head of the character out of the line of sight.
    if (player->mUnk520 >= 0) {
        atn::ColliSegment segment;
        segment.mStart = position;
        segment.mEnd = target;
        atn::Sphere head;
        head.mCenter = player->mModel.GetNodeMatrix(player->mUnk520)->GetTranslation();
        head.mRadius = 2.1f;
        if (atn::fn_80051B70(segment, head)) {
            atn::Vector3 front = head.mCenter + player->fn_8014052C() * head.mRadius;
            atn::Vector3 move = front - position;
            float length = move.fn_8000D3A4();
            if (length > 0.0001f) {
                move.fn_800F7FF0();
                start = position;
                end = start + direction * (3.0f + length) * direction.fn_801A03E8(move);
                if (player->mUnk674 >= 0 || !lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
                    position += direction * length * direction.fn_801A03E8(move);
                    target = direction * mCrouchParam.mLength + position;
                }
            }
        }
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);

    float angle = mCamera.GetAngleOfView();
    float maxAngle = !player->mUnk12A7_40 ? atn::math::DegreeToRadian(60.0f) : mCrouchParam.mAngleOfView;
    if (zoom) {
        angle -= 0.1f * maxAngle;
        if (angle < 0.6f * maxAngle) {
            angle = 0.6f * maxAngle;
        }
    } else {
        angle += 0.1f * maxAngle;
        if (angle > maxAngle) {
            angle = maxAngle;
        }
    }
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
}

// 0x80387548
void GameCamera::fn_80387548(const CharaTask* player) {
    if (Config::instance_->mPlayer.mUnk48 && Config::instance_->mUnk48C.fn_801240B4(7)) {
        fn_8037F9AC(player);
        return;
    }
    mUnk808++;
    atn::Vector3 position = mCamera.GetPosition();
    atn::Vector3 target = mCamera.GetTarget();
    atn::Vector3 up = mCamera.GetUpVector();
    atn::Vector3 aim = player->mUnkF6C;
    if (!Config::instance_->mUnk040) {
        aim = (player->mUnkF6C + player->mPosition) * 0.5f;
    }
    if (player->mCtrlMode == 6 && player->mUnk560 == 14) {
        aim += player->fn_8014052C() * 10.0f;
    }
    target += (aim - target) * mChantParam.mMoveSpeed;
    atn::Vector3 direction = target - player->mPosition;
    direction.fn_800F7FF0();
    position = player->mPosition + direction * mChantParam.mOffsetZ;
    position.y += mChantParam.mOffsetY;
    position += direction.CrossProduct(up) * mChantParam.mOffsetX;
    fn_8038E540(player, mChantParam, position, target, player->mPosition);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 0, 0);
}

// 0x80387910
void GameCamera::fn_80387910(const CharaTask* player) {
    Param param = mBirdViewParam;
    if (mUnk4B4.IsActive()) {
        mUnk4B4.Update();
        param.Lerp(mBirdViewParam, mUnk4B4.mParam, mUnk4B4.mRate);
        if (atn::fn_80011220(mUnk4B4.mRate) < FLT_EPSILON) {
            mUnk4B4.End();
        }
    }
    atn::Vector3 position = mCamera.GetPosition();
    atn::Vector3 target = mCamera.GetTarget();
    atn::Vector3 direction = target - position;
    atn::Vector3 horizontal = direction;
    horizontal.y = 0.0f;
    if (atn::fn_80011220(horizontal.GetSquareLength()) < FLT_EPSILON) {
        horizontal.Set(0.0f, 0.0f, 1.0f);
    } else {
        horizontal.fn_800F7FF0();
    }
    float length = direction.fn_8000D3A4();
    float angle = mCamera.GetAngleOfView();
    direction.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(-direction);
    float pitch = -param.mPitch;
    const atn::Vector3& base = mUnk8A4;
    rotation.y = mUnk8A0;
    float pitchMove = pitch - rotation.x;
    rotation.x += pitchMove;
    position.y -= length * sinf(rotation.x);

    atn::Vector3 offset = base - position;
    float distance = offset.fn_8000D3A4();
    float move = param.mLength - distance;
    move *= param.mMoveSpeed;
    distance += move;
    target = base;
    mUnk868 = target;
    direction.Set(0.0f, 0.0f, -distance);
    direction.fn_80011410(atn::EulerMatrix(-rotation));
    position = target + direction;
    angle += (param.mAngleOfView - angle) * param.mZoomSpeed;
    fn_8038E9B0(player, param, position, target, target);

    // Keeps the target in front of the camera.
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrixY(-mUnk8A0));
    atn::Vector3 toTarget = target - position;
    if (toTarget.fn_801C3910() < 0.01f) {
        target += front * 0.02f;
    } else {
        toTarget.y = 0.0f;
        toTarget.fn_800F7FF0();
        if (toTarget.fn_801A03E8(front) < 0.0f) {
            atn::Vector3 newTarget = position;
            newTarget.y = target.y;
            newTarget += front * 0.02f;
            target = newTarget;
        }
    }
    direction = target - position;
    direction.y = 0.0f;
    if (atn::fn_80011220(horizontal.GetSquareLength()) < FLT_EPSILON) {
        target.z += 0.1f;
    }

    length = (target - position).fn_8000D3A4();
    if (length > 0.1f) {
        length = atn::Lerp(mCamera.fn_80385B40(), length, 0.4f);
        float x = atn::fn_80011034(mCamera.fn_80383728()).x;
        atn::Vector3 newRotation = atn::fn_80011034(target - position);
        newRotation.x = atn::Lerp(x, newRotation.x, 0.4f);
        direction = atn::Vector3(0.0f, 0.0f, 1.0f).fn_8010F6FC(atn::EulerMatrix(newRotation));
        position = target - direction * length;
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 0, 0);
}

// 0x80387DE4
void GameCamera::fn_80387DE4(const CharaTask* player) {
    atn::Vector3 position = GetBirdViewCenter(mUnk8A4);
    float radius = Config::instance_->mUnk08C;

    if (mUnk7F4) {
        float turn = -atn::NormalizeAngle(mUnk8A0 - atn::NormalizeAngle(-mUnk7F8));
        mUnk96C = 0.3f * turn;
        mUnk8A0 = atn::NormalizeAngle(mUnk8A0 + mUnk96C);
        if (atn::fn_80011220(turn) < 0.05f) {
            mUnk7F4 = 0;
        }
    }
    if (atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0)) {
        float stick = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_2, 0);
        float strength = atn::fn_80011220(stick);
        if (strength > 0.2f) {
            float sign = stick > 0.0f ? 1.0f : -1.0f;
            float value = sign * ((strength - 0.2f) / 0.8f);
            mUnkA14 += -value * atn::math::DegreeToRadian(1.0f);
            mUnkA14 = MAX(-atn::math::DegreeToRadian(5.0f), MIN(atn::math::DegreeToRadian(5.0f), mUnkA14));
            mUnkA14 *= atn::fn_80011220(value);
        } else {
            mUnkA14 *= 0.7f;
            if (atn::fn_80011220(mUnkA14) < atn::math::DegreeToRadian(0.01f)) {
                mUnkA14 = 0.0f;
            }
        }
        if (0.0f != mUnkA14) {
            mUnk8A0 = atn::NormalizeAngle(mUnk8A0 + mUnkA14);
        }
    }

    if (!HasCeiling()) {
        mUnk8A4 = player->mPosition;
    } else {
        atn::ColliEntry entry;
        int floor = GetFloor(player->mPosition);
        unsigned int mask = 0x8000000;
        atn::Vector3 move = player->mPosition - mUnk8A4;
        if (move.fn_8000D3A4() > 20.0f) {
            mUnk8A4 = player->mPosition;
            move.Set(0.0f, 0.0f, 0.0f);
        }
        move.y = 0.5f * -radius;
        if (lbl_8087EE98->fn_8004D388(&entry, position, move, radius, mask, 0, floor)) {
            atn::Vector3 hitMove = entry.mPosition - position;
            if ((entry.mUnk3C & 1) != 1) {
                hitMove.y = 0.0f;
            }
            mUnk8A4 += hitMove;
        } else {
            move.y = 0.0f;
            mUnk8A4 += move;
        }
        atn::Vector3 start = mUnk8A4;
        atn::Vector3 end = mUnk8A4;
        start.y += 10.0f + radius;
        end.y -= 5.0f;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, floor)) {
            mUnk8A4.y = entry.mPosition.y;
        }
        mUnk8B0 = mUnk8A4;
    }
    fn_80387910(player);
}

// 0x803884B8
void GameCamera::fn_803884B8(const CharaTask* player) {
    mUnk808++;
    atn::Vector3 position = mCamera.GetPosition();
    atn::Vector3 target = mCamera.GetTarget();
    atn::Vector3 up = mCamera.GetUpVector();
    atn::Vector3 offset(0.0f, 0.0f, 0.0f);
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrix('y', player->mRotation.y));
    float offsetX = mWallUpParam.mOffsetX;
    float offsetY = mWallUpParam.mOffsetY;
    float offsetZ = mWallUpParam.mOffsetZ;
    float speed = mChantParam.mMoveSpeed;
    switch (player->mUnk560) {
        case 15:
            front = -front;
            offset = (player->mUnkF6C - mUnk890) * 0.3f;
            break;
        case 11: {
            offsetX *= 1.0f - MIN(0.9f, 2.5f * player->mModel.GetMotionFrame(0) / player->mModel.GetMotionEndFrame(0));
            float height = atn::Lerp(offsetY, 50.0f, MIN(1.0f, player->mModel.GetMotionFrame(0) / 10.0f));
            offsetY = height * (1.0f + MIN(0.5f, 2.0f * MAX(0.0f, player->mModel.GetMotionFrame(0) - 10.0f) / (player->mModel.GetMotionEndFrame(0) - 10.0f)));
            offsetZ *= 1.0f - MIN(0.9f, 2.5f * player->mModel.GetMotionFrame(0) / player->mModel.GetMotionEndFrame(0));
            speed = 1.0f;
            break;
        }
        case 16:
            offsetZ *= 1.0f - MIN(0.9f, 2.0f * player->mModel.GetMotionFrame(0) / player->mModel.GetMotionEndFrame(0));
            speed = 0.3f;
            break;
    }
    atn::Vector3 aim = player->fn_80178088() + front * offsetZ + offset;
    target += (aim - target) * speed;
    position = player->fn_80178088();
    position.y += offsetY;
    position += front.CrossProduct(up) * offsetX;
    fn_8038E23C(player, mChantParam, position, target);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    if (GameTask::instance_->GetGlobalFlag(0x65) && player->mPosition.y > 90.0f) {
        mCamera.SetAngleOfView(atn::Lerp(mCamera.GetAngleOfView(), atn::math::DegreeToRadian(50.0f), 0.4f));
    } else {
        mCamera.SetAngleOfView(mWallUpParam.mAngleOfView);
    }
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 0, 0);
}

// 0x80388A88
void GameCamera::fn_80388A88(const CharaTask* player) {
    atn::Vector3 position(mFixParam.mOffsetX, mFixParam.mOffsetY, mFixParam.mOffsetZ);
    mCamera.SetPosition(position);
    atn::Vector3 target = player->fn_80178088() + atn::Vector3(0.0f, mFixParam.mCrouchOffset, 0.0f);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(mFixParam.mAngleOfView);
    if (mUnkC20 && mUnkC20->mUnk30 > 0) {
        float distance = (mCamera.mPosition - mCamera.mTarget).fn_8000D3A4();
        float size = mUnkC20->mUnk30 * tanf(mFixParam.mAngleOfView / 2.0f);
        float angle = 2.0f * (float)atan(size / distance);
        mCamera.SetAngleOfView(MIN(angle, mFixParam.mAngleOfView));
    }
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 0, 0);
}

// 0x80388C44
void GameCamera::fn_80388C44(const CharaTask* player) {
    float rotationY = atn::math::DegreeToRadian(mFixRotYParam.mRollSpeed);
    atn::Vector3 offset(mFixRotYParam.mOffsetX, mFixRotYParam.mOffsetY, mFixRotYParam.mOffsetZ);
    offset.fn_80011410(atn::RotMatrix('y', (float)M_PI + rotationY));
    atn::Vector3 target = player->fn_80178088() + offset;
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    direction.fn_80011410(atn::RotMatrix('x', -mFixRotYParam.mPitch));
    direction.fn_80011410(atn::RotMatrix('y', (float)M_PI + rotationY));
    atn::Vector3 position = target + direction * mFixRotYParam.mLength;

    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, target, position, 0x80000008, 0, 0)) {
        position = entry.mPosition;
        position += -direction * 0.1f;
        if (mUnk880 < 10) {
            mUnk880++;
        }
        position = atn::Lerp(mCamera.mPosition, position, mUnk880 / 10.0f);
    } else {
        if (mUnk880 > 0) {
            mUnk880--;
        }
        position = atn::Lerp(mCamera.mPosition, position, 1.0f - mUnk880 / 10.0f);
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(mFixRotYParam.mAngleOfView);
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 1, 1);
}

// 0x80389060
void GameCamera::fn_80389060(const CharaTask* player) {
    atn::Vector3 target = player->mPosition;
    atn::Vector3 front(0.0f, 0.0f, 10.0f);
    front.fn_80011410(atn::RotMatrix('y', player->mRotation.y));
    target += front;

    atn::Vector3 position = player->mPosition;
    atn::Vector3 offset(0.0f, 35.0f, -20.0f);
    offset.fn_80011410(atn::RotMatrix('y', player->mRotation.y));
    position += offset;
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 1);
}

// 0x80389210
void GameCamera::fn_80389210(const CharaTask* player) {
    atn::Vector3 target = player->mPosition;
    atn::Vector3 direction = target - (player->fn_80178088() + atn::Vector3(0.0f, -5.0f, 0.0f));
    atn::Vector3 position = target + direction.GetNormalize() * 40.0f;
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 1);
}

// 0x803893A0
void GameCamera::fn_803893A0(const CharaTask* player) {
    atn::Vector3 target = player->mPosition;
    target.y += 20.451f;
    atn::Vector3 offset = atn::RotMatrix('y', player->mRotation.y) * atn::Vector3(0.4f, 0.2f, 1.0f).GetNormalize();
    offset *= 30.0f;
    atn::Vector3 position = target - offset;
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 0);
}

// 0x8038952C
void GameCamera::fn_8038952C(const CharaTask* player) {
    atn::Vector3 target = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
    atn::Vector3 position = player->fn_80178088() + atn::Vector3(0.0f, 50.0f, 0.0f);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 0);
}

// 0x80389678
void GameCamera::fn_80389678(const CharaTask* player) {
    atn::Vector3 position = mFixProgramParam.mPosition;
    atn::Vector3 target = mFixProgramParam.mTarget;
    if (mFixProgramParam.mPlayerOffset) {
        atn::Matrix3x4 matrix = atn::RotMatrix('y', player->mRotation.y);
        position.fn_80011410(matrix);
        target.fn_80011410(matrix);
        position += player->mPosition;
        target += player->mPosition;
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(mFixProgramParam.mAngleOfView);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 0);
}

// 0x803897EC
void GameCamera::fn_803897EC(const CharaTask* player) {
    mUnk8F0 = player->mModel.GetMotionFrame(0) < 67.0f;
    fn_8037F9AC(player);
    mUnk8F0 = 0;
}

// 0x80389838
void GameCamera::SetMode(int mode) {
    if (mMode != mode) {
        mPrevMode = mMode;
        mMode = mode;
        mUnk808 = 0;
        mUnk838 = 0;
        mUnk880 = 0;
        mUnkA0C = 0.0f;
        mUnkA10 = 0.0f;
        mUnkA14 = 0.0f;
        mUnkA18 = 0.0f;
        mUnkA1C = 0.0f;
        Config::instance_->mUnk48C.mUnk10 = 3;
    }
}

// 0x80389884
void GameCamera::fn_80389884(int mode) {
    if (mUnkC20 && (mUnkC20->mUnk34 & 1) == 1) {
        if (!mUnkC84) {
            mUnkC24 = atn::RenderConfig::instance_->mDof;
            atn::RenderConfig::instance_->mDof = mUnkC54;
            mUnkC84 = 1;
        }
    } else if (mUnkC84) {
        atn::RenderConfig::instance_->mDof = mUnkC24;
        mUnkC84 = 0;
    }
    mUnk804 = mode;
}

// 0x80389A00
void GameCamera::fn_80389A00(const CharaTask* player) {
    if (mPrevMode == MODE_CROUCH && !player->mUnk648 && mAttention.mEnable) {
        fn_80392D2C(mCamera, 0.1f);
        mPrevMode = mMode;
        StartRollBack(player, 1, 1, -1.0f);
        mTarget = 0;
        mAttention.mTime = mAttention.mDuration;
        fn_80392964();
    } else if (mPrevMode != MODE_FIX || !mUnk424.mState) {
        if (!(mPrevMode >= MODE_13 && mPrevMode <= MODE_15) && !(mPrevMode >= MODE_FIX && mPrevMode <= MODE_FIX_ROT_Y) &&
            mPrevMode != MODE_HIDE) {
            StartRollBack(player, 1, 1, -1.0f);
            mPrevMode = mMode;
        } else {
            mPrevMode = mMode;
        }
        mTarget = 0;
        fn_8037F9AC(player);
    } else {
        if (mUnk808 == 0) {
            mBackupParam.mPosition = mCamera.GetPosition();
            mBackupParam.mTarget = mCamera.GetTarget();
            mBackupParam.mUnk24 = mCamera.GetAngleOfView();
        }
        mTarget = 0;
        fn_8037F9AC(player);
        mUnk424.Update();
        float rate = 1.0f - mUnk424.mRate;
        if (mUnk424.mRate < mUnk424.mStep) {
            mUnk424.mState = 0;
        }

        // Moves at once if the two directions differ by more than 45 degrees.
        atn::Vector3 direction = mCamera.GetPosition() - mCamera.GetTarget();
        direction.y = 0.0f;
        if (direction.GetSquareLength() > 0.0f) {
            direction.fn_800F7FF0();
        }
        atn::Vector3 backupDirection = mBackupParam.mPosition - mBackupParam.mTarget;
        backupDirection.y = 0.0f;
        if (backupDirection.GetSquareLength() > 0.0f) {
            backupDirection.fn_800F7FF0();
        }
        if (direction.fn_801A03E8(backupDirection) < 0.70710677f) {
            mUnk424.mState = 0;
            rate = 1.0f;
        }
        mCamera.SetPosition(atn::Lerp(mBackupParam.mPosition, mCamera.GetPosition(), rate));
        mCamera.SetTarget(atn::Lerp(mBackupParam.mTarget, mCamera.GetTarget(), rate));
        mCamera.SetAngleOfView(atn::Lerp(mBackupParam.mUnk24, mCamera.GetAngleOfView(), rate));
        mCamera.CalcMatrix();
        fn_80392964();
    }
    for (int i = 0; i < 8; i++) {
        mUnk98C[i].x = mUnk98C[i].y = mUnk98C[i].z = 0.0f;
    }
}

// 0x8038A1B8
void GameCamera::fn_8038A1B8(const CharaTask* player) {
    mUnk8EC = 1;
    mPrevMode = mMode;
    mTarget = 0;
    mUnk7F4 = 0;
    fn_80382A1C(player);
}

// 0x8038A1D8
void GameCamera::fn_8038A1D8(const CharaTask* player) {
    if (mPrevMode == MODE_CHASE_REAR) {
        mUnk8EC = 1;
    }
    mPrevMode = mMode;
    mTarget = 0;
}

// 0x8038A200
void GameCamera::fn_8038A200(const CharaTask* player) {
    atn::Vector3 position = mCamera.mPosition;
    atn::Vector3 target = mCamera.mTarget;
    float angle = mCamera.mAngleOfView;
    if (mUnk808 == 0) {
        mBackupParam.mPosition = position;
        mBackupParam.mTarget = target;
        mBackupParam.mUnk24 = angle;
    }

    atn::Vector3 newTarget = player->mPosition;
    atn::Vector3 offset(0.0f, mControlParam.mOffsetY, 0.0f);
    atn::Matrix3x4 matrix = atn::RotMatrix('y', player->mRotation.y);
    offset.fn_80011410(matrix);
    newTarget += offset;
    offset.Set(0.0f, mControlParam.mOffsetY, mControlParam.mLength);
    offset.fn_80011410(matrix);
    atn::Vector3 newPosition = offset + newTarget;
    position = atn::Lerp(mBackupParam.mPosition, newTarget, mUnk808 / 5.0f);
    target = atn::Lerp(mBackupParam.mTarget, newPosition, mUnk808 / 5.0f);
    angle = atn::Lerp(mBackupParam.mUnk24, mControlParam.mAngleOfView, mUnk808 / 5.0f);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
    if (++mUnk808 > 5) {
        mBackupParam.mPosition = position;
        mBackupParam.mTarget = target;
        mPrevMode = mMode;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038A5F0
void GameCamera::fn_8038A5F0(const CharaTask* player) {
    int frame = 15;
    if (mPrevMode == MODE_SHOOT) {
        frame = 5;
    }
    if (mUnk808 == 0) {
        if (mPrevMode == MODE_SHOOT) {
            mUnk884 = mCamera.GetPosition();
            mUnk890 = mCamera.GetTarget();
        }
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
        mUnk96C = 0.0f;
        mUnk970 = 0.0f;
        mUnk7F4 = 0;
    }
    if (Config::instance_->mPlayer.mAlwaysBirdview) {
        mPrevMode = mMode;
        mUnk808 = 0;
        mTarget = 0;
        return;
    }

    atn::Vector3 direction = player->mUnkC14.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
    direction.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(direction);
    rotation.x += mHideParam.mPitch;

    // The side offset depends on the place between the two ends of the cover.
    float side = 0.0f;
    unsigned int flags = player->mUnkC44;
    float length = (player->mUnkC20 - player->mUnkC2C).fn_8000D3A4();
    float length0 = (player->mPosition - player->mUnkC20).fn_8000D3A4();
    float length1 = (player->mPosition - player->mUnkC2C).fn_8000D3A4();
    float sideRate = MIN(1.0f, length0 / length);
    if ((flags & 1) == 1) {
        if ((flags & 2) == 2) {
            side = atn::Lerp(-mHideParam.mOffsetX, mHideParam.mOffsetX, sideRate);
        } else {
            side = atn::Lerp(-mHideParam.mOffsetX, 0.0f, sideRate);
        }
    } else if ((flags & 2) == 2) {
        side = atn::Lerp(0.0f, mHideParam.mOffsetX, sideRate);
    }

    float height = mHideParam.mOffsetY;
    if (player->mUnk12A4_40) {
        height -= mHideParam.mCrouchOffset;
    }
    atn::Vector3 target = player->mPosition;
    target.y += height;
    target.x += side * cosf(rotation.y);
    target.z += -side * sinf(rotation.y);
    atn::Vector3 position(0.0f, 0.0f, 1.0f);
    position.fn_80011410(atn::EulerMatrix(rotation));
    position *= -mHideParam.mLength;
    position += target;
    float angle = mHideParam.mAngleOfView;

    float rate = 0.5f * (1.0f + sinf((float)M_PI * ((float)mUnk808 / frame) - (float)M_PI / 2.0f));
    position = atn::Lerp(mBackupParam.mPosition, position, rate);
    target = atn::Lerp(mBackupParam.mTarget, target, rate);
    angle = atn::Lerp(mBackupParam.mUnk24, angle, rate);
    fn_8038E23C(player, mHideParam, position, target);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 1);
    if (++mUnk808 > frame) {
        mBackupParam.mPosition = position;
        mBackupParam.mTarget = target;
        mPrevMode = mMode;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038AEF0
void GameCamera::fn_8038AEF0(const atn::Vector3& newPosition, const atn::Vector3& newTarget, const CharaTask* player, int arg4,
                              float newAngle, float rate) {
    atn::Vector3 position = atn::Lerp(mBackupParam.mPosition, newPosition, rate);
    atn::Vector3 target = atn::Lerp(mBackupParam.mTarget, newTarget, rate);
    float angle = atn::Lerp(mBackupParam.mUnk24, newAngle, rate);
    if (arg4) {
        fn_8038E540(player, mChantParam, position, target, player->mPosition);
    }

    // Keeps the target away from the vertical line through the position.
    atn::Vector3 offset = target - position;
    if (offset.x * offset.x + offset.z * offset.z < 1.0f) {
        atn::Vector3 direction(offset.x, 0.0f, offset.z);
        if (direction.GetSquareLength() < 0.0001f) {
            direction.Set(0.0f, 0.0f, 1.0f);
        } else {
            direction.fn_800F7FF0();
        }
        target += direction;
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
}

// 0x8038B148
void GameCamera::fn_8038B148(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();

        float x = -mShootParam.mOffsetX;
        float y = mShootParam.mOffsetY;
        if (player->mUnkC48 == 2 || (player->mUnkC48 == 3 && player->mUnk12A4_20)) {
            x = -x - 0.5f;
        }
        mUnk874 = x;
        mUnk878 = y;
        mUnk87C = 0.0f;
        switch (player->mCharaId) {
            case 700013:
            case 700014:
            case 700015:
            case 700016:
            case 700017:
            case 700018:
            case 700019:
            case 700020:
            case 700022:
            case 700023:
                mUnk874 = mUnk874 > 0.0f ? 6.5f : -6.5f;
                break;
            default:
                if (player->mUnk680[0] && player->mUnk680[0]->GetKind() == 8) {
                    mUnk874 = mUnk874 > 0.0f ? 6.5f : -6.5f;
                }
                break;
        }
    }

    float angle = mShootParam.mAngleOfView;
    atn::Vector3 position;
    atn::Vector3 target;
    if (!player->mUnk12A6_40) {
        position = mUnk884;
        target = mUnk890;
    } else {
        float x = mUnk874;
        float y = mUnk878;
        atn::Vector3 center = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
        atn::Vector3 offset(x, y, mShootParam.mOffsetZ);
        float step = -2.0f;
        if (GameTask::instance_ && GameTask::instance_->GetGlobalFlag(0x6A)) {
            step = 2.0f;
        }
        mUnkC1C += step;
        mUnkC1C = MIN(MAX(0.0f, mUnkC1C), 10.0f);
        offset.z += mUnkC1C;

        atn::Matrix3x4 matrix = atn::RotMatrix('y', player->mRotation.y);
        offset.fn_80011410(matrix);
        position = offset + center;
        offset.Set(x, y, mShootParam.mLength);
        offset.fn_80011410(matrix);
        target = offset + center;
        target.y += mShootParam.mCrouchOffset;
    }
    fn_8038AEF0(position, target, player, 0, angle, mUnk808 / 5.0f);
    fn_80392964(1, 1, 0, 0);
    if (++mUnk808 > 5) {
        mBackupParam.mPosition = position;
        mBackupParam.mTarget = target;
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
        mUnk9F8 = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
    }
    mTarget = 0;
    mUnk860 = 0;
}

// 0x8038B650
void GameCamera::fn_8038B650(const CharaTask* player) {
    if (mUnk808 == 0) {
        if (mPrevMode == MODE_SHOOT) {
            atn::Vector3 direction = mUnk1F4.fn_80383728();
            atn::Vector3 start = mUnk1F4.GetPosition();
            atn::Vector3 end = mUnk1F4.GetTarget();
            atn::ColliEntry entry;
            if (lbl_8087EE98->fn_8004ED34(&entry, start, start + direction * 800.0f, 4, &player->mColliCapsule, 0)) {
                end = entry.mUnk04;
            } else {
                end = start + direction * 800.0f;
            }
            mUnk890 = end;
            if (mUnk874 < 0.0f) {
                mUnk874 = -mCrouchParam.mOffsetX;
            } else {
                mUnk874 = mCrouchParam.mOffsetX;
            }
            mUnk878 = mCrouchParam.mOffsetY;
        } else {
            mUnk874 = -mCrouchParam.mOffsetX;
            mUnk878 = mCrouchParam.mOffsetY;
        }
        mUnk87C = mCrouchParam.mOffsetZ;
        if (!player->mUnk12A7_40) {
            mUnk874 = mUnk874 > 0.0f ? 10.0f : -10.0f;
            mUnk878 = 18.0f;
            mUnk87C -= 20.0f;
        } else {
            switch (player->mCharaId) {
                case 700013:
                case 700014:
                case 700015:
                case 700016:
                case 700017:
                case 700018:
                case 700019:
                case 700020:
                    mUnk874 = mUnk874 > 0.0f ? 7.0f : -7.0f;
                    break;
                case 700022:
                    mUnk874 = mUnk874 > 0.0f ? 6.0f : -6.0f;
                    mUnk878 += 10.0f;
                    break;
                case 700023:
                    mUnk874 = 3.0f;
                    mUnk878 += 12.0f;
                    break;
                default:
                    if (player->mUnk680[0] && player->mUnk680[0]->GetKind() == 8) {
                        mUnk874 = mUnk874 > 0.0f ? 6.5f : -6.5f;
                    }
                    break;
            }
        }
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }

    float x = mUnk874;
    float y = mUnk878;
    if (player->mUnk12A7_40 && player->mUnk674 >= 0) {
        y -= mCrouchParam.mCrouchOffset;
    }
    atn::Vector3 offset(x, y, mUnk87C);
    float step = -2.0f;
    if (GameTask::instance_ && GameTask::instance_->GetGlobalFlag(0x6A)) {
        step = 2.0f;
    }
    mUnkC1C += step;
    mUnkC1C = MIN(MAX(0.0f, mUnkC1C), 10.0f);
    offset.z += mUnkC1C;

    atn::Matrix3x4 matrix = atn::RotMatrix('y', player->mRotation.y);
    offset.fn_80011410(matrix);
    atn::Vector3 position = offset + player->mPosition;
    offset.Set(x, y, mCrouchParam.mLength);
    offset.fn_80011410(matrix);
    atn::Vector3 target = offset + player->mPosition;
    float angle = !player->mUnk12A7_40 ? atn::math::DegreeToRadian(60.0f) : mCrouchParam.mAngleOfView;
    if (mPrevMode == MODE_SHOOT) {
        float length = (target - position).fn_8000D3A4();
        atn::Vector3 direction = (mUnk890 - position).GetNormalize();
        target = direction * length + position;
    }
    fn_8038AEF0(position, target, player, 0, angle, mUnk808 / 5.0f);
    fn_80392964(1, 1, 0, 0);
    if (++mUnk808 > 5) {
        mBackupParam.mPosition = position;
        mBackupParam.mTarget = target;
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
    mUnk860 = 0;
}

// 0x8038BD78
void GameCamera::fn_8038BD78(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }

    const atn::Vector3& up = mCamera.GetUpVector();
    atn::Vector3 center = player->mUnkF6C;
    if (!Config::instance_->mUnk040) {
        center = (player->mUnkF6C + player->mPosition) * 0.5f;
    }
    atn::Vector3 target = center;
    atn::Vector3 direction = target - player->mPosition;
    direction.fn_800F7FF0();
    atn::Vector3 position = player->mPosition + direction * mChantParam.mOffsetZ;
    position.y += mChantParam.mOffsetY;
    position += direction.CrossProduct(up) * mChantParam.mOffsetX;
    fn_8038AEF0(position, target, player, 1, mChantParam.mAngleOfView, mUnk808 / 15.0f);
    fn_80392964(0, 1, 0, 0);
    if (++mUnk808 > 15) {
        mBackupParam.mPosition = position;
        mBackupParam.mTarget = target;
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038C070
void GameCamera::fn_8038C070(const CharaTask* player) {
    int frame = 45;
    if (!GameTask::instance_ || GameTask::instance_->mUnk54E4 == 7 || GameTask::instance_->mUnk54E4 == 14) {
        frame = 10;
    }
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }

    atn::Vector3 offset(0.0f, 0.0f, -mBirdViewParam.mLength);
    offset.fn_80011410(atn::EulerMatrix(mBirdViewParam.mPitch, -mUnk8A0, 0.0f));
    offset += atn::Vector3(mBirdViewParam.mOffsetX, mBirdViewParam.mOffsetY, mBirdViewParam.mOffsetZ);
    offset += mUnk8A4;

    float rate = (1.0f - cosf((float)M_PI * mUnk808 / frame)) / 2.0f;
    atn::Vector3 position = atn::Lerp(mBackupParam.mPosition, offset, rate);
    atn::Vector3 target = atn::Lerp(mBackupParam.mTarget, mUnk8A4, rate);
    float angle = atn::Lerp(mBackupParam.mUnk24, mBirdViewParam.mAngleOfView, rate);
    if (mUnk8E4) {
        fn_8038E9B0(player, mBirdViewParam, position, target, target);
    }
    if (position.x == target.x && position.z == target.z) {
        position.x += 0.1f;
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 0, 0);
    if (++mUnk808 > frame) {
        mBackupParam.mPosition = position;
        mBackupParam.mTarget = target;
        mUnk868 = target;
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038C5B0
void GameCamera::fn_8038C5B0(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
        mUnk890 = player->mUnkF6C;
    }

    atn::Vector3 position = mCamera.mPosition;
    atn::Vector3 target = mCamera.mTarget;
    atn::Vector3 up = mCamera.mUpVector;
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    direction.fn_80011410(atn::RotMatrix('y', player->mRotation.y));
    direction = -direction;
    position = player->mPosition;
    position.y += 50.0f;
    position += direction.CrossProduct(up) * mChantParam.mOffsetX;
    target = player->mPosition;
    target.y += 12.0f;
    target = atn::Lerp(mBackupParam.mTarget, target, MIN(1.0f, mUnk808 / 10.0f));
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(atn::Lerp(mBackupParam.mUnk24, mWallUpParam.mAngleOfView, MIN(1.0f, mUnk808 / 10.0f)));
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 0, 0);
    if (++mUnk808 > 10) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038C928
void GameCamera::fn_8038C928(const CharaTask* player) {
    mBackupParam.mPosition = mCamera.GetPosition();
    mBackupParam.mTarget = mCamera.GetTarget();
    mBackupParam.mUnk24 = mCamera.GetAngleOfView();

    float rate = 1.0f;
    if (mUnk424.mState) {
        mUnk424.Update();
        rate = 1.0f - mUnk424.mRate;
        if (mUnk424.mRate < mUnk424.mStep) {
            mUnk424.mState = 0;
        }
    }

    atn::Vector3 position(mFixParam.mOffsetX, mFixParam.mOffsetY, mFixParam.mOffsetZ);
    atn::Vector3 target = player->fn_80178088() + atn::Vector3(0.0f, mFixParam.mCrouchOffset, 0.0f);
    float angle = mFixParam.mAngleOfView;
    if (mUnkC20 && mUnkC20->mUnk30 > 0) {
        float distance = (position - target).fn_8000D3A4();
        float size = mUnkC20->mUnk30 * tanf(mFixParam.mAngleOfView / 2.0f);
        angle = 2.0f * (float)atan(size / distance);
        angle = MIN(angle, mFixParam.mAngleOfView);
    }

    // No movement if the new direction is too far from the old one.
    atn::Vector3 direction = position - target;
    direction.y = 0.0f;
    if (direction.GetSquareLength() > 0.0f) {
        direction.fn_800F7FF0();
    }
    atn::Vector3 prevDirection = mBackupParam.mPosition - mBackupParam.mTarget;
    prevDirection.y = 0.0f;
    if (prevDirection.GetSquareLength() > 0.0f) {
        prevDirection.fn_800F7FF0();
    }
    if (direction.fn_801A03E8(prevDirection) < 0.70710677f) {
        rate = 1.0f;
    }

    mUnk808++;
    if (rate >= 1.0f) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mCamera.SetPosition(atn::Lerp(mBackupParam.mPosition, position, rate));
    mCamera.SetTarget(atn::Lerp(mBackupParam.mTarget, target, rate));
    mCamera.SetAngleOfView(atn::Lerp(mBackupParam.mUnk24, angle, rate));
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 0, 0);
}

// 0x8038CD94
void GameCamera::fn_8038CD94(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }
    float rotationY = atn::math::DegreeToRadian(mFixRotYParam.mRollSpeed);
    atn::Vector3 offset(mFixRotYParam.mOffsetX, mFixRotYParam.mOffsetY, mFixRotYParam.mOffsetZ);
    offset.fn_80011410(atn::RotMatrix('y', (float)M_PI + rotationY));
    atn::Vector3 target = player->fn_80178088() + offset;
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    direction.fn_80011410(atn::RotMatrix('x', -mFixRotYParam.mPitch));
    direction.fn_80011410(atn::RotMatrix('y', (float)M_PI + rotationY));
    atn::Vector3 position = target + direction * mFixRotYParam.mLength;

    float rate = 1.0f;
    if (mUnk424.mState) {
        mUnk424.Update();
        rate = (1.0f - cosf((float)M_PI * (1.0f - mUnk424.mRate))) / 2.0f;
        if (mUnk424.mRate < mUnk424.mStep) {
            mUnk424.mState = 0;
        }
    }
    mCamera.SetPosition(atn::Lerp(mBackupParam.mPosition, position, rate));
    mCamera.SetTarget(atn::Lerp(mBackupParam.mTarget, target, rate));
    mCamera.SetAngleOfView(atn::Lerp(mBackupParam.mUnk24, mFixRotYParam.mAngleOfView, rate));
    mCamera.CalcMatrix();
    fn_80392964(0, 1, 1, 1);
    mUnk808++;
    if (rate >= 1.0f) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038D1C0
void GameCamera::fn_8038D1C0(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }
    atn::Vector3 target = player->mPosition;
    atn::Vector3 front(0.0f, 0.0f, 10.0f);
    front.fn_80011410(atn::RotMatrix('y', player->mRotation.y));
    target += front;
    target = atn::Lerp(mBackupParam.mTarget, target, mUnk808 / 30.0f);

    atn::Vector3 position = player->mPosition;
    atn::Vector3 offset(0.0f, 35.0f, -20.0f);
    offset.fn_80011410(atn::RotMatrix('y', player->mRotation.y));
    position += offset;
    position = atn::Lerp(mBackupParam.mPosition, position, mUnk808 / 30.0f);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
    if (++mUnk808 > 30) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038D4D4
void GameCamera::fn_8038D4D4(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }
    atn::Vector3 target = player->mPosition;
    atn::Vector3 direction = target - (player->fn_80178088() + atn::Vector3(0.0f, -5.0f, 0.0f));
    target = atn::Lerp(mBackupParam.mTarget, target, mUnk808 / 10.0f);
    atn::Vector3 position = target + direction.GetNormalize() * 40.0f;
    position = atn::Lerp(mBackupParam.mPosition, position, mUnk808 / 10.0f);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
    if (++mUnk808 > 10) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038D854
void GameCamera::fn_8038D854(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mDirection = mBackupParam.mTarget - mBackupParam.mPosition;
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }
    atn::Vector3 target = player->mPosition;
    target.y += 20.451f;
    atn::Vector3 offset = atn::RotMatrix('y', player->mRotation.y) * atn::Vector3(0.4f, 0.2f, 1.0f).GetNormalize();
    offset *= 30.0f;
    atn::Vector3 position = target - offset;
    target = atn::Lerp(mBackupParam.mTarget, target, mUnk808 / 23.0f);
    position = atn::Lerp(mBackupParam.mPosition, position, mUnk808 / 23.0f);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
    if (++mUnk808 > 23) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038DBE4
void GameCamera::fn_8038DBE4(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mDirection = mBackupParam.mTarget - mBackupParam.mPosition;
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }
    atn::Vector3 target = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
    atn::Vector3 position = player->fn_80178088() + atn::Vector3(0.0f, 50.0f, 0.0f);
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 0, 0);
    if (++mUnk808 > 1) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
    mTarget = 0;
}

// 0x8038DDE0
void GameCamera::fn_8038DDE0(const CharaTask* player) {
    mPrevMode = mMode;
    atn::Vector3 target = mFixProgramParam.mTarget;
    atn::Vector3 position = mFixProgramParam.mPosition;
    if (mFixProgramParam.mPlayerOffset) {
        atn::Matrix3x4 matrix = atn::RotMatrix('y', player->mRotation.y);
        position.fn_80011410(matrix);
        target.fn_80011410(matrix);
        position += player->mPosition;
        target += player->mPosition;
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(mFixProgramParam.mAngleOfView);
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 0);
}

// 0x8038DF5C
void GameCamera::fn_8038DF5C(const CharaTask* player) {
    if (mUnk808 == 0) {
        mBackupParam.mPosition = mCamera.GetPosition();
        mBackupParam.mTarget = mCamera.GetTarget();
        mBackupParam.mUnk24 = mCamera.GetAngleOfView();
    }
    mTarget = 0;
    mUnk8F0 = 1;
    fn_8037F9AC(player);
    mUnk8F0 = 0;

    float rate = 0.5f * (1.0f + sinf((float)M_PI * (mUnk808 / 30.0f) - (float)M_PI / 2.0f));
    mCamera.SetPosition(atn::Lerp(mBackupParam.mPosition, mCamera.GetPosition(), rate));
    mCamera.SetTarget(atn::Lerp(mBackupParam.mTarget, mCamera.GetTarget(), rate));
    mCamera.SetAngleOfView(atn::Lerp(mBackupParam.mUnk24, mCamera.GetAngleOfView(), rate));
    mCamera.CalcMatrix();
    fn_80392964(1, 1, 1, 1);
    if (++mUnk808 >= 30) {
        mPrevMode = mMode;
        mUnk838 = 0;
        mUnk83C = 6;
        mUnk808 = 0;
    }
}

// 0x8038E23C
void GameCamera::fn_8038E23C(const CharaTask* player, const Param& param, atn::Vector3& position,
                              const atn::Vector3& target) {
    if (param.mUnk38) {
        atn::Vector3 end = position;
        atn::Vector3 start = player->mPosition;
        start.y += param.mOffsetY;
        if (mMode == MODE_HIDE && player->mUnk12A4_40) {
            start.y -= param.mCrouchOffset;
        }

        atn::ColliEntry entry;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
            mUnk89C++;
            atn::Vector3 hit;
            hit = entry.mPosition;
            hit += entry.mUnk28;
            lbl_8087EE98->fn_8004D388(&entry, hit, atn::Vector3(0.0f, 0.0f, 0.0f), 1.0f, 0x80000008, 0, 0);
            hit = entry.mPosition;
            if (mUnk89C >= 8) {
                position = hit;
            } else {
                position = atn::Lerp(position, hit, mUnk89C / 8.0f);
            }
        } else if (mMode == MODE_HIDE) {
            if (mUnk89C > 8) {
                mUnk89C = 8;
            }
            if (mUnk89C > 0) {
                mUnk89C--;
            }
            if (mUnk89C > 0) {
                position = atn::Lerp(position, mCamera.GetPosition(), mUnk89C / 8.0f);
            }
        } else {
            mUnk89C = 0;
        }
    }
}

// 0x8038E540
void GameCamera::fn_8038E540(const CharaTask* player, const Param& param, atn::Vector3& position,
                              const atn::Vector3& target, const atn::Vector3& base) {
    float radius = Config::instance_->mUnk08C;
    atn::ColliEntry entry;
    float top = position.y + 50.0f;
    float height = 30.0f;
    atn::Vector3 start;
    atn::Vector3 end;
    if (HasCeiling()) {
        start = base;
        end = base;
        end.y = position.y + 2.0f;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x8000000, 0, 0)) {
            atn::Vector3 hit = position;
            hit.y = entry.mPosition.y - 2.0f;
            position = hit;
            height = MIN(height, position.y - base.y);
            top = MIN(top, position.y);
        }
    }

    start = base;
    end = position;
    start.y += height;
    end.y = start.y;
    atn::Vector3 direction = end - start;
    direction.fn_800F7FF0();
    end += direction * radius;
    unsigned int mask = 0x8000000;
    if (!HasCeiling()) {
        mask = 0x80000008;
    }
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, 0)) {
        atn::Vector3 hit = entry.mPosition - direction * radius;
        hit.y = position.y;
        atn::Vector3 move = hit - position;
        hit.y += MIN(20.0f, move.fn_8000D3A4());
        hit.y = MIN(top, hit.y);
        position = hit;
        mUnk89C++;
    } else {
        mUnk89C--;
    }
    mUnk89C = MIN(8, MAX(0, mUnk89C));
    if (mUnk89C > 0) {
        position = atn::Lerp(position, mCamera.GetPosition(), 0.5f * (mUnk89C / 8.0f));
    }
}

// 0x8038E9B0
void GameCamera::fn_8038E9B0(const CharaTask* player, const Param& param, atn::Vector3& position,
                              const atn::Vector3& target, const atn::Vector3& base) {
    if (!HasCeiling()) {
        float radius = Config::instance_->mUnk08C;
        atn::ColliEntry entry;
        float top = position.y + 50.0f;
        atn::Vector3 start = base;
        atn::Vector3 end = position;
        start.y += 30.0f;
        end.y = start.y;
        atn::Vector3 direction = end - start;
        direction.fn_800F7FF0();
        end += direction * radius;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
            atn::Vector3 hit = entry.mPosition - direction * radius;
            hit.y = position.y;
            atn::Vector3 move = hit - position;
            hit.y += MIN(20.0f, move.fn_8000D3A4());
            hit.y = MIN(top, hit.y);
            position = hit;
        }
    } else {
        float radius = Config::instance_->mUnk08C;
        atn::ColliEntry entry;
        atn::Vector3 start;
        atn::Vector3 end;
        atn::Vector3 eye = target;
        start = base;
        end = position;
        start.y += radius;
        end.y = start.y;
        atn::Vector3 direction = end - start;
        direction.fn_800F7FF0();
        end += direction * radius;
        for (int i = 0; i < 2; i++) {
            if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x8000000, 0, 0)) {
                atn::Vector3 hit = entry.mPosition - direction * radius;
                hit.y = position.y;
                atn::Vector3 move = hit - position;
                hit.y += MIN(20.0f, move.fn_8000D3A4());
                position = hit;
                break;
            }
            start.y += 10.0f;
            end.y = start.y;
        }

        start = position;
        end = target;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x8000000, 0, 0)) {
            eye = entry.mPosition;
        }
        start = eye;
        end = position;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x8000000, 0, 0)) {
            mUnk89C++;
            atn::Vector3 hit = entry.mPosition;
            if (mUnk89C < 8) {
                hit = atn::Lerp(position, hit, mUnk89C / 8.0f);
            }
            position = hit;
        } else {
            mUnk89C = 0;
        }
    }
}

// 0x8038EF94
void GameCamera::fn_8038EF94(const Param& param, int mode) {
    switch (mode) {
    case MODE_DEFAULT:
        mDefaultParam = param;
        break;
    case MODE_HIDE:
        mHideParam = param;
        break;
    case MODE_SHOOT:
        mShootParam = param;
        break;
    case MODE_CROUCH:
        mCrouchParam = param;
        break;
    case MODE_CONTROL:
        mControlParam = param;
        break;
    case MODE_CHANT:
        mChantParam = param;
        break;
    case MODE_CHASE:
        mChaseParam = param;
        break;
    case MODE_CHASE_REAR:
        mChaseRearParam = param;
        break;
    case MODE_BIRD_VIEW:
        mBirdViewParam = param;
        break;
    case MODE_FIX:
        mFixParam = param;
        Config::instance_->mUnk48C.mUnk10 = 3;
        break;
    case MODE_FIX_ROT_Y:
        if (mMode == mode) {
            mPrevMode = 0;
            mUnk808 = 0;
        }
        mFixRotYParam = param;
        break;
    }
}

// 0x8038F52C
void GameCamera::fn_8038F52C(const CharaTask* player) {
    int changed = 0;
    if (mMode != MODE_BIRD_VIEW && mMode != MODE_19) {
        if (player->GetUnk12A4_80()) {
            if (player->GetUnkC48()) {
                SetMode(MODE_SHOOT);
            } else {
                SetMode(MODE_HIDE);
            }
        } else if (player->GetUnk12A7_40()) {
            SetMode(MODE_CROUCH);
        } else if (player->GetCtrlMode() == 6) {
            switch (player->GetUnk560()) {
                case 13:
            case 33:
            case 34:
                    SetMode(MODE_CHANT);
                    break;
            case 14: {
                    float frame = player->GetModel()->GetMotionFrame(0);
                    float endFrame = player->GetModel()->GetMotionEndFrame(0);
                    Param param = mDefaultParam;
                    param.mLength *= 1.6f;
                    param.mAngleOfView *= 1.1f;
                    param.mPitch = atn::math::DegreeToRadian(25.0f);
                    mUnk46C.Start(3, param, 1.0f);
                    mUnk46C.mParam.mLength = param.mLength;
                    mUnk46C.mParam.mAngleOfView = param.mAngleOfView;
                    mUnk46C.mParam.mPitch = param.mPitch;
                    changed = 1;
                    fn_80390374();
                    StartRollBack(0, 0, -1.0f);
                    break;
                }
            case 29:
                    if (player->GetControl() && player->GetControl()->VFunc20()) {
                        SetMode(MODE_CROUCH);
                    } else {
                        SetMode(MODE_CHANT);
                    }
                    break;
            case 30:
            case 31:
                    if (player->GetSkill() && player->GetSkill()->mUnk02 == 4) {
                        fn_80390374();
                    }
                    break;
            case 11:
            case 15:
            case 16:
                    SetMode(MODE_7);
                    break;
            case 8:
            case 24:
            case 25:
            case 26:
            case 27:
            case 41:
            case 58:
            case 84:
                    fn_80390374();
                    StartRollBack(0, 1, -1.0f);
                    break;
            case 23:
                    fn_80390374();
                    if (player->GetActionMode() != 2 || !player->fn_8015EB2C()) {
                        StartRollBack(0, 0, -1.0f);
                    }
                    break;
            case 40: {
                    Param param = mDefaultParam;
                    param.mOffsetX = 0.0f;
                    mUnk46C.Start(2, param, 0.1f);
                    changed = 1;
                    fn_80390374();
                    StartRollBack(0, 0, -1.0f);
                    break;
                }
            case 4:
            case 48:
            case 50: {
                    fn_80390374();
                    const SetConfig::Unk40& config = SetConfig::GetInstance()->GetUnk40();
                    StartRollBack(0, 0, config.mUnk00);
                    break;
                }
            case 113:
            case 115:
                    SetMode(MODE_13);
                    break;
            case 76:
                    SetMode(MODE_14);
                    break;
            case 77:
                    SetMode(MODE_15);
                    break;
            case 81:
                    SetMode(MODE_20);
                    StartRollBack(1, 1, -1.0f);
                    break;
            case 110:
            case 111:
            case 112:
                    fn_80390374();
                    StartRollBack(1, 1, -1.0f);
                    break;
            case 9:
            case 10:
            case 95: {
                    Param param = mDefaultParam;
                    param.mAngleOfView *= 0.7f;
                    mUnk46C.Start(3, param, 0.1f);
                    changed = 1;
                    fn_80390374();
                    StartRollBack(0, 0, -1.0f);
                    break;
                }
            case 141: {
                    float frame = player->GetModel()->GetMotionFrame(0);
                    float endFrame = player->GetModel()->GetMotionEndFrame(0);
                    Param param = mDefaultParam;
                    if (player->GetModel()->GetMotionNo(0) == 366) {
                        float down = -atn::math::DegreeToRadian(20.0f);
                        float up = atn::math::DegreeToRadian(10.0f);
                        if (frame > 33.0f) {
                            param.mPitch += atn::Lerp(down, up, MIN(1.0f, (frame - 23.0f) / 4.0f));
                        } else if (frame > 14.0f) {
                            param.mPitch += atn::Lerp(0.0f, down, MIN(1.0f, (frame - 14.0f) / 3.0f));
                        }
                        param.mAngleOfView *= 0.7f;
                    } else if (player->GetModel()->GetMotionNo(0) == 368) {
                        float down = -atn::math::DegreeToRadian(10.0f);
                        float up = atn::math::DegreeToRadian(5.0f);
                        if (frame > 33.0f) {
                            param.mPitch += atn::Lerp(down, up, MIN(1.0f, (frame - 23.0f) / 4.0f));
                        } else if (frame > 14.0f) {
                            param.mPitch += atn::Lerp(0.0f, down, MIN(1.0f, (frame - 14.0f) / 3.0f));
                        }
                        if (frame > endFrame - 13.0f) {
                            float rate = MIN(1.0f, MAX(0.0f, (frame - (endFrame - 13.0f)) / 12.0f));
                            param.mOffsetX = atn::Lerp(-6.0f, param.mOffsetX, rate);
                            param.mOffsetRotY = atn::Lerp(-atn::math::DegreeToRadian(7.0f), param.mOffsetRotY, rate);
                        } else {
                            float rate = MAX(0.0f, MIN(1.0f, (frame - 16.0f) / 10.0f));
                            param.mOffsetX = atn::Lerp(param.mOffsetX, -6.0f, rate);
                            param.mOffsetRotY = atn::Lerp(param.mOffsetRotY, -atn::math::DegreeToRadian(7.0f), rate);
                        }
                        param.mAngleOfView *= 0.6f;
                    } else {
                        float down = -atn::math::DegreeToRadian(15.0f);
                        float up = atn::math::DegreeToRadian(0.0f);
                        if (frame > endFrame - 10.0f) {
                            param.mLength *=
                                atn::Lerp(0.4f, 1.0f, MIN(1.0f, MAX(0.0f, (frame - (endFrame - 10.0f)) / 9.0f)));
                            param.mPitch = atn::Lerp(mUnk46C.mParam.mPitch, param.mPitch,
                                                     MIN(1.0f, (frame - (endFrame - 10.0f)) / 6.0f));
                        } else if (frame > 33.0f) {
                            param.mPitch += atn::Lerp(down, up, MIN(1.0f, (frame - 23.0f) / 4.0f));
                            param.mLength *= atn::Lerp(0.8f, 0.4f, MIN(1.0f, MAX(0.0f, (frame - 33.0f) / 5.0f)));
                        } else {
                            param.mPitch += atn::Lerp(0.0f, down, MIN(1.0f, MAX(0.0f, (frame - 14.0f) / 3.0f)));
                            param.mLength *= atn::Lerp(1.0f, 0.8f, MIN(1.0f, MAX(0.0f, frame / 5.0f)));
                        }
                    }
                    mUnk46C.Start(3, param, 0.1f);
                    mUnk46C.mParam.mPitch = MAX(-atn::math::DegreeToRadian(25.0f), param.mPitch);
                    mUnk46C.mParam.mAngleOfView = param.mAngleOfView;
                    mUnk46C.mParam.mLength = param.mLength;
                    mUnk46C.mParam.mOffsetX = param.mOffsetX;
                    mUnk46C.mParam.mOffsetRotY = param.mOffsetRotY;
                    changed = 1;
                    fn_80390374();
                    StartRollBack(0, 1, -1.0f);
                    break;
                }
            case 121: {
                    Param param = mDefaultParam;
                    param.mLength = 45.0f;
                    param.mRollSpeed = 0.3f;
                    param.mOffsetX = 25.0f;
                    param.mOffsetY = 10.0f;
                    mUnk46C.Start(3, param, 0.1f);
                    changed = 1;
                    fn_80390374();
                    break;
                }
            case 138: {
                    Param param = mDefaultParam;
                    param.mLength = 45.0f;
                    param.mRollSpeed = 0.3f;
                    param.mOffsetX = 25.0f;
                    param.mOffsetY = 10.0f;
                    mUnk46C.Start(3, param, 0.1f);
                    changed = 1;
                    fn_80390374();
                    break;
                }
            case 132: {
                    Param param = mDefaultParam;
                    if (player->GetModel()->GetMotionFrame(0) < 22.0f) {
                        param.mLength *= 0.6f;
                    } else if (player->GetModel()->GetMotionFrame(0) > 41.0f) {
                        param.mLength *= MAX(1.0f, 1.2f - 0.03f * (player->GetModel()->GetMotionFrame(0) - 41.0f));
                    } else {
                        param.mLength *= MIN(1.2f, 0.6f + 0.15f * (player->GetModel()->GetMotionFrame(0) - 22.0f));
                    }
                    mUnk46C.Start(3, param, 0.1f);
                    mUnk46C.mParam.mLength = param.mLength;
                    mUnk46C.mParam.mOffsetX = param.mOffsetX;
                    changed = 1;
                    fn_80390374();
                    StartRollBack(0, 0, -1.0f);
                    break;
                }
            case 139: {
                    Param param = mDefaultParam;
                    if (player->GetModel()->GetMotionFrame(0) > player->GetModel()->GetMotionEndFrame(0) - 8.0f) {
                        param.mLength *= atn::Lerp(
                            0.6f, 1.0f, MIN(1.0f, (player->GetModel()->GetMotionFrame(0) - (player->GetModel()->GetMotionEndFrame(0) - 8.0f)) / 8.0f));
                    } else {
                        param.mLength *= 0.6f;
                    }
                    mUnk46C.Start(3, param, 0.1f);
                    mUnk46C.mParam.mLength = param.mLength;
                    mUnk46C.mParam.mOffsetX = param.mOffsetX;
                    changed = 1;
                    fn_80390374();
                    StartRollBack(0, 0, -1.0f);
                    break;
                }
            case 129:
                    break;
                default:
                    fn_80390374();
                    break;
            }
        } else if (TownTask::GetInstance() && Config::GetInstance()->GetKeyInput().fn_801240B4(0x24)) {
            SetMode(MODE_CHASE_REAR);
        } else if (ChaseManager::GetInstance() && ChaseManager::GetInstance()->fn_803903CC()) {
            SetMode(MODE_CHASE);
        } else if (GameTask::GetInstance() && GameTask::GetInstance()->GetScene()) {
            const gs::CameraBox* box = GameTask::GetInstance()->GetScene()->fn_803C2048(player);
            if (box) {
                if (box->mUnk2C == 1) {
                    SetMode(MODE_FIX);
                } else if (box->mUnk2C == 2) {
                    SetMode(MODE_FIX_ROT_Y);
                } else {
                    fn_80390374();
                }
            } else {
                fn_80390374();
            }
        } else {
            fn_80390374();
        }
    }
    if (!changed && mUnk46C.mState != 4) {
        mUnk46C.End();
    }
}

// 0x80390374
void GameCamera::fn_80390374() {
    SetMode(mUnk804);
}

// 0x803903E0
void GameCamera::fn_803903E0(const atn::Vector3& target, float rotationY, int arg2) {
    mUnk8A4 = target;
    mUnk8A0 = rotationY;
    mUnk8CC = arg2;
    mUnk8BC = target;
    mUnk8C8 = target.y;

    atn::Vector3 center = GetBirdViewCenter(target);
    atn::Vector3 offset = mUnk8A4 - center;
    offset.y = 0.0f;
    offset.Set(0.0f, 0.0f, offset.fn_8000D3A4());
    offset.fn_80011410(atn::RotMatrix('y', -mUnk8A0));
    atn::Vector3 newPosition = center + offset;
    newPosition.y = mUnk8A4.y;
    mUnk8A4 = newPosition;

    if (mUnk8CC) {
        mUnk8CC = 0;
        if (HasCeiling()) {
            float radius = Config::instance_->mUnk08C;
            atn::Vector3 from = GetBirdViewCenter(mUnk8A4);

            // Leaves a wall: looks for the nearest one in eight directions.
            bool found = false;
            float minLength = 1e16f;
            atn::ColliEntry nearest;
            for (int i = 0; i < 8; i++) {
                atn::Vector3 direction(0.0f, 0.0f, 30.0f);
                direction.fn_80011410(atn::RotMatrix('y', i * atn::math::DegreeToRadian(45.0f)));
                atn::ColliEntry entry;
                atn::ColliEntry other;
                const atn::Vector3& position = mUnk8A4;
                atn::Vector3 start = position;
                atn::Vector3 end = position + direction;
                if (lbl_8087EE98->fn_8004ED34(&entry, end, start, 0x8000000, 0, 0)) {
                    int hit = lbl_8087EE98->fn_8004ED34(&other, start, end, 0x8000000, 0, 0);
                    float otherLength = (other.mUnk04 - start).fn_8000D3A4();
                    float length = (entry.mUnk04 - start).fn_8000D3A4();
                    if (!hit || length < otherLength - 1.0f) {
                        found = true;
                        if (minLength > length) {
                            minLength = length;
                            nearest = entry;
                        }
                    }
                }
            }
            if (found) {
                atn::Vector3 move = mUnk8A4 - from;
                move.y = 0.0f;
                mUnk8A4 = nearest.mUnk04 + nearest.mUnk28 * radius + move;
            }
        }
    }
}

// 0x80390A88
void GameCamera::fn_80390A88() {
    if (!mUnk8E0) {
        return;
    }
    atn::Vector3 move;
    move.x = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    move.y = 0.0f;
    move.z = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    if (atn::fn_80011220(move.x) < 0.3f) {
        move.x = 0.0f;
    }
    if (atn::fn_80011220(move.z) < 0.3f) {
        move.z = 0.0f;
    }

    int limited = lbl_8087F9F8->mUnkA70 == 0;
    float radius = Config::instance_->mUnk08C;
    atn::Vector3 position = GetBirdViewCenter(mUnk8A4);
    if (lbl_8087F9F8 && lbl_8087F9F8->mUnkA70) {
        TacView::Unk48 target = lbl_8087F9F8->mUnk48;
        if (lbl_8087F9F8->mUnk15D8.mUnk00 == 1) {
            limited = 1;
        }
        lbl_8087F9F8->fn_805AA950(mUnk8A4, move, limited, mUnk8D4);
        if (mUnk8D4) {
            mUnk8D4 = 0;
        }
    }
    move.fn_80011410(atn::RotMatrix('y', -mUnk8A0));
    move *= Config::instance_->mUnk064;

    if (limited) {
        // Stays near the center.
        float minimum = 0.001f;
        float maximum = mUnk8E8 ? 800.0f : 400.0f;
        if (mUnk8E8) {
            maximum *= 2.0f;
        }
        int enable = 1;
        atn::Vector3 center = mUnk8BC;
        if (lbl_8087F9F8->mUnk15D8.mUnk00 == 1) {
            if (!lbl_8087F9F8->IsUnk15A8()) {
                minimum = 0.001f;
                maximum = lbl_8087F9F8->mUnk15D8.mUnk15 ? 600.0f : 200.0f;
                center = lbl_8087F9F8->mUnk15D8.mUnk04;
            } else {
                enable = 0;
            }
        }
        if (enable) {
            atn::Vector3 next = mUnk8A4;
            atn::Vector3 direction = move;
            atn::Vector3 offset(next.x + move.x - center.x, next.y + move.y - center.y, next.z + move.z - center.z);
            if (offset.fn_8000D3A4() > 0.0f) {
                next += move;
            } else {
                direction = next + direction - center;
                direction.y = 0.0f;
                if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                    direction.fn_800F7FF0();
                }
                next = direction * (0.00001f + minimum) + center;
            }
            direction = next - center;
            if (maximum < direction.fn_8000D3A4()) {
                direction.fn_800F7FF0();
                next = center + direction * maximum;
            }
            next.y = MAX(center.y - 10.0f, MIN(10.0f + center.y, next.y));
            position = GetBirdViewCenter(mUnk8A4);
            move = next - position;
            move.y = 0.0f;
        }
    }

    unsigned int mask = 0x80000008;
    if (HasCeiling()) {
        mask = 0x8000000;
        position.y += mUnk8C8 - mUnk8A4.y;
        move.y += 0.5f * -radius;
    }
    if (limited) {
        if (lbl_8087F9F8 && lbl_8087F9F8->IsUnk15A8()) {
            lbl_8087F9F8->fn_805AA830(mUnk8A4);
        } else {
            atn::ColliEntry entry;
            if (HasCeiling()) {
                int count = 0;
                int baseY = HasUnk15AC() ? lbl_8087F9F8->mUnk15D8.mUnk04.y : mUnk8BC.y;
                do {
                    if (lbl_8087EE98->fn_8004D388(&entry, position, move, radius, mask, 0, -1)) {
                        atn::Vector3 hitMove = entry.mPosition - position;
                        if (entry.mPosition.y - baseY > 20.0f) {
                            // A step that is too high, looks for the wall.
                            atn::Vector3 start = entry.mPosition;
                            atn::Vector3 end = entry.mPosition;
                            end.y -= 2.0f * radius;
                            count++;
                            if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, -1) &&
                                entry.mUnk28.x * entry.mUnk28.x + entry.mUnk28.z * entry.mUnk28.z > 0.001f &&
                                move.x * move.x + move.z * move.z > 0.001f) {
                                atn::Vector3 side(-entry.mUnk28.x, 0.0f, -entry.mUnk28.z);
                                side.fn_800F7FF0();
                                move.y = 0.0f;
                                move -= side * side.fn_801A03E8(move);
                                move.y = 0.2f * -radius;
                            } else {
                                move *= 0.5f;
                            }
                        } else {
                            mUnk8C8 += hitMove.y;
                            if (mUnk8C8 < mUnk8A4.y) {
                                mUnk8C8 = mUnk8A4.y;
                            }
                            hitMove.y = 0.0f;
                            mUnk8A4 += hitMove;
                            break;
                        }
                    } else {
                        move.y = 0.0f;
                        mUnk8A4 += move;
                        break;
                    }
                    position = mUnk8A4;
                    position.y = mUnk8C8 + radius;
                } while (count < 3);
            } else {
                lbl_8087EE98->fn_8004D388(&entry, position, move, radius, mask, 0, 0);
                atn::Vector3 hitMove = entry.mPosition - position;
                hitMove.y = 0.0f;
                mUnk8A4 += hitMove;
            }
        }
    } else if (lbl_8087F9F8->mUnk48.mUnk00 == 0) {
        mUnk8A4 += (lbl_8087F9F8->mUnk48.mUnk04->vfunc48() - mUnk8A4) * 0.2f;
    } else if (lbl_8087F9F8->mUnk48.mUnk00 == 1) {
        mUnk8A4 += (lbl_8087F9F8->mUnk48.mUnk08->mPosition - mUnk8A4) * 0.2f;
    }

    float turn = 0.0f;
    if (atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0)) {
        float stick = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_2, 0);
        if (atn::fn_80011220(stick) < 0.3f) {
            stick = 0.0f;
        }
        turn = stick * -atn::math::DegreeToRadian(5.0f);
    }
    if (!lbl_8087F9F8 || !lbl_8087F9F8->mUnkA70 || lbl_8087F9F8->mUnkA78) {
        if (atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
            turn -= atn::math::DegreeToRadian(5.0f);
        }
        if (atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
            turn += atn::math::DegreeToRadian(5.0f);
        }
        if (atn::fn_80011220(turn) > 0.001f) {
            mUnk8A0 = atn::NormalizeAngle(turn + mUnk8A0);
        }
    }
}

// 0x803918EC
void GameCamera::fn_803918EC() {
    if (mUnk8F4) {
        atn::Vector3 position = mUnk1F4.mPosition;
        atn::Vector3 direction = mUnk1F4.fn_80383728();
        atn::Vector3 up = mUnk1F4.mUpVector;
        float length = mUnk1F4.mUnk4C;
        float rate = mUnk8FC;
        if (SetConfig::instance_ && (SetConfig::instance_->mUnk40.mUnk10 & 0x10) != 0x10) {
            rate = 0.0f;
        }

        const atn::XSCameraAnimation* anim = fn_805BDCC0(mUnk8F4, 0);
        if (mUnk8F8 >= anim->GetEndFrame()) {
            mUnk8F8 = 0.0f;
        }

        atn::Vector3 rotation = anim->GetRotation(mUnk8F8);
        rotation.x = atn::math::DegreeToRadian(rotation.x);
        rotation.y = atn::math::DegreeToRadian(rotation.y);
        rotation.z = atn::math::DegreeToRadian(rotation.z);
        rotation *= rate;
        up.fn_80011410(atn::EulerMatrix(rotation));

        rotation += atn::fn_80011034(direction);
        atn::Vector3 front(0.0f, 0.0f, 1.0f);
        front.fn_80011410(atn::EulerMatrix(rotation.x, rotation.y, 0.0f));
        direction = front;
        direction.fn_800F7FF0();

        atn::Vector3 offset = anim->GetPosition(mUnk8F8) * rate;
        offset.fn_80011410(atn::RotMatrix('y', rotation.y));
        position += offset;
        atn::Vector3 target = position + direction * length;
        mUnk1F4.SetPosition(position);
        mUnk1F4.SetTarget(target);
        mUnk1F4.SetUpVector(up);
        mUnk8F8 += 1.0f;
    }
}

// 0x803920C8
void GameCamera::fn_803920C8() {
    if (mShake.IsActive()) {
        atn::Vector3 target = mUnk1F4.mTarget;
        atn::Vector3 direction = mUnk1F4.fn_80383728();
        atn::Vector3 offset = mShake.fn_803933F4();
        offset.fn_80011410(atn::RotMatrix('y', atn::fn_80011034(direction).y));
        target += offset;
        mUnk1F4.SetTarget(target);
    }
}

// 0x80392510
void GameCamera::fn_80392510() {
    mUnk1F4.SetTarget(mAttention.UpdateTarget(mUnk1F4.GetTarget()));
    mUnk1F4.SetAngleOfView(mAttention.UpdateAngleOfView(mUnk1F4.GetAngleOfView()));
}

// 0x803928C0
void GameCamera::fn_803928C0() {
    mUnk1F4.SetPosition(mUnk1F4.GetPosition() + mProgramOffset.mPosition);
    mUnk1F4.SetTarget(mUnk1F4.GetTarget() + mProgramOffset.mTarget);
    mUnk1F4.SetAngleOfView(mUnk1F4.GetAngleOfView() + mProgramOffset.mUnk18);
}

// 0x80392964
void GameCamera::fn_80392964(int swing, int shake, int attention, int move) {
    mUnk1F4 = mCamera;
    if (attention) {
        fn_80392510();
    }
    if (move) {
        fn_80392FE8();
    }
    if (swing) {
        fn_803918EC();
    }
    if (shake) {
        fn_803920C8();
    }
    fn_803928C0();
    mUnk1F4.CalcMatrix();
    atn::RenderManager::GetInstance()->SetCamera(mUnk1F4);
}

// 0x80392C94
void GameCamera::fn_80392C94(BackupMode& backup) const {
    backup.mMode = mMode;
    backup.mPrevMode = mPrevMode;
    backup.mUnk08 = mUnk808;
    backup.mPosition = mBackupParam.mPosition;
    backup.mTarget = mBackupParam.mTarget;
    backup.mUnk24 = mBackupParam.mUnk24;
}

// 0x80392CE0
void GameCamera::fn_80392CE0(const BackupMode& backup) {
    mMode = backup.mMode;
    mPrevMode = backup.mPrevMode;
    mUnk808 = backup.mUnk08;
    mBackupParam.mPosition = backup.mPosition;
    mBackupParam.mTarget = backup.mTarget;
    mBackupParam.mUnk24 = backup.mUnk24;
}

// 0x80392D2C
void GameCamera::fn_80392D2C(const atn::Camera& camera, float speed) {
    mUnkA20 = camera;
    mUnkC14 = 1.0f;
    mUnkC18 = speed;
}

// 0x80392FE8
void GameCamera::fn_80392FE8() {
    if (mUnkC14 > 0.0f) {
        atn::Vector3 position = atn::Lerp(mUnk1F4.GetPosition(), mUnkA20.GetPosition(), mUnkC14);
        atn::Vector3 target = atn::Lerp(mUnk1F4.GetTarget(), mUnkA20.GetTarget(), mUnkC14);
        atn::Vector3 up = atn::Lerp(mUnk1F4.GetUpVector(), mUnkA20.GetUpVector(), mUnkC14);
        float angle = atn::Lerp(mUnk1F4.GetAngleOfView(), mUnkA20.GetAngleOfView(), mUnkC14);
        up.fn_800F7FF0();
        mUnk1F4.SetPosition(position);
        mUnk1F4.SetTarget(target);
        mUnk1F4.SetUpVector(up);
        mUnk1F4.SetAngleOfView(angle);
        mUnkC14 -= mUnkC18;
    }
}

// 0x8039328C
void GameCamera::fn_8039328C() {
    if (mDrawDebugInfo) {
        atn::DrawHelper* helper = atn::DrawHelper::instance_;
        char text[256];
        sprintf(text, "pos    (%4.2f, %4.2f, %4.2f)", mCamera.mPosition.x, mCamera.mPosition.y, mCamera.mPosition.z);
        helper->DrawFont(40.0f, 20.0f, 0.0f, 16.0f, 16.0f, text, 0xFFFFFFFF, false, 0, 0.0f, false);
        sprintf(text, "target (%4.2f, %4.2f, %4.2f)", mCamera.mTarget.x, mCamera.mTarget.y, mCamera.mTarget.z);
        helper->DrawFont(40.0f, 36.0f, 0.0f, 16.0f, 16.0f, text, 0xFFFFFFFF, false, 0, 0.0f, false);
        if (mMode == MODE_BIRD_VIEW) {
            helper->DrawLineSphere(mUnk8A4, Config::instance_->mUnk08C, 0.0f, 0xFFFFFF00);
        }
    }
}

// 0x803933A4
void GameCamera::fn_803933A4() {
    mTarget = 0;
    mAttention.mEnable = false;
    mAttention.mTime = 0;
    mUnk858 = 0;
    mUnk838 = 0;
    mUnk46C.mState = 0;
    SetShake(0, 0.0f, 0.0f);
    mUnkC20 = 0;
    mUnkC84 = 0;
}

// 0x803933F4
atn::Vector3 GameCamera::Shake::fn_803933F4() const {
    atn::Vector3 offset(2.0f * mX * RANDOM_RATE() - mX, 0.7f * mY + 0.3f * mY * RANDOM_RATE(), 0.0f);
    if (mUnk00 % 2 == 0) {
        offset = -offset;
    }
    offset *= (float)(mFrame - mUnk00) / mFrame;
    return offset;
}
