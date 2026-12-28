#include "atn/Scene.h"

#include "atn/Camera.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SceneChunk.h"

atn::CoverageMap::CoverageMap()
    : mBlendMode(1), mCenter(0.0f, 0.0f), mSize(0.0f, 0.0f), mSpeed(0.0f, 0.0f), mUnk1C(0.0f), mUnk20(0.0f),
      mDirection(0.0f, 0.0f, 0.0f), mUnk30(0.0f, 0.0f, 0.0f), mUnk44(0), mFrameRate(0), mUnk4C(0) {}

atn::CoverageMap::CoverageMap(const char* texture)
    : mBlendMode(1), mCenter(0.0f, 0.0f), mSize(0.0f, 0.0f), mSpeed(0.0f, 0.0f), mUnk1C(0.0f), mUnk20(0.0f),
      mDirection(0.0f, 0.0f, 0.0f), mUnk30(0.0f, 0.0f, 0.0f), mUnk44(0), mFrameRate(0), mUnk4C(0) {
    fn_800C1814(texture);
}

void atn::CoverageMap::fn_800C1814(const char* texture) {
    mUnk3C.Create(1, MEMORY_TAG_0);
    mUnk3C[0].LoadRequest(texture);
}

void atn::CoverageMap::fn_800C18BC() {
    mCenter += mSpeed;
    mUnk1C = atn::NormalizeDegree(mUnk1C + mUnk20);
    mUnk4C++;
    if (mFrameRate != 0 && mUnk4C > mFrameRate) {
        mUnk4C = 0;
        mUnk44 = (mUnk44 + 1) % (int)mUnk3C.size();
    }
}

bool atn::CoverageMap::fn_800C1990() {
    bool isLoading = false;
    for (unsigned int i = 0; i < mUnk3C.size(); i++) {
        isLoading = isLoading || mUnk3C[i].IsLoading();
    }
    return isLoading;
}

namespace atn {

Scene::Scene()
    : mUnk008(0), mUnk070(0), mUnk074(0), mUnk0C8(-1), mUnk0CC(0), mReflect(0), mUnk194(0), mUnk1E0(0), mUnk1F4(0),
      mUnk234(0), mUnk260(0) {
    mAmbient = Color(0.0f, 0.0f, 0.0f, 1.0f);
    mUnk02C = Color(1.0f, 1.0f, 1.0f, 1.0f);
    mLightSurround = Color(0.3f, 0.3f, 0.3f, 1.0f);
    Plane2 plane(Vector3(0.0f, 1.0f, 0.0f), 0.0f);
    fn_800C2C20(plane);
}

Scene::~Scene() {}

int Scene::fn_800C2108() {
    if (mHandle.IsLoading()) {
        return 1;
    }
    if (mUnk008 == 0) {
        fn_800C2274();
    }
    if (!mUnk164.IsValid()) {
        mUnk164.LoadRequest("common/sys_white.texture");
    }
    int isLoading = mUnk164.IsLoading();
    if (mUnk0CC != 0 && mCoverageMap.fn_800C1990()) {
        isLoading = 1;
    }
    if (mUnk070 != 0 && mCloudMap.fn_800C1990()) {
        isLoading = 1;
    }
    return isLoading;
}

void Scene::fn_800C2274() {
    mUnk008 = 1;
    if (mHandle.GetState() == 3) {
        mAmbient = Color(0.0f, 0.0f, 0.0f, 1.0f);
        for (int i = 0; i < mHandle.fn_80478014(); i++) {
            const AmbientLightChunk* chunk = mHandle.fn_80478034()[i];
            float r = GetCurveValue(chunk->mCurves[0], 0.0f) / 255.0f;
            float g = GetCurveValue(chunk->mCurves[1], 0.0f) / 255.0f;
            float b = GetCurveValue(chunk->mCurves[2], 0.0f) / 255.0f;
            float a = GetCurveValue(chunk->mCurves[3], 0.0f) / 255.0f;
            mAmbient.r += r;
            mAmbient.g += g;
            mAmbient.b += b;
            mAmbient.a += a;
        }
    }
}

int Scene::fn_800C23E8() const {
    return mHandle.fn_80477FDC() + mLights.size();
}

int Scene::fn_800C2418() const {
    return mHandle.fn_80477FF8() + mCameras.size();
}

Light* Scene::GetLight(int index) {
    if (index < mHandle.fn_80477FDC()) {
        return &mHandle.fn_80477FA4()[index];
    }
    return &mLights[index - mHandle.fn_80477FDC()];
}

const Light* Scene::GetLight(int index) const {
    if (index < mHandle.fn_80477FDC()) {
        return &mHandle.fn_80477FA4()[index];
    }
    return &mLights[index - mHandle.fn_80477FDC()];
}

Camera* Scene::fn_800C2520(int index) {
    if (index < mHandle.fn_80477FF8()) {
        return &mHandle.fn_80477FC0()[index];
    }
    return &mCameras[index - mHandle.fn_80477FF8()];
}

CoverageMap* Scene::fn_800C258C(const Sphere& sphere) {
    if (mUnk0CC != 0) {
        Vector2 point(sphere.mCenter.x, sphere.mCenter.z);
        Vector2 min = mCoverageMap.mCenter - mCoverageMap.mSize / 2.0f;
        if (point.x >= min.x && point.x <= min.x + mCoverageMap.mSize.x && point.y >= min.y &&
            point.y <= min.y + mCoverageMap.mSize.y) {
            return &mCoverageMap;
        }
    }
    return 0;
}

void Scene::fn_800C2634(int count) {
    if (mUnk070 == 0) {
        mUnk070 = 1;
        mCloudMap.mBlendMode = 1;
        mCloudMap.mSize = Vector2(1.0f, 1.0f);
        mCloudMap.mCenter = Vector2(0.0f, 0.0f);
        mCloudMap.mDirection = Vector3(0.0f, 0.0f, 0.0f);
        mCloudMap.mSpeed = Vector2(0.5f, 0.5f);
    }
    mCloudMap.mUnk3C.Create(count, MEMORY_TAG_6);
    for (int i = 0; i < count; i++) {
        mCloudMap.mUnk3C[i].SetWrap(1, 1);
    }
}

void Scene::fn_800C289C(const char* texture) {
    if (texture == 0) {
        mUnk070 = 0;
        return;
    }
    fn_800C2634(1);
    mCloudMap.mUnk3C[0].LoadRequest(texture);
}

void Scene::fn_800C2B24(const Vector2& center, const Vector2& size, const char* texture) {
    mUnk0CC = 1;
    mCoverageMap.mDirection = Vector3(0.0f, 0.0f, 0.0f);
    mCoverageMap.mCenter = center;
    mCoverageMap.mSize = size;
    mCoverageMap.mBlendMode = 1;
    mCoverageMap.mUnk3C.Create(1, MEMORY_TAG_6);
    mCoverageMap.mUnk3C[0].LoadRequest(texture);
    mCoverageMap.mSpeed = Vector2(0.0f, 0.0f);
}

void Scene::fn_800C2C20(const Plane2& plane) {
    mReflectPlane = plane;
    Matrix3x4 matrix;
    matrix.SetIdentity();
    SetRow(matrix, 0, Vector3(-2.0f * plane.mNormal.x * plane.mNormal.x + matrix.m[0][0],
                              -2.0f * plane.mNormal.x * plane.mNormal.y,
                              -2.0f * plane.mNormal.x * plane.mNormal.z));
    SetRow(matrix, 1, Vector3(-2.0f * plane.mNormal.y * plane.mNormal.x,
                              -2.0f * plane.mNormal.y * plane.mNormal.y + matrix.m[1][1],
                              -2.0f * plane.mNormal.y * plane.mNormal.z));
    SetRow(matrix, 2, Vector3(-2.0f * plane.mNormal.z * plane.mNormal.x,
                              -2.0f * plane.mNormal.z * plane.mNormal.y,
                              -2.0f * plane.mNormal.z * plane.mNormal.z + matrix.m[2][2]));
    matrix.SetTranslation(Vector3(-2.0f * plane.mNormal.x * plane.mDistance,
                                  -2.0f * plane.mNormal.y * plane.mDistance,
                                  -2.0f * plane.mNormal.z * plane.mDistance));
    mUnk124 = matrix;
}

void Scene::fn_800C2D88() {
    for (int i = 0; i < fn_800C23E8(); i++) {
        GetLight(i)->fn_800795DC();
    }
}

void Scene::fn_800C2E30(MindowsFolder* folder) {
    folder->AddBool("Reflect Chara", &mReflect, 0, 0);
    folder->AddVector3("Reflect Plane", &mReflectPlane.mNormal, -1.0f, 1.0f, 0.1f, fn_800C2EE0, this);
    folder->AddFloat("Reflect Y", &mReflectPlane.mDistance, -10000.0f, 100000.0f, 0.01f, fn_800C2EE0,
                     this);
}

void Scene::fn_800C2EE0(void* listener, void* value) {
    Scene* scene = (Scene*)listener;
    scene->mReflectPlane.mNormal.Normalize();
    scene->fn_800C2C20(scene->mReflectPlane);
}

}  // namespace atn
