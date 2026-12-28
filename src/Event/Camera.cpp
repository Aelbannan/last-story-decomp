#include "Event/Camera.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "Config.h"
#include "Event/Actor.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "Random.h"
#include "SetConfig.h"
#include "atn/Model.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/ModelBase.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SoundManager.h"
#include "atn/XSCAObject.h"
#include "atn/XSCameraAnimation.h"

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif


namespace Event {

// These two keep the first value if both are equal, unlike the macros. The names are descriptive.
static inline float Min(float a, float b) {
    return a <= b ? a : b;
}

static inline float Max(float a, float b) {
    return a >= b ? a : b;
}

// One of the steps from a value to another one that are left. The names are descriptive.
template <typename T>
static inline T Step(const T& from, const T& to, float count) {
    if (count <= 0.0f) {
        return to;
    }
    return from + (to - from) / count;
}

// The names of the next two are descriptive too.
static inline float GetSquareDistanceXZ(const atn::Vector3& a, const atn::Vector3& b) {
    float x = a.x - b.x;
    float z = a.z - b.z;
    return x * x + z * z;
}

static inline float GetDistanceXZ(const atn::Vector3& a, const atn::Vector3& b) {
    return sqrt(GetSquareDistanceXZ(a, b));
}

// 0x80112220: splits a value into its amount and its sign.
void fn_80112220(const float& value, float& amount, float& sign) {
    sign = value > 0.0f ? 1.0f : -1.0f;
    amount = fabsf(value);
}

// 0x80112254
Camera::Camera() : mUnk274(0.0f, 0.0f, 1.0f), mPositionPath(0, "", 0), mTargetPath(0, "", 0) {
    mUnk638 = 0.0f;
    mUnk63C = -1.0f;
    mNewPosition = lbl_807C7030;
    mNewTarget = lbl_807C7030;
    mRotation = lbl_807C7030;
    mRotationLimit = lbl_807C7030;
    mNewRoll = 0.0f;
    mMode = 0;
    mUnk1F8 = 0;
    mInterpolation = 0;
    mInterpolationFrames = 0;
    mNextInterpolation = 0;
    mNextInterpolationFrames = 0;
    mInterpolationTime = 0.0f;
    mShakeTime = -1.0f;
    mUnk3F0 = lbl_807C7030;
    mUnk1FC = atn::math::DegreeToRadian(60.0f);
    mUnk200 = 0.05f;
    SetPosition(200.0f, 200.0f, 200.0f);
    SetTarget(0.0f, 0.0f, 0.0f);
    fn_80112840();
    mInterpolationCurve = -1;
    mPathCurve = -1;
    mUnk640 = 0;
}

// 0x80112784
void Camera::fn_80112784() {
    mMode = 0;
    fn_80112840();
    mAnimation.mFile = 0;
    mAnimation.mSpeed = 1.0f;
    mAnimation.mPositionScale = 1.0f;
    mAnimation.mRotationScale = 1.0f;
    mAnimation.mFrame = 0.0f;
    mAnimation.mIsAbsolute = 0;
    mShakeTime = -1.0f;
    mUnk1F8Bit29 = 0;
}

// 0x80112840
void Camera::fn_80112840() {
    if (atn::GraphicsDevice::instance_ != 0) {
        SetAspectRate(atn::GraphicsDevice::instance_->GetAspect());
    }
    if (atn::RenderConfig::instance_ != 0) {
        SetNearClip(atn::RenderConfig::instance_->mCameraNearClip);
        SetFarClip(atn::RenderConfig::instance_->mCameraFarClip);
    }
    SetAngleOfView(mUnk1FC);
    mUnk644.x = mUnk644.y = mUnk644.z = 0.0f;
    mUnk650.x = mUnk650.y = mUnk650.z = 0.0f;
}

// 0x801128C4
void Camera::fn_801128C4(int reset) {
    mInterpolationTime = 0.0f;
    mInterpolation = mNextInterpolation;
    mInterpolationFrames = mNextInterpolationFrames;
    mNextInterpolation = 0;
    mNextInterpolationFrames = 0;
    mUnk1F8Bit31 = 0;
    if (reset) {
        mRotation = lbl_807C7030;
    }
}

// 0x80112918
void Camera::fn_80112918(int type, int frames, int curve) {
    mNextInterpolation = type;
    mNextInterpolationFrames = frames;
    mInterpolationCurve = Manager::s_Instance->fn_8048B3B8(curve);
}

// Inlined in 0x801157DC. It stands here because the game has GetTarget and SetTarget of atn::Camera at this place
// (0x80112958, 0x80112960).
void Camera::FollowTarget(const atn::Vector3& target) {
    if (mUnk1F8Bit29 == 1) {
        atn::Vector3 from = GetTarget();
        atn::Vector3 to = target;
        atn::Vector3 direction = to - from;
        float length = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
        direction *= length * mFollowTarget;
        SetTarget(from + direction);
    } else {
        SetTarget(target);
    }
}

// 0x80112974
void Camera::fn_80112974(float rate, float b, int enable) {
    mUnk1F8Bit29 = enable != 0;
    mUnk3A4 = lbl_807C7030;
    mFollowTarget = rate;
    mUnk3B4 = b;
}

// 0x801129B4
void Camera::fn_801129B4() {
    mMode = 0;
}

// 0x801129C0
void Camera::fn_801129C0(float rate) {
    mPathRate = MAX(0.0f, MIN(1.0f, rate));
}

// 0x80112A00
atn::Vector3 Camera::Place::GetPosition(float rate) const {
    if (mPath != 0) {
        return mPath->fn_80548570(rate);
    }
    const atn::Model* model = mActor->fn_80012A1C();
    const atn::Matrix3x4* matrix = model != 0 ? model->fn_80012C3C(mNodeId) : 0;
    atn::Vector3 position;
    if (matrix != 0) {
        position = atn::GetTranslation(*matrix);
    } else {
        position = mActor->fn_80010374();
    }
    atn::Vector3 offset = mOffset;
    offset.fn_80011410(atn::RotMatrix('y', mActor->fn_80010B68().y));
    return position + offset;
}

// 0x80112B64
void Camera::fn_80112B64(atn::Vector3 position, Path path, int keep) {
    Sequence* sequence = Manager::GetInstance()->fn_80112F54();
    if (sequence == 0) {
        return;
    }
    if (!keep) {
        int count = path.mPoints.size();
        for (int i = 0; i < count; i++) {
            path.fn_80547EA4(&path.mPoints[0]);
        }
    }
    path.mOwner = sequence;
    Point point;
    point.mPosition = position;
    point.mUnk0C = 0.0f;
    path.AddPoint(point);
    if ((int)path.mPoints.size() > 2) {
        path.fn_80547EA4(&path.mPoints[0]);
    }
}

// 0x80112F5C
void Camera::fn_80112F5C(const Place& position, const Place& target, int reset, int keep, int curve, float roll) {
    fn_801128C4(reset);
    mPathCurve = Manager::GetInstance()->fn_8048B048(curve);
    mMode = 1;
    mPositionPlace = position;
    mTargetPlace = target;
    fn_80112B64(mPositionPlace.GetPosition(0.0f), mPositionPath, keep);
    fn_80112B64(mTargetPlace.GetPosition(0.0f), mTargetPath, keep);
    mPathRate = 0.0f;
    float rate = Manager::GetInstance()->fn_8048BCA4(mPathCurve, mPathRate);
    mNewPosition = mPositionPlace.GetPosition(rate);
    mNewTarget = mTargetPlace.GetPosition(rate);
    mNewRoll = roll;
    mUnk234 = GetTarget();
    if (Manager::GetInstance()->fn_801130F4()) {
        fn_801162A4(0);
    }
}

// 0x8011375C
void Camera::fn_8011375C(const Place& position, int reset, float limitX, float limitY, float speed) {
    fn_801128C4(reset);
    mMode = 2;
    mPositionPlace = position;
    mNewPosition = mPositionPlace.GetPosition(0.0f);
    if (limitX > atn::math::DegreeToRadian(89.0f)) {
        limitX = atn::math::DegreeToRadian(89.0f);
    }
    mRotationLimit = atn::Vector3(limitX, limitY, 0.0f);
    mUnk200 = speed;
    if (Manager::s_Instance->mSkip) {
        fn_801162A4(0);
    }
}

// 0x801139E4
void Camera::fn_801139E4(const Place& target, int reset, float distance, float roll) {
    fn_801128C4(reset);
    mMode = 3;
    mTargetPlace = target;
    mNewTarget = mTargetPlace.GetPosition(0.0f);
    mNewPosition = mNewTarget + (GetPosition() - mNewTarget).GetNormalize() * distance;
    mNewRoll = roll;
    if (Manager::s_Instance->mSkip) {
        fn_801162A4(0);
    }
}

// 0x80113CD4
void Camera::fn_80113CD4(const Place& position, const Place& target, int curve, int reset, float roll) {
    fn_801128C4(reset);
    mPathCurve = Manager::s_Instance->fn_8048B048(curve);
    mMode = 4;
    mPathRate = 0.0f;
    float rate = Manager::s_Instance->fn_8048BCA4(mPathCurve, mPathRate);
    mPositionPlace = position;
    mNewPosition = mPositionPlace.GetPosition(rate);
    mTargetPlace = target;
    mNewTarget = mTargetPlace.GetPosition(rate);
    mNewRoll = roll;
    if (Manager::s_Instance->mSkip) {
        fn_801162A4(0);
    }
}

// 0x801140A0
void Camera::fn_801140A0(Path* path, const Place& target, int curve, int reset, float speed, float start, float roll) {
    fn_801128C4(reset);
    mPathCurve = Manager::s_Instance->fn_8048B048(curve);
    mMode = 5;
    mPathSpeed = speed;
    mPathRate = start;
    float rate = Manager::s_Instance->fn_8048BCA4(mPathCurve, mPathRate);
    mPositionPlace.mPath = path;
    mNewPosition = mPositionPlace.GetPosition(rate);
    mTargetPlace = target;
    mNewTarget = mTargetPlace.GetPosition(rate);
    mNewRoll = roll;
    if (Manager::s_Instance->mSkip) {
        fn_801162A4(0);
    }
}

// 0x80114468
void Camera::fn_80114468() {
    mFocus.mEnabled = 0;
    atn::RenderConfig::instance_->mDof.mEnabled = 0;
}

// 0x8011447C
void Camera::fn_8011447C(int frames, int clearFar, float a, float b, float c, float d, float e, float f) {
    mFocus.mEnabled = 1;
    mFocus.mUnk04 = a;
    mFocus.mUnk08 = b;
    mFocus.mUnk0C = c;
    mFocus.mUnk10 = d;
    mFocus.mUnk14 = e;
    mFocus.mUnk18 = f;
    mFocus.mFrames = frames;
    mFocus.mUnk20 = clearFar;
}

// 0x801144A8
void Camera::fn_801144A8() {
    if (atn::RenderConfig::instance_ != 0 && mFocus.mEnabled != 0) {
        float rate;
        if (mFocus.mFrames > 0) {
            rate = 1.0f / mFocus.mFrames--;
        } else {
            rate = 1.0f;
        }
        atn::RenderConfig::Dof& dof = atn::RenderConfig::instance_->mDof;
        float a = dof.mUnk10;
        float b = dof.mUnk14;
        float c = dof.mUnk18;
        float d = dof.mUnk1C;
        float e = dof.mUnk2C;
        float f = dof.mUnk28;
        a = atn::Lerp(a, mFocus.mUnk04, rate);
        b = atn::Lerp(b, mFocus.mUnk08, rate);
        c = atn::Lerp(c, mFocus.mUnk0C, rate);
        d = atn::Lerp(d, mFocus.mUnk10, rate);
        e = atn::Lerp(e, mFocus.mUnk14, rate);
        f = atn::Lerp(f, mFocus.mUnk18, rate);
        float nearClip = mNearClip;
        float farClip = mFarClip;
        d = Max(nearClip, Min(farClip, d));
        c = Max(nearClip, Min(farClip, c));
        a = Max(nearClip, Min(farClip, a));
        b = Max(nearClip, Min(farClip, b));
        dof.mEnabled = 1;
        dof.mUnk10 = a;
        dof.mUnk14 = b;
        dof.mUnk18 = c;
        dof.mUnk1C = d;
        dof.mUnk2C = e;
        dof.mUnk28 = f;
        dof.mClearFar = mFocus.mUnk20;
    }
}

// 0x8011462C
void Camera::fn_8011462C(int enable, const atn::Vector3& width, const atn::Vector3& speed, float widthRandom,
                         float speedRandom) {
    if (enable) {
        mShakeTime = 0.0f;
        mUnk3F0 = lbl_807C7030;
        mCurrentShakeWidth = mShakeWidth = width;
        mShakeWidthRandom = widthRandom;
        mCurrentShakeSpeed = mShakeSpeed = speed;
        mShakeSpeedRandom = speedRandom;
    } else {
        mShakeTime = -1.0f;
    }
}

// 0x801146A4
void Camera::fn_801146A4() {
    if (-1.0f == mShakeTime) {
        return;
    }
    atn::Vector3 x;
    atn::Vector3 y;
    atn::Vector3 z;
    atn::Vector3 offset;
    atn::Vector3 position = mPosition;
    atn::Vector3 target = mTarget;
    for (int i = 0; i < 3; i++) {
        float range = mShakeWidthRandom * (0.5f * mShakeWidth[i]);
        mCurrentShakeWidth[i] += GetRandomFloat(-range, range);
        mCurrentShakeWidth[i] = Max(0.0f, Min(mShakeWidth[i], mCurrentShakeWidth[i]));
        range = mShakeSpeedRandom * (0.5f * mShakeSpeed[i]);
        mCurrentShakeSpeed[i] += GetRandomFloat(-range, range);
        mCurrentShakeSpeed[i] = Max(0.0f, Min(mShakeSpeed[i], mCurrentShakeSpeed[i]));
        float width = mCurrentShakeWidth[i];
        float speed = mCurrentShakeSpeed[i];
        offset[i] = width * sinf(mShakeTime * speed * Manager::GetInstance()->GetFrameStep());
    }
    x = atn::GetRow(GetViewMtx(), 0) * offset.x;
    y = atn::GetRow(GetViewMtx(), 1) * offset.y;
    z = atn::GetRow(GetViewMtx(), 2) * offset.z;
    offset = x + y + z;
    SetPosition(position + offset);
    SetTarget(target + offset);
    mShakeTime += 1.0;
}

// 0x80114AB4
void Camera::fn_80114AB4() {
    if (mAnimation.mFile != 0 && 0.0f != Manager::GetInstance()->GetFrameStep()) {
        float positionScale = mAnimation.mPositionScale;
        float rotationScale = mAnimation.mRotationScale;
        if (mAnimation.mBlendFrames > 0.0f) {
            float rate = mAnimation.mBlendTime / mAnimation.mBlendFrames;
            positionScale *= rate;
            rotationScale *= rate;
        } else if (mAnimation.mBlendFrames < 0.0f) {
            float rate = 1.0f - mAnimation.mBlendTime / -mAnimation.mBlendFrames;
            positionScale *= rate;
            rotationScale *= rate;
        }
        mAnimation.mBlendTime += Manager::GetInstance()->GetFrameStep() * mAnimation.mSpeed;
        if (mAnimation.mBlendTime > fabsf(mAnimation.mBlendFrames)) {
            mAnimation.mBlendFrames = 0.0f;
        }

        atn::Vector3 position = mPosition;
        atn::Vector3 target = mTarget;
        const atn::XSCameraAnimation* animation = mAnimation.mFile->GetInstance(0);
        if (mAnimation.mFrame >= animation->GetEndFrame()) {
            mAnimation.mFrame -= animation->GetEndFrame();
        }
        if (mAnimation.mIsAbsolute) {
            atn::Vector3 rotation = animation->GetRotation(mAnimation.mFrame);
            atn::fn_80243EF8(rotation);
            rotation *= rotationScale;
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            direction.fn_80011410(atn::EulerMatrix(rotation.x, rotation.y, rotation.z));
            target = position + direction;
            position = animation->GetPosition(mAnimation.mFrame) * positionScale;
        } else {
            atn::Vector3 rotation = animation->GetRotation(mAnimation.mFrame);
            atn::fn_80243EF8(rotation);
            rotation *= rotationScale;
            atn::Vector3 direction = target - position;
            direction.fn_80011410(atn::EulerMatrix(rotation.x, rotation.y, rotation.z));
            target = position + direction;
            atn::Vector3 last = animation->GetPosition(mAnimation.mFrame >= 1.0f ? mAnimation.mFrame - 1.0f : 0.0f);
            position += (animation->GetPosition(mAnimation.mFrame) - last) * positionScale;
        }
        mPosition = position;
        mTarget = target;
        mAnimation.mFrame += Manager::GetInstance()->GetFrameStep() * mAnimation.mSpeed;
    }
}

// 0x801151A4
void Camera::fn_801151A4() {
    float stick = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    if (atn::Pad::GetInstance()->fn_800A58D0(atn::Pad::PORT_0)) {
        stick += -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_3, 0);
    }
    if (SetConfig::GetInstance() && SetConfig::GetInstance()->GetUnk40().fn_801156CC()) {
        stick *= -1.0f;
    }
    stick = MIN(1.0f, MAX(-1.0f, stick));
    if (fabsf(stick) > 0.2f) {
        float amount;
        float sign;
        fn_80112220(stick, amount, sign);
        amount = (amount - 0.2f) / 0.8f;
        if (SetConfig::GetInstance()) {
            amount *= SetConfig::GetInstance()->GetUnk40().fn_801156E0();
        }
        amount *= sign * mUnk200;
        mRotation.x += amount;
        mRotation.x = atn::NormalizeAngle(mRotation.x);
        if (fabsf(mRotation.x) > mRotationLimit.x) {
            mRotation.x = mRotationLimit.x * (mRotation.x > 0.0f ? 1.0f : -1.0f);
        }
    }

    stick = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    if (atn::Pad::GetInstance()->fn_800A58D0(atn::Pad::PORT_0)) {
        stick += -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_2, 0);
    }
    if (SetConfig::GetInstance() && SetConfig::GetInstance()->GetUnk40().fn_801156F8()) {
        stick *= -1.0f;
    }
    stick = MIN(1.0f, MAX(-1.0f, stick));
    if (fabsf(stick) > 0.2f) {
        float amount;
        float sign;
        fn_80112220(stick, amount, sign);
        amount = (amount - 0.2f) / 0.8f;
        if (SetConfig::GetInstance()) {
            amount *= SetConfig::GetInstance()->GetUnk40().fn_801156E0();
        }
        amount *= sign * mUnk200;
        mRotation.y += amount;
        mRotation.y = atn::NormalizeAngle(mRotation.y);
        if (fabsf(mRotation.y) > mRotationLimit.y) {
            mRotation.y = mRotationLimit.y * (mRotation.y > 0.0f ? 1.0f : -1.0f);
        }
    }

    // The picture swings a little.
    atn::Vector3 front = mUnk274;
    front.y = 0.0f;
    front.fn_800F7FF0();
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    atn::Vector3 side = up.fn_8013C394(front);
    float swing = sinf(3.0f * atn::math::DegreeToRadian(Manager::s_Instance->mUnk1EAC % 360 - 180));
    atn::Quaternion pitch = atn::RotQuaternion(side, mRotation.x + 0.01f * swing);
    atn::Quaternion yaw = atn::RotQuaternion(up, mRotation.y);
    atn::Quaternion rotation = pitch * yaw;
    atn::Matrix3x4 matrix = atn::fn_80147A08(rotation);
    matrix.m[0][3] = lbl_807C7030.x;
    matrix.m[1][3] = lbl_807C7030.y;
    matrix.m[2][3] = lbl_807C7030.z;
    atn::Vector3 direction = mUnk274;
    direction.fn_80011410(matrix);
    direction.fn_800F7FF0();
    direction *= 50.0f;
    direction += mNewPosition;
    mNewTarget = direction;
}

// 0x80115704
void Camera::fn_80115704() {
    float stick = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    if (fabsf(stick) > 0.2f) {
        float amount;
        float sign;
        fn_80112220(stick, amount, sign);
        amount = (amount - 0.2f) / 0.8f;
        amount *= mPathSpeed * (amount * sign);
        mPathRate += amount;
    }
    mPathRate = Max(0.0f, Min(1.0f, mPathRate));
}

// 0x801157DC
void Camera::fn_801157DC() {
    if (Manager::GetInstance()->GetFrameStep() <= 0.0f) {
        return;
    }
    if (mUnk1F8Bit31) {
        FollowTarget(mNewTarget);
        mPosition = mNewPosition;
        mRotation.z = mNewRoll;
        mInterpolationTime = mInterpolationFrames;
        return;
    }
    float frames = mInterpolationFrames;
    float count = frames - mInterpolationTime;
    if (count <= 0.0f) {
        FollowTarget(mNewTarget);
        mPosition = mNewPosition;
        mRotation.z = mNewRoll;
    } else {
        float rate = Manager::s_Instance->fn_8048BD04(mInterpolationCurve, 1.0f - count / frames);
        float pathRate = 1.0f - count / frames;
        count = frames - rate * frames;
        // Not used, but the function computes and compares it.
        pathRate = Manager::s_Instance->fn_8048BCA4(mPathCurve, pathRate);
        float pathCount = frames - pathRate * frames;
        count /= Manager::GetInstance()->GetFrameStep();
        pathCount /= Manager::GetInstance()->GetFrameStep();
        if (count <= 1.0f) {
            count = 0.0f;
        }
        if (pathCount <= 1.0f) {
            pathCount = 0.0f;
        }
        atn::Vector3 target = Step(mTarget, mNewTarget, count);
        FollowTarget(target);
        atn::Vector3 position;
        if (mInterpolation == 3) {
            // Around the target.
            float oldLength = GetDistanceXZ(mPosition, mTarget);
            float newLength = GetDistanceXZ(mNewPosition, mNewTarget);
            float length = Step(oldLength, newLength, count);
            atn::Vector3 from = mPosition - mTarget;
            from.y = 0.0f;
            from.fn_800F7FF0();
            atn::Vector3 to = mNewPosition - mNewTarget;
            to.y = 0.0f;
            to.fn_800F7FF0();
            float oldAngle = atan2f(from.z, from.x);
            float newAngle = atan2f(to.z, to.x);
            float angle = Step(oldAngle, newAngle, count);
            float height = Step(mPosition.y, mNewPosition.y, count);
            position.x = cosf(angle);
            position.y = 0.0f;
            position.z = sinf(angle);
            position.x *= length;
            position.z *= length;
            position.y = height;
            position.x += target.x;
            position.z += target.z;
        } else if (mInterpolation == 2) {
            float oldLength = GetDistanceXZ(mPosition, mTarget);
            float newLength = GetDistanceXZ(mNewPosition, mNewTarget);
            float length = Step(oldLength, newLength, count);
            float height = Step(mPosition.y, mNewPosition.y, count);
            position = Step(mTarget + (mPosition - mTarget).GetNormalize(),
                            mNewTarget + (mNewPosition - mNewTarget).GetNormalize(), count);
            position = position - target;
            position.y = 0.0f;
            position.fn_800F7FF0();
            position.x *= length;
            position.z *= length;
            position.y = height;
            position.x += target.x;
            position.z += target.z;
        } else {
            position = Step(mPosition, mNewPosition, count);
        }
        mPosition = position;
        mRotation.z = Step(mRotation.z, mNewRoll, count);
        mInterpolationTime += Manager::GetInstance()->GetFrameStep();
    }
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    atn::Vector3 direction = mTarget - mPosition;
    if (!(fabsf(direction.GetSquareLength()) < FLT_EPSILON)) {
        up.fn_80011410(atn::RotMatrix(direction, mRotation.z));
    }
    mUpVector = up;
}

// 0x801162A4
void Camera::fn_801162A4(int active) {
    int isFree = 0;
    if (Manager::GetInstance()->fn_80112F54() && Manager::GetInstance()->fn_80112F54()->fn_80116B98()) {
        isFree = 1;
    }
    switch (mMode) {
    case 0:
        return;
    case 1: {
        float rate = Manager::GetInstance()->fn_8048BCA4(mPathCurve, mPathRate);
        mNewPosition = mPositionPlace.GetPosition(rate);
        mNewTarget = mTargetPlace.GetPosition(rate);
        fn_801157DC();
        break;
    }
    case 3:
        mNewTarget = mTargetPlace.GetPosition(0.0f);
        fn_801157DC();
        break;
    case 2:
        if (0.0f == mUnk274.GetSquareLength()) {
            mUnk274.z = 1.0f;
        }
    case 6:
        mNewPosition = mPositionPlace.GetPosition(0.0f);
        fn_801151A4();
        fn_801157DC();
        isFree = 0;
        break;
    case 5:
        fn_80115704();
        isFree = 0;
    case 4: {
        float rate = Manager::GetInstance()->fn_8048BCA4(mPathCurve, mPathRate);
        mNewPosition = mPositionPlace.GetPosition(rate);
        mNewTarget = mTargetPlace.GetPosition(rate);
        fn_801157DC();
        break;
    }
    }
    fn_80114AB4();
    fn_801146A4();
    fn_801144A8();

    // The player looks around: the target and the angle of view are changed for this picture only.
    atn::Vector3 oldTarget(GetTarget());
    float oldAngle = GetAngleOfView();
    float sign;
    float x = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    if (atn::Pad::GetInstance()->fn_800A58D0(atn::Pad::PORT_0)) {
        x += -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_2, 0);
    }
    if (SetConfig::GetInstance() && SetConfig::GetInstance()->GetUnk40().fn_801156F8()) {
        x *= -1.0f;
    }
    x = MIN(1.0f, MAX(-1.0f, x));
    if (atn::fn_80011220(x) > 0.2f) {
        fn_80112220(x, x, sign);
        x = (x - 0.2f) / 0.8f;
        if (SetConfig::GetInstance()) {
            x *= SetConfig::GetInstance()->GetUnk40().fn_801156E0();
        }
        x *= sign;
    }
    float y = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    if (atn::Pad::GetInstance()->fn_800A58D0(atn::Pad::PORT_0)) {
        y += -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_3, 0);
    }
    if (SetConfig::GetInstance() && SetConfig::GetInstance()->GetUnk40().fn_801156CC()) {
        y *= -1.0f;
    }
    y = MIN(1.0f, MAX(-1.0f, y));
    if (atn::fn_80011220(y) > 0.2f) {
        fn_80112220(y, y, sign);
        y = (y - 0.2f) / 0.8f;
        if (SetConfig::GetInstance()) {
            y *= SetConfig::GetInstance()->GetUnk40().fn_801156E0();
        }
        y *= sign;
    }
    float zoom = 0.0f;
    if (Config::GetInstance()->GetKeyInput().fn_801240B4(7)) {
        zoom = 1.0f;
    }
    mUnk644.x += 0.075f * (x - mUnk644.x);
    mUnk644.y += 0.075f * (y - mUnk644.y);
    mUnk644.z += 0.075f * (zoom - mUnk644.z);
    if (isFree) {
        atn::Vector2 angle;
        float rate = atn::Lerp(0.2f, 1.0f,
                               MAX(0.0f, MIN(1.0f, (GetAngleOfView() - atn::math::DegreeToRadian(15.0f)) /
                                                       atn::math::DegreeToRadian(25.0f))));
        angle.x = rate * (mUnk644.y * atn::math::DegreeToRadian(8.0f));
        angle.y = rate * (mUnk644.x * atn::math::DegreeToRadian(8.0f));
        atn::Vector3 position(GetPosition());
        atn::Vector3 target(GetTarget());
        atn::Vector3 direction = target - position;
        float length = direction.fn_8000D3A4();
        atn::Vector3 rotation = atn::fn_80011034(direction);
        rotation.x = MAX(-0.99f * ((float)M_PI / 2.0f), MIN(0.99f * ((float)M_PI / 2.0f), atn::NormalizeAngle(rotation.x + angle.x)));
        rotation.y = atn::NormalizeAngle(rotation.y + angle.y);
        target = position + atn::Vector3(0.0f, 0.0f, length).fn_8010F6FC(atn::EulerMatrix(rotation));
        SetTarget(target);
        float angleOfView = GetAngleOfView();
        fn_80116BB8(angleOfView * (1.0f - 0.5f * mUnk644.z));
    }
    if (mUnk638 < mUnk63C && mUnk63C > 0.0f) {
        mUnk638 += 1.0f;
        float rate = MIN(1.0f, mUnk638 / mUnk63C);
        SetPosition(atn::Lerp(mUnk444.GetPosition(), GetPosition(), rate));
        SetTarget(atn::Lerp(mUnk444.GetTarget(), GetTarget(), rate));
        fn_80116BB8(atn::Lerp(mUnk444.GetAngleOfView(), GetAngleOfView(), rate));
    }
    CalcMatrix();
    if (active && !fn_80116BC8()) {
        atn::RenderManager::GetInstance()->SetCamera(*this);
        if (atn::SoundManager::GetInstance()) {
            atn::Vector3 rotation(fn_80116E6C());
            rotation.y = atn::NormalizeAngle((float)M_PI + rotation.y);
            atn::Vector3 position(GetPosition());
            atn::SoundManager::GetInstance()->fn_80116E74(position, rotation);
        }
    }
    SetTarget(oldTarget);
    fn_80116BB8(oldAngle);
}

// 0x80116E7C
bool Camera::IsProcessing() const {
    return mMode != 0 && mUnk1F8Bit30 != 1;
}

}  // namespace Event
