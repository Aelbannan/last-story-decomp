#include "atn/Light.h"

#include <math.h>
#include <revolution/GX.h>

#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SceneChunk.h"

namespace atn {

Light::Light()
    : mChunk(0), mType(4), mPosition(0.0f, 0.0f, 0.0f), mDirection(0.0f, 1.0f, 0.0f), mUnk20(GX_DA_OFF), mUnk24(0.0f),
      mColor(0.0f, 0.0f, 0.0f, 0.0f) {}

Light::Light(LightChunk* chunk) : mChunk(chunk), mType(chunk->mType) {
    fn_80079280(0.0f);
}

void Light::fn_800790D0(const Vector3& direction, const Color& color) {
    mType = 1;
    mDirection = direction.GetNormalize();
    mPosition = direction * -9999.0f;
    mColor = color;
    mUnk20 = GX_DA_OFF;
}

void Light::fn_800791B4(const Vector3& position, float radius, const Color& color) {
    mType = 3;
    mPosition = position;
    mUnk24 = radius;
    mUnk2C = 0.02f;
    mUnk28 = mUnk24;
    mColor = color;
    mUnk20 = GX_DA_MEDIUM;
}

void Light::fn_80079210(const Vector3& position, const Vector3& direction, float length, float angle,
                        const Color& color) {
    mType = 2;
    mPosition = position;
    mDirection = direction;
    mUnk24 = length;
    mUnk2C = 0.02f;
    mUnk28 = mUnk24;
    mUnk30 = angle;
    mColor = color;
    mUnk20 = GX_DA_MEDIUM;
}

// Value of a curve at a frame, without a key to start from.
static inline float GetCurveValue(const MotionCurve& curve, float frame) {
    short lastKey = 0;
    return fn_8047202C(&curve, &lastKey, frame);
}

// Larger root of a * x * x + b * x + c = 0. The name is descriptive.
static inline float SolveQuadratic(float a, float b, float c) {
    float b2 = b * b;
    float ac4 = 4.0f * a * c;
    float divisor = 2.0f * a;
    return (-b + (float)sqrt(b2 - ac4)) / divisor;
}

void Light::fn_80079280(float frame) {
    if (mChunk == 0) {
        return;
    }
    float x = GetCurveValue(mChunk->mCurves[0], frame);
    float y = GetCurveValue(mChunk->mCurves[1], frame);
    float z = GetCurveValue(mChunk->mCurves[2], frame);
    float targetX = GetCurveValue(mChunk->mCurves[3], frame);
    float targetY = GetCurveValue(mChunk->mCurves[4], frame);
    float targetZ = GetCurveValue(mChunk->mCurves[5], frame);
    Vector3 position(x, y, z);
    Vector3 target(targetX, targetY, targetZ);
    Vector3 direction = (target - position).GetNormalize();
    mPosition = position;
    mDirection = direction;
    float r = GetCurveValue(mChunk->mCurves[6], frame) / 255.0f;
    float g = GetCurveValue(mChunk->mCurves[7], frame) / 255.0f;
    float b = GetCurveValue(mChunk->mCurves[8], frame) / 255.0f;
    float a = GetCurveValue(mChunk->mCurves[9], frame) / 255.0f;
    mColor = Color(r, g, b, a);
    if (mType == 2) {
        mUnk30 = GetCurveValue(mChunk->mCurves[14], frame);
    }
    if (mType != 2 && mType != 3) {
        return;
    }
    mUnk20 = GX_DA_MEDIUM;
    mUnk28 = GetCurveValue(mChunk->mCurves[15], frame);
    mUnk2C = GetCurveValue(mChunk->mCurves[16], frame);
    float a2, a1, a0;
    fn_800798D8(&a0, &a1, &a2);
    // Distance where the brightness is down to 0.02.
    float linear = 0.02f * a1;
    float square = 0.02f * a2;
    mUnk24 = fabsf(SolveQuadratic(square, linear, 0.02f - 1.0f));
}

void Light::fn_800795DC() {
    switch (mType) {
        case 3:
            DrawHelper::instance_->DrawLineSphere(mPosition, GetUnk24(), 0.0f, mColor.ToArgb());
            break;
        case 2:
            DrawHelper::instance_->fn_800641CC(mPosition, mDirection, 2.0f * GetUnk24(), mUnk30, 0.0f, mColor.ToArgb());
            break;
    }
}

void Light::fn_800798D8(float* a0, float* a1, float* a2) const {
    float distance = mUnk28;
    float brightness = mUnk2C;
    switch (mUnk20) {
        case GX_DA_GENTLE:
            *a0 = 1.0f;
            *a1 = (1.0f - brightness) / (brightness * distance);
            *a2 = 0.0f;
            break;
        case GX_DA_MEDIUM:
            *a0 = 1.0f;
            *a1 = 0.5f * (1.0f - brightness) / (brightness * distance);
            *a2 = 0.5f * (1.0f - brightness) / (brightness * distance * distance);
            break;
        case GX_DA_STEEP:
            *a0 = 1.0f;
            *a1 = 0.0f;
            *a2 = (1.0f - brightness) / (brightness * distance * distance);
            break;
        default:
            *a0 = 1.0f;
            *a1 = 0.0f;
            *a2 = 0.0f;
            break;
    }
}

void Light::fn_80079994(GXLightObj* object, const Matrix3x4& view) const {
    GXInitLightColor(object, mColor.ToGXColor());
    Vector3 position = mPosition;
    if (mType == 1) {
        position = -mDirection * 1000000.0f;
    }
    position.fn_80011410(view);
    GXInitLightPos(object, position.x, position.y, position.z);
    switch (mType) {
        case 3:
            GXInitLightAttn(object, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            GXInitLightDistAttn(object, mUnk24, 0.07f, GX_DA_MEDIUM);
            break;
        case 2: {
            Vector3 direction = mDirection;
            GXInitLightDir(object, direction.x, direction.y, direction.z);
            GXInitLightSpot(object, mUnk30, GX_SP_COS);
            GXInitLightDistAttn(object, 1.0f, 0.07f, GX_DA_OFF);
            break;
        }
        case 1:
            GXInitLightAttn(object, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            GXInitLightDistAttn(object, 1.0f, 0.07f, GX_DA_OFF);
            break;
    }
}

void Light::fn_80079BC8(MindowsFolder* folder) {
    switch (mType) {
        case 3:
            folder->AddVector3("Position", &mPosition, -10000.0f, 10000.0f, 1.0f, 0, 0);
            folder->AddFloat("Radius", &mUnk24, 0.0f, 10000.0f, 1.0f, 0, 0);
            folder->AddFloat("Radius2", &mUnk28, 0.0f, 10000.0f, 1.0f, 0, 0);
            folder->AddFloat("Color R", &mColor.r, 0.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Color G", &mColor.g, 0.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Color B", &mColor.b, 0.0f, 1.0f, 0.01f, 0, 0);
            break;
        case 2:
            folder->AddVector3("Position", &mPosition, -10000.0f, 10000.0f, 1.0f, 0, 0);
            folder->AddVector3("Direction", &mDirection, -1.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Length", &mUnk24, 0.0f, 10000.0f, 1.0f, 0, 0);
            folder->AddFloat("Length2", &mUnk28, 0.0f, 10000.0f, 1.0f, 0, 0);
            folder->AddFloat("Angle", &mUnk30, 0.0f, 360.0f, 1.0f, 0, 0);
            folder->AddFloat("Color R", &mColor.r, 0.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Color G", &mColor.g, 0.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Color B", &mColor.b, 0.0f, 1.0f, 0.01f, 0, 0);
            break;
        case 1:
            folder->AddVector3("Direction", &mDirection, -1.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Color R", &mColor.r, 0.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Color G", &mColor.g, 0.0f, 1.0f, 0.01f, 0, 0);
            folder->AddFloat("Color B", &mColor.b, 0.0f, 1.0f, 0.01f, 0, 0);
            break;
    }
}

}  // namespace atn
