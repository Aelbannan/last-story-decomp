#include "atn/AABB.h"

#include "atn/ColliUtil.h"
#include "atn/Cylinder.h"
#include "atn/DrawHelper.h"
#include "atn/Frustum.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"

#include <float.h>
#include <math.h>

extern "C" {
// Not declared in revolution/MTX.h.
void PSMTX44Concat(const Mtx44 a, const Mtx44 b, Mtx44 ab);                                // 0x805F9640
void PSMTX44MultVecArray(const Mtx44 matrix, const Vec* src, Vec* dst, u32 count);  // 0x805F97D0
}

namespace atn {

// The inlined functions of this file have descriptive names.

// Smaller and larger components of two vectors. Inline asm: the copies of MinMax in the game use fixed registers too.
inline void Min(register Vector3* out, register const Vector3* a, register const Vector3* b) {
    asm {
        psq_lu f0, 0(a), 0, 0
        lfs f1, 8(a)
        psq_lu f2, 0(b), 0, 0
        lfs f3, 8(b)
        ps_sub f4, f0, f2
        fsub f5, f1, f3
        ps_sel f6, f4, f2, f0
        fsel f7, f5, f3, f1
        psq_stu f6, 0(out), 0, 0
        stfs f7, 8(out)
    }
}

inline void Max(register Vector3* out, register const Vector3* a, register const Vector3* b) {
    asm {
        psq_lu f0, 0(a), 0, 0
        lfs f1, 8(a)
        psq_lu f2, 0(b), 0, 0
        lfs f3, 8(b)
        ps_sub f4, f0, f2
        fsub f5, f1, f3
        ps_sel f6, f4, f0, f2
        fsel f7, f5, f1, f3
        psq_stu f6, 0(out), 0, 0
        stfs f7, 8(out)
    }
}

inline bool IsInside(const AABB& box, const Vector3& point) {
    return box.mMin.x <= point.x && box.mMax.x >= point.x && box.mMin.y <= point.y && box.mMax.y >= point.y &&
           box.mMin.z <= point.z && box.mMax.z >= point.z;
}

// Box around the projected corners.
inline AABB Project(const AABB& box, const Matrix4x4& matrix) {
    Vector3 corners[8];
    corners[0] = Vector3(box.mMax.x, box.mMax.y, box.mMax.z);
    corners[1] = Vector3(box.mMin.x, box.mMax.y, box.mMax.z);
    corners[2] = Vector3(box.mMax.x, box.mMin.y, box.mMax.z);
    corners[3] = Vector3(box.mMin.x, box.mMin.y, box.mMax.z);
    corners[4] = Vector3(box.mMax.x, box.mMax.y, box.mMin.z);
    corners[5] = Vector3(box.mMin.x, box.mMax.y, box.mMin.z);
    corners[6] = Vector3(box.mMax.x, box.mMin.y, box.mMin.z);
    corners[7] = Vector3(box.mMin.x, box.mMin.y, box.mMin.z);
    PSMTX44MultVecArray(matrix.m, (const Vec*)corners, (Vec*)corners, 8);
    Vector3 max = corners[0];
    Vector3 min = corners[0];
    MinMax(&min, &max, &corners[1], &min, &max);
    MinMax(&min, &max, &corners[2], &min, &max);
    MinMax(&min, &max, &corners[3], &min, &max);
    MinMax(&min, &max, &corners[4], &min, &max);
    MinMax(&min, &max, &corners[5], &min, &max);
    MinMax(&min, &max, &corners[6], &min, &max);
    MinMax(&min, &max, &corners[7], &min, &max);
    AABB result;
    result.mMin = min;
    result.mMax = max;
    return result;
}

// Like ToMatrix4x4, but the last column is cleared first.
inline Matrix4x4 ToClearedMatrix4x4(const Matrix3x4& matrix) {
    Matrix4x4 result;
    result.m[0][3] = 0.0f;
    result.m[1][3] = 0.0f;
    result.m[2][3] = 0.0f;
    result.m[3][0] = 0.0f;
    result.m[3][1] = 0.0f;
    result.m[3][2] = 0.0f;
    result.m[3][3] = 1.0f;
    SetRow(result, 0, GetRow(matrix, 0));
    SetRow(result, 1, GetRow(matrix, 1));
    SetRow(result, 2, GetRow(matrix, 2));
    SetTranslation(result, GetTranslation(matrix));
    return result;
}

bool AABB::fn_8006FAB0(float* distance, const Vector3& origin, const Vector3& direction) const {
    struct Plane {
        Vector3 mNormal;
        float mDistance;
    };
    Plane planes[6] = {
        {Vector3(1.0f, 0.0f, 0.0f), -mMin.x}, {Vector3(-1.0f, 0.0f, 0.0f), mMax.x},
        {Vector3(0.0f, 1.0f, 0.0f), -mMin.y}, {Vector3(0.0f, -1.0f, 0.0f), mMax.y},
        {Vector3(0.0f, 0.0f, 1.0f), -mMin.z}, {Vector3(0.0f, 0.0f, -1.0f), mMax.z},
    };
    *distance = 0.0f;
    Vector3 point = origin;
    bool found = false;
    for (int i = 0; i < 6 && !found; i++) {
        float slope = planes[i].mNormal.fn_801A03E8(direction);
        float side = planes[i].mDistance + planes[i].mNormal.fn_801A03E8(origin);
        if (fabsf(side) < FLT_EPSILON) {
            return true;
        }
        if (!(fabsf(slope) < FLT_EPSILON)) {
            *distance = -side / slope;
            if (!(*distance < 0.0f)) {
                point = *distance * direction + origin;
                found = true;
                for (int j = 0; j < 6 && found; j++) {
                    if (j != i) {
                        found = 0.00015 + (planes[j].mDistance + planes[j].mNormal.fn_801A03E8(point)) >= 0.0;
                    }
                }
            }
        }
    }
    return found;
}

float AABB::fn_8006FDD8() const {
    float width = mMax.x - mMin.x;
    float height = mMax.y - mMin.y;
    float depth = mMax.z - mMin.z;
    return width * height * depth;
}

void AABB::fn_8006FE08(unsigned int color) const {
    Vector3 center = (mMax + mMin) * 0.5f;
    Vector3 size = (mMax - mMin) * 0.5f;
    DrawHelper::instance_->fn_800629F0(center, size, 0.0f, color, 0);
}

AABB AABB::fn_8006FEBC() const {
    Matrix4x4 matrix = ToClearedMatrix4x4(RenderManager::instance_->mCamera.mViewMtx);
    Matrix4x4 projection;
    PSMTX44Concat(RenderManager::instance_->mCamera.mProjectionMtx.m, matrix.m, projection.m);
    AABB box = Project(*this, projection);
    float width = 0.5f * GraphicsDevice::instance_->mWidth;
    float height = 0.5f * GraphicsDevice::instance_->mHeight;
    AABB screen;
    screen.mMax.x = box.mMax.x * width + width;
    screen.mMin.x = box.mMin.x * width + width;
    screen.mMin.y = -box.mMax.y * height + height;
    screen.mMax.y = -box.mMin.y * height + height;
    screen.mMax.z = 1.0f + box.mMax.z;
    screen.mMin.z = 1.0f + box.mMin.z;
    AABB result = screen;  // the game makes this copy too
    return result;
}

AABB AABB::fn_800704DC() const {
    AABB box = Project(*this, RenderManager::instance_->mCamera.mProjectionMtx);
    float width = 0.5f * GraphicsDevice::instance_->mWidth;
    float height = 0.5f * GraphicsDevice::instance_->mHeight;
    AABB result;
    result.mMax.x = box.mMax.x * width + width;
    result.mMin.x = box.mMin.x * width + width;
    result.mMin.y = -box.mMax.y * height + height;
    result.mMax.y = -box.mMin.y * height + height;
    result.mMax.z = 1.0f + box.mMax.z;
    result.mMin.z = 1.0f + box.mMin.z;
    return result;
}

bool AABB::fn_800709F4(const Sphere& sphere) const { return IsInside(*this, sphere.mCenter); }

bool AABB::fn_80070A70(const AABB& box) const {
    for (int i = 0; i < 8; i++) {
        Vector3 corner(i & 1 ? box.mMin.x : box.mMax.x, i & 2 ? box.mMin.y : box.mMax.y,
                       i & 4 ? box.mMin.z : box.mMax.z);
        if (IsInside(*this, corner)) {
            return true;
        }
    }
    return false;
}

AABB AABB::fn_80070B60(float scale) const {
    Vector3 center = GetCenter();
    AABB result;
    result.mMax = mMax - center;
    result.mMin = mMin - center;
    result.mMax *= scale;
    result.mMin *= scale;
    result.mMax += center;
    result.mMin += center;
    return result;
}

AABB AABB::fn_80070C98(const AABB& box) const {
    AABB result;
    Min(&result.mMin, &mMin, &box.mMin);
    Max(&result.mMax, &mMax, &box.mMax);
    return result;
}

bool Cylinder::fn_80070D04(const Sphere& sphere) const {
    if (sphere.mCenter.y + sphere.mRadius >= mPosition.y && sphere.mCenter.y - sphere.mRadius <= mPosition.y + mHeight) {
        ColliSegment segment;
        segment.mStart = mPosition;
        segment.mEnd = mPosition + Vector3(0.0f, 1.0f, 0.0f) * mHeight;
        float distance = fn_80050A1C(sphere.mCenter, segment, 0);
        float radius = mRadius + sphere.mRadius;
        return distance <= radius * radius;
    }
    return false;
}

}  // namespace atn
