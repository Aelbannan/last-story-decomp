// The parts of an effect that move a locator. The names of the file and of its class are descriptive.
#include "atn/EffSystem.h"
#include "atn/MatrixUtil.h"

namespace atn {
namespace eff {

// Curves of an EffectEfpParam.
enum EfpCurveKind {
    EFP_CURVE_POSITION = 0,
    EFP_CURVE_SCALE = 3,
    EFP_CURVE_COLOR = 5
};

// Bits of EffectSub::mEfpCurveFlags.
enum EfpCurveFlag {
    EFP_CURVE_FLAG_POSITION = 1,
    EFP_CURVE_FLAG_SCALE = 2,
    EFP_CURVE_FLAG_COLOR = 4
};

// 0x80237CF0, name descriptive: value of a curve at a time from 0 to 1, the same as 0x8023329C for the other elements
float CalcEfpCurve(int kind, int index, const EffectSub* sub, float time, float value, int multiply) {
    float result = 0.0f;
    const EffectCurveKey* keys = sub->mEfpCurves[index].mCurves[kind].mKeys;
    unsigned int num = sub->mEfpCurves[index].mCurves[kind].mNum;
    for (unsigned int i = 0; i < num - 1; i++) {
        const EffectCurveKey& from = keys[i];
        const EffectCurveKey& to = keys[i + 1];
        float ratio = (time - from.mTime) / (to.mTime - from.mTime);
        if (ratio >= 0.0f && ratio <= 1.0f) {
            result = ratio * (to.mValue - from.mValue) + from.mValue;
            break;
        }
    }
    if (multiply) {
        result *= 1.0f + value;
    } else {
        result += value;
    }
    return result;
}

// 0x80237DA8, name descriptive: values of an element at a time, 0 if it is not running then
int CalcEfpElement(const EffectSub* sub, const EffectEfpParam* param, float time, Vector3* position, float* scale,
                   Color* color) {
    const EffectEfpParam::Key& from = param->mKeys[0];
    const EffectEfpParam::Key& to = param->mKeys[2];
    float start = from.mFrame;
    float end = to.mFrame;
    float ratio;
    if (to.mFrame == 0) {
        ratio = 0.0f;
    } else {
        if (start >= end) {
            return 0;
        }
        ratio = (time - start) / (end - start);
        if (ratio <= 0.0f || ratio > 1.0f) {
            return 0;
        }
    }
    int index = param - sub->mEfps;
    if ((sub->mEfpCurveFlags[index] & EFP_CURVE_FLAG_POSITION) != EFP_CURVE_FLAG_POSITION) {
        position->x = ratio * (to.mPosition.x - from.mPosition.x) + from.mPosition.x;
        position->y = ratio * (to.mPosition.y - from.mPosition.y) + from.mPosition.y;
        position->z = ratio * (to.mPosition.z - from.mPosition.z) + from.mPosition.z;
    } else {
        position->x = CalcEfpCurve(EFP_CURVE_POSITION, index, sub, ratio, 0.0f, 0);
        position->y = CalcEfpCurve(EFP_CURVE_POSITION + 1, index, sub, ratio, 0.0f, 0);
        position->z = CalcEfpCurve(EFP_CURVE_POSITION + 2, index, sub, ratio, 0.0f, 0);
    }
    if ((sub->mEfpCurveFlags[index] & EFP_CURVE_FLAG_SCALE) != EFP_CURVE_FLAG_SCALE) {
        *scale = Interpolate(from.mScale, to.mScale, ratio);
    } else {
        *scale = CalcEfpCurve(EFP_CURVE_SCALE, index, sub, ratio, 0.0f, 0);
    }
    if ((sub->mEfpCurveFlags[index] & EFP_CURVE_FLAG_COLOR) != EFP_CURVE_FLAG_COLOR) {
        color->a = ratio * (to.mColor.a - from.mColor.a) + from.mColor.a;
        color->r = ratio * (to.mColor.r - from.mColor.r) + from.mColor.r;
        color->g = ratio * (to.mColor.g - from.mColor.g) + from.mColor.g;
        color->b = ratio * (to.mColor.b - from.mColor.b) + from.mColor.b;
    } else {
        color->r = CalcEfpCurve(EFP_CURVE_COLOR, index, sub, ratio, 0.0f, 0);
        color->g = CalcEfpCurve(EFP_CURVE_COLOR + 1, index, sub, ratio, 0.0f, 0);
        color->b = CalcEfpCurve(EFP_CURVE_COLOR + 2, index, sub, ratio, 0.0f, 0);
        color->a = CalcEfpCurve(EFP_CURVE_COLOR + 3, index, sub, ratio, 0.0f, 0);
    }
    if ((param->mFlags & EffectEfpParam::FLAG_NEGATIVE_COLOR) != 0) {
        color->r = -color->r;
        color->g = -color->g;
        color->b = -color->b;
        color->a = -color->a;
    }
    return 1;
}

// 0x802380D4
void NB_EFF_DIRECTOR::UpdateEfps(float step) {
    for (int i = 0; i < mEfpNum; i++) {
        mEfps[i].Update(step);
    }
}

// 0x80238148
EfpInstance::EfpInstance()
    : mSub(0), mEmitterSub(0), mId(0), mIndex(0), mTime(0.0f), mIsStopping(0), mFadeType(0), mFadeSpeed(0.0f),
      mFade(0.0f), mKey(0), mGroup(0), mInfoId(0), mFlags(0), mDirector(0), mIsPaused(0) {
    mMatrix.SetIdentity();
}

// 0x802381D8
EfpInstance::~EfpInstance() {}

// 0x80238218
void EfpInstance::Update(float step) {
    if (mSub == 0 || (mFlags & Emitter::FLAG_STOPPED) == Emitter::FLAG_STOPPED || mIsPaused != 0) {
        return;
    }
    mTime += step;
    if ((mFlags & Emitter::FLAG_HIDDEN) == Emitter::FLAG_HIDDEN) {
        return;
    }
    if (mTime > mEmitterSub->mEfps[mIndex].mKeys[2].mFrame && mEmitterSub->mEfps[mIndex].mKeys[2].mFrame != 0) {
        Clear();
        return;
    }
    Vector3 position;
    Color color;
    float scale;
    if (!CalcEfpElement(mEmitterSub, &mEmitterSub->mEfps[mIndex], mTime, &position, &scale, &color)) {
        return;
    }
    CalcWorldValues(&position, &scale, &color);
    if (mIsStopping != 0) {
        if (mFade >= 1.0f) {
            Clear();
            return;
        }
        switch (mFadeType) {
            case 0:
                scale *= 1.0f - mFade;
                break;
            case 1:
                color.r *= 1.0f - mFade;
                color.g *= 1.0f - mFade;
                color.b *= 1.0f - mFade;
                break;
        }
        mFade += mFadeSpeed;
    }
}

// 0x802383D8
int EfpInstance::Start(NB_EFF_DIRECTOR* director, const Emitter* emitter, int index) {
    if (mSub != 0) {
        return 0;
    }
    // BUG: after the test above mSub is always 0, so nothing is ever started.
    if (mSub == 0) {
        return 0;
    }
    mEmitterSub = emitter->mSub;
    mId = emitter->mId;
    mKind = director->mKind;
    mLocator = emitter->mLocator;
    mMatrix = emitter->mMatrix;
    mScale = emitter->mScale;
    mSpeed = emitter->mSpeed;
    mIndex = index;
    mTime = 0.0f;
    mIsStopping = 0;
    mFlags = 0;
    mIsPaused = 0;
    Vector3 position;
    Color color;
    float scale;
    const EffectEfpParam* param = &emitter->mSub->mEfps[index];
    if (!CalcEfpElement(emitter->mSub, param, param->mKeys[0].mFrame + 1.0f, &position, &scale, &color)) {
        position.x = position.y = position.z = 0.0f;
        scale = 0.0f;
        color.r = color.g = color.b = 0.0f;
        color.a = 0.0f;
    }
    CalcWorldValues(&position, &scale, &color);
    mDirector = director;
    return 1;
}

// 0x80238560
void EfpInstance::Clear() {
    mSub = 0;
    mEmitterSub = 0;
    mId = 0;
    mIndex = 0;
    mTime = 0.0f;
    mIsStopping = 0;
    mFlags = 0;
}

// 0x80238588: brings the values from the space of the locator into the world
void EfpInstance::CalcWorldValues(Vector3* position, float* scale, Color* color) {
    Matrix3x4 matrix;
    Vector3 origin;
    CalcLocatorMatrix(&mLocator, &mMatrix, &matrix, &origin, 0);
    // BUG: written behind the matrix. The translation is not in a fourth row, so it stays and is added twice.
    matrix.m[3][0] = matrix.m[3][1] = matrix.m[3][2] = 0.0f;
    position->Transform(matrix);
    *position += origin;
    *scale *= mScale;
    color->a /= 255.0f;
    color->r /= 255.0f;
    color->g /= 255.0f;
    color->b /= 255.0f;
    if (mTime >= mLocator.mLife && mLocator.mLife != 0) {
        mLocator.mType = Locator::TYPE_NONE;
        mMatrix = matrix;
        mLocator.mLife = 0;
    }
}

}  // namespace eff
}  // namespace atn
