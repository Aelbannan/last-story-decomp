#include "atn/LayerShadow.h"

#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/GraphicsDevice.h"
#include "atn/IRender.h"
#include "atn/MatrixUtil.h"
#include "atn/PostFxManager.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/Unk800D5C84.h"

#include <math.h>
#include <revolution/GX.h>
#include <revolution/MTX.h>
#include <string.h>
#include <types.h>

extern "C" {
extern unsigned char lbl_8087EFB0;
}

namespace atn {

LayerShadow::LayerShadow() : Layer3D("Shadow", -1, -1, 1) {}

// The names of these four are descriptive.
static inline int GetRest(int value, float grid) {
    return value % (int)grid;
}

// Distance to the next multiple of the grid.
static inline int GetPadding(int value, float grid) {
    return value % (int)grid != 0 ? (int)grid - value % (int)grid : 0;
}

static inline int RoundDown(int value, float grid) {
    if (value < 0) {
        return value - GetPadding(-value, grid);
    }
    return value - GetRest(value, grid);
}

static inline int RoundUp(int value, float grid) {
    if (value < 0) {
        return value + GetRest(-value, grid);
    }
    return value + GetPadding(value, grid);
}

AABB LayerShadow::fn_800B6C70(const AABB& box, float grid) const {
    int minX = ceilf(box.mMin.x);
    int minY = ceilf(box.mMin.y);
    int minZ = ceilf(box.mMin.z);
    int maxX = ceilf(box.mMax.x);
    int maxY = ceilf(box.mMax.y);
    int maxZ = ceilf(box.mMax.z);
    minX = RoundDown(minX, grid);
    minY = RoundDown(minY, grid);
    minZ = RoundDown(minZ, grid);
    maxX = RoundUp(maxX, grid);
    maxY = RoundUp(maxY, grid);
    maxZ = RoundUp(maxZ, grid);
    AABB result;
    result.mMin.Set(minX, minY, minZ);
    result.mMax.Set(maxX, maxY, maxZ);
    return result;
}

Camera LayerShadow::fn_800B7090(const AABB& box, const Vector3& direction) const {
    Vector3 center = (box.mMax + box.mMin) / 2.0f;
    float distance = 0.0f;
    box.fn_8006FAB0(&distance, center, direction);

    Camera camera(RenderManager::GetInstance()->GetCamera());
    camera.SetProjection(Camera::CAM_PROJECTION_1);
    Vector3 position = center + (2.0f * distance) * direction;
    Vector3 target = center;
    Vector3 up(0.0f, 1.0f, 0.0f);
    if (fabsf(direction.fn_801A03E8(Vector3(0.0f, 1.0f, 0.0f))) > 0.99f) {
        up = Vector3(0.0f, 0.0f, 1.0f);
        if (fabsf(direction.fn_801A03E8(Vector3(0.0f, 0.0f, 1.0f))) > 0.99f) {
            up = Vector3(1.0f, 0.0f, 0.0f);
        }
    }
    camera.SetUpVector(up);
    camera.SetPosition(position);
    camera.SetTarget(target);

    Matrix3x4 view;
    C_MTXLookAt(view.m, (const Vec*)&position, (const Vec*)&up, (const Vec*)&target);
    AABB viewBox = box.fn_8008F5F8(view);
    camera.SetTop(viewBox.mMax.y);
    camera.SetBottom(viewBox.mMin.y);
    camera.SetLeft(viewBox.mMin.x);
    camera.SetRight(viewBox.mMax.x);
    float move = -viewBox.mMax.z;
    Vector3 movedPosition = position + camera.GetDirection() * move;
    camera.SetPosition(movedPosition);
    float nearClip = 0.0f;
    camera.SetNearClip(nearClip);
    camera.SetFarClip(nearClip + (viewBox.mMax.z - viewBox.mMin.z));
    camera.CalcMatrix();
    return camera;
}

void LayerShadow::vfunc2(RenderNode* list) {
    if (list == 0) {
        RenderManager::GetInstance()->AddRender(0, 3, 0.0f);
    }
    mUnk074 = RenderManager::GetInstance()->GetCamera();

    Vector3 direction = -RenderConfig::instance_->mShadow.mDirection;
    Scene* scene = RenderManager::GetInstance()->fn_800C1424();
    if (scene->mUnk234 != 0) {
        direction = -scene->mShadow.mDirection;
    }
    if (direction.IsZero()) {
        direction = Vector3(1.0f, -1.0f, 1.0f).GetNormalize();
    }
    direction.fn_800F7FF0();

    AABB bounds;
    bounds.mMin = Vector3(1e16f, 1e16f, 1e16f);
    bounds.mMax = Vector3(-1e16f, -1e16f, -1e16f);
    Frustum frustum = mUnk074.mFrustum;
    Matrix3x4 view = mUnk074.mViewMtx;
    Vector3 position = mUnk074.mPosition;
    for (RenderNode* node = list; node != 0; node = node->mNext) {
        AABB box;
        box.mMin = Vector3(1e16f, 1e16f, 1e16f);
        box.mMax = Vector3(-1e16f, -1e16f, -1e16f);
        if (node->mRender != 0 && node->mRender->VFunc03(&view, &position, &frustum, &box) != 0) {
            if (RenderConfig::instance_->mShadowDebug != 0) {
                box.fn_8006FE08(0xFF0000FF);
            }
            bounds = bounds.fn_80070C98(box);
        } else {
            node->mRender = 0;
        }
    }

    AABB frustumBounds = frustum.mBounds;
    if (RenderConfig::instance_->mGenerateFrustum != 0) {
        if (RenderConfig::instance_->mCasterAabb != 0) {
            if (bounds.fn_8006FDD8() > 1.0f) {
                mBounds = bounds;
            } else {
                mBounds = frustumBounds;
            }
        } else {
            mBounds.mMin = Vector3(RenderConfig::GetInstance()->GetMinX(), RenderConfig::GetInstance()->GetMinY(),
                                   RenderConfig::GetInstance()->GetMinZ());
            mBounds.mMax = Vector3(RenderConfig::GetInstance()->GetMaxX(), RenderConfig::GetInstance()->GetMaxY(),
                                   RenderConfig::GetInstance()->GetMaxZ());
        }
    }
    if (RenderConfig::instance_->mShadowClamp != 0) {
        mBounds = fn_800B6C70(mBounds, (int)RenderConfig::instance_->mClamp);
    }
    float margin = RenderConfig::instance_->mAabbBias;
    Vector3 margins(margin, margin, margin);
    mBounds.mMin -= margins;
    mBounds.mMax += margins;
    mUnk268 = fn_800B7090(mBounds, direction);
    RenderManager::GetInstance()->SetUnk318(mUnk268);

    if (RenderConfig::instance_->mShadowDebug != 0) {
        mBounds.fn_8006FE08(0xFFFFFF00);
        DrawHelper::instance_->DrawLine(mUnk268.GetPosition(), mUnk268.GetTarget(), 0.0f, 0xFFFF0000);
        DrawHelper::instance_->fn_800638B0(mUnk268.GetPosition(),
                                           mUnk268.GetPosition() + (mUnk268.GetTarget() - mUnk268.GetPosition()) * 0.25f,
                                           0.0f, 2.0f, 0xFFFF0000);

        // The edges of the volume that the camera sees. farScale is the size of the far plane in relation to the near
        // one, like in Frustum::fn_8004F5B8.
        float top = mUnk268.mTop;
        float bottom = mUnk268.mBottom;
        float left = mUnk268.mLeft;
        float right = mUnk268.mRight;
        float farClip = mUnk268.mFarClip;
        float nearClip = mUnk268.mNearClip;
        float farScale = 1.0f;
        Vector3 corners[8];
        corners[0].x = left;
        corners[0].y = top;
        corners[0].z = -nearClip;
        corners[1].x = right;
        corners[1].y = top;
        corners[1].z = -nearClip;
        corners[2].x = right;
        corners[2].y = bottom;
        corners[2].z = -nearClip;
        corners[3].x = left;
        corners[3].y = bottom;
        corners[3].z = -nearClip;
        corners[4].x = farScale * left;
        corners[4].y = farScale * top;
        corners[4].z = -farClip;
        corners[5].x = farScale * right;
        corners[5].y = farScale * top;
        corners[5].z = -farClip;
        corners[6].x = farScale * right;
        corners[6].y = farScale * bottom;
        corners[6].z = -farClip;
        corners[7].x = farScale * left;
        corners[7].y = farScale * bottom;
        corners[7].z = -farClip;
        for (int i = 0; i < 8; i++) {
            corners[i].fn_80011410(mUnk268.GetInverseViewMtx());
        }
        DrawHelper::instance_->DrawLine(corners[0], corners[1], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[1], corners[2], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[2], corners[3], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[3], corners[0], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[4], corners[5], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[5], corners[6], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[6], corners[7], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[7], corners[4], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[0], corners[4], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[1], corners[5], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[2], corners[6], 0.0f, 0xFF00FF00);
        DrawHelper::instance_->DrawLine(corners[3], corners[7], 0.0f, 0xFF00FF00);
    }
}

void LayerShadow::vfunc5() {
    int width = RenderConfig::GetInstance()->GetMapWidth();
    int height = RenderConfig::GetInstance()->GetMapHeight();
    lbl_8087EFB0 = 1;
    mUnk45C = PostFxManager::GetInstance()->fn_800A96AC(width, height, GX_TF_RGB565);
    GXInitTexObj(&mUnk460, mUnk45C, width, height, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&mUnk460, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXInitTexObj(&mUnk480, RenderManager::GetInstance()->mDepthBuffer, width, height, GX_TF_IA8, GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    GXInitTexObjLOD(&mUnk480, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    RenderManager::GetInstance()->SetCamera(mUnk268);

    GraphicsDevice* device = GraphicsDevice::instance_;
    device->SetDefaultState();
    device->SetRenderState(STATE_TYPE_6, 2);
    device->SetProjectionMatrixOrtho(mUnk268.GetProjectionMtx());
    device->SetRenderState(STATE_TYPE_8, 1);
    device->SetRenderState(STATE_TYPE_9, 2);
    device->SetRenderState(STATE_TYPE_10, 1);
    GXSetViewport(0.0f, 0.0f, RenderConfig::GetInstance()->GetMapWidth(), RenderConfig::GetInstance()->GetMapHeight(), 0.0f, 1.0f);

    GXColor clearColor = Color(GraphicsDevice::instance_->mClearColor).ToGXColor();
    GXSetCopyClear(Color(0.0f, 0.0f, 0.0f, 1.0f).ToGXColor(), 0xFFFFFF);
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst((u16)width / 2, (u16)height / 2, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(mUnk45C, GX_TRUE);
    GXSetCopyClear(clearColor, 0xFFFFFF);
}


// From view space to the depth, 0 to 1 in s and 0 to 256 in t. The name is descriptive.
static inline Matrix3x4 MakeDepthMatrix(float nearClip, float farClip) {
    float scale = 256.0f;
    float range = farClip - nearClip;
    Matrix3x4 matrix;
    memset(&matrix, 0, sizeof(matrix));
    matrix.m[0][2] = -1.0f / range;
    matrix.m[0][3] = -nearClip / range;
    matrix.m[1][2] = matrix.m[0][2] * scale;
    matrix.m[1][3] = matrix.m[0][3] * scale;
    matrix.m[2][3] = 1.0f;
    return matrix;
}

void LayerShadow::vfunc6() {
    int keepsDepth = RenderConfig::instance_->mUnk134;
    int width = RenderConfig::GetInstance()->GetMapWidth();
    int height = RenderConfig::GetInstance()->GetMapHeight();
    if (keepsDepth == 0) {
        unsigned char* buffer = RenderManager::GetInstance()->mDepthBuffer;
        GXSetTexCopySrc(0, 0, width, height);
        GXSetTexCopyDst(width, height, GX_TF_Z16, GX_FALSE);
        GXCopyTex(buffer, GX_FALSE);
        GXInitTexObj(&mUnk480, buffer, width, height, GX_TF_IA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    }
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst((u16)width / 2, (u16)height / 2, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(mUnk45C, GX_TRUE);
    GXInitTexObj(&mUnk460, mUnk45C, width / 2, height / 2, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXPixModeSync();
    lbl_8087EFB0 = 0;
    GraphicsDevice::instance_->fn_80075DEC();
    GXSetColorUpdate(GX_TRUE);
    RenderManager::GetInstance()->SetCamera(mUnk074);

    if (RenderConfig::instance_->mShadowDebug != 0) {
        int screenWidth = GraphicsDevice::GetInstance()->GetWidth();
        int screenHeight = GraphicsDevice::GetInstance()->GetHeight();
        DrawHelper::instance_->DrawD2((float)(screenWidth - screenWidth / 4) - 16.0f,
                                      (float)(screenHeight - screenHeight / 4) - 32.0f, 0.0f, screenWidth / 4.0f,
                                      screenHeight / 4.0f, 0xFFFFFFFF, &mUnk480, false);
        DrawHelper::instance_->DrawD2(16.0f, (float)(screenHeight - screenHeight / 4) - 32.0f, 0.0f,
                                      screenWidth / 4.0f, screenHeight / 4.0f, 0xFFFFFFFF, &mUnk460, false);
    }

    Matrix3x4 light;
    light.SetIdentity();
    fn_800D5E18(light, mUnk268.GetTop(), mUnk268.GetBottom(), mUnk268.GetLeft(), mUnk268.GetRight(), 0.5f, -0.5f, 0.5f,
                0.5f);
    Matrix3x4 depth = MakeDepthMatrix(mUnk268.mNearClip, mUnk268.mFarClip);
    mUnk4A0 = depth * (mUnk268.mViewMtx * mUnk074.mInverseViewMtx);
    mUnk4D0 = light * (mUnk268.mViewMtx * mUnk074.mInverseViewMtx);
}

LayerShadow::~LayerShadow() {}

}  // namespace atn
