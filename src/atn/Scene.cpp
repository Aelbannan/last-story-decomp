#include "atn/Scene.h"

#include "atn/Camera.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SceneChunk.h"

Unk800C16C0::Unk800C16C0()
    : mUnk00(1), mUnk04(0.0f, 0.0f), mUnk0C(0.0f, 0.0f), mUnk14(0.0f, 0.0f), mUnk1C(0.0f), mUnk20(0.0f),
      mUnk24(0.0f, 0.0f, 0.0f), mUnk30(0.0f, 0.0f, 0.0f), mUnk44(0), mUnk48(0), mUnk4C(0) {}

Unk800C16C0::Unk800C16C0(const char* texture)
    : mUnk00(1), mUnk04(0.0f, 0.0f), mUnk0C(0.0f, 0.0f), mUnk14(0.0f, 0.0f), mUnk1C(0.0f), mUnk20(0.0f),
      mUnk24(0.0f, 0.0f, 0.0f), mUnk30(0.0f, 0.0f, 0.0f), mUnk44(0), mUnk48(0), mUnk4C(0) {
    fn_800C1814(texture);
}

void Unk800C16C0::fn_800C1814(const char* texture) {
    mUnk3C.Create(1, MEMORY_TAG_0);
    mUnk3C[0].LoadRequest(texture);
}

void Unk800C16C0::fn_800C18BC() {
    mUnk04 += mUnk14;
    mUnk1C = atn::NormalizeDegree(mUnk1C + mUnk20);
    mUnk4C++;
    if (mUnk48 != 0 && mUnk4C > mUnk48) {
        mUnk4C = 0;
        mUnk44 = (mUnk44 + 1) % (int)mUnk3C.size();
    }
}

bool Unk800C16C0::fn_800C1990() {
    bool isLoading = false;
    for (unsigned int i = 0; i < mUnk3C.size(); i++) {
        isLoading = isLoading || mUnk3C[i].IsLoading();
    }
    return isLoading;
}

namespace atn {

// Both are inlined in the constructor, 0x800C2C20 and 0x800C2EE0; the names are descriptive.
static inline void SetReflect(Matrix3x4& matrix, const Plane2& plane) {
    SetRow(matrix, 0, Vector3(-2.0f * plane.GetNormal().x * plane.GetNormal().x + 1.0f,
                              -2.0f * plane.GetNormal().x * plane.GetNormal().y,
                              -2.0f * plane.GetNormal().x * plane.GetNormal().z));
    SetRow(matrix, 1, Vector3(-2.0f * plane.GetNormal().y * plane.GetNormal().x,
                              -2.0f * plane.GetNormal().y * plane.GetNormal().y + 1.0f,
                              -2.0f * plane.GetNormal().y * plane.GetNormal().z));
    SetRow(matrix, 2, Vector3(-2.0f * plane.GetNormal().z * plane.GetNormal().x,
                              -2.0f * plane.GetNormal().z * plane.GetNormal().y,
                              -2.0f * plane.GetNormal().z * plane.GetNormal().z + 1.0f));
    matrix.SetTranslation(Vector3(-2.0f * plane.GetNormal().x * plane.GetDistance(),
                                  -2.0f * plane.GetNormal().y * plane.GetDistance(),
                                  -2.0f * plane.GetNormal().z * plane.GetDistance()));
}

static inline Matrix3x4 ReflectMatrix(const Plane2& plane) {
    Matrix3x4 result;
    SetReflect(result, plane);
    return result;
}

Scene::Scene()
    : mUnk008(0), mUnk070(0), mUnk074(0), mUnk0C8(-1), mUnk0CC(0), mReflect(0), mUnk194(0), mUnk1E0(0), mUnk1F4(0),
      mUnk234(0), mUnk260(0) {
    mAmbient = Color(0.0f, 0.0f, 0.0f, 1.0f);
    mUnk02C = Color(1.0f, 1.0f, 1.0f, 1.0f);
    mUnk01C = Color(0.3f, 0.3f, 0.3f, 1.0f);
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
    if (mUnk0CC != 0 && mUnk0D0.fn_800C1990()) {
        isLoading = 1;
    }
    if (mUnk070 != 0 && mUnk078.fn_800C1990()) {
        isLoading = 1;
    }
    return isLoading;
}

// Value of a curve at a frame, without a key to start from.
static inline float GetCurveValue(const MotionCurve& curve, float frame) {
    short lastKey = 0;
    return fn_8047202C(&curve, &lastKey, frame);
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

Unk800C16C0* Scene::fn_800C258C(const Sphere& sphere) {
    if (mUnk0CC != 0) {
        Vector2 point(sphere.mCenter.x, sphere.mCenter.z);
        Vector2 min = mUnk0D0.mUnk04 - mUnk0D0.mUnk0C / 2.0f;
        if (point.x >= min.x && point.x <= min.x + mUnk0D0.mUnk0C.x && point.y >= min.y &&
            point.y <= min.y + mUnk0D0.mUnk0C.y) {
            return &mUnk0D0;
        }
    }
    return 0;
}

void Scene::fn_800C2634(int count) {
    if (mUnk070 == 0) {
        mUnk070 = 1;
        mUnk078.mUnk00 = 1;
        mUnk078.mUnk0C = Vector2(1.0f, 1.0f);
        mUnk078.mUnk04 = Vector2(0.0f, 0.0f);
        mUnk078.mUnk24 = Vector3(0.0f, 0.0f, 0.0f);
        mUnk078.mUnk14 = Vector2(0.5f, 0.5f);
    }
    mUnk078.mUnk3C.Create(count, MEMORY_TAG_6);
    for (int i = 0; i < count; i++) {
        mUnk078.mUnk3C[i].SetWrap(1, 1);
    }
}

void Scene::fn_800C289C(const char* texture) {
    if (texture == 0) {
        mUnk070 = 0;
        return;
    }
    fn_800C2634(1);
    mUnk078.mUnk3C[0].LoadRequest(texture);
}

void Scene::fn_800C2B24(const Vector2& center, const Vector2& size, const char* texture) {
    mUnk0CC = 1;
    mUnk0D0.mUnk24 = Vector3(0.0f, 0.0f, 0.0f);
    mUnk0D0.mUnk04 = center;
    mUnk0D0.mUnk0C = size;
    mUnk0D0.mUnk00 = 1;
    mUnk0D0.mUnk3C.Create(1, MEMORY_TAG_6);
    mUnk0D0.mUnk3C[0].LoadRequest(texture);
    mUnk0D0.mUnk14 = Vector2(0.0f, 0.0f);
}

void Scene::fn_800C2C20(const Plane2& plane) {
    mUnk154 = plane;
    mUnk124 = ReflectMatrix(plane);
}

void Scene::fn_800C2D88() {
    for (int i = 0; i < fn_800C23E8(); i++) {
        GetLight(i)->fn_800795DC();
    }
}

void Scene::fn_800C2E30(MindowsFolder* folder) {
    folder->AddBool("Reflect Chara", &mReflect, 0, 0);
    folder->AddVector3("Reflect Plane", &mUnk154.mNormal, -1.0f, 1.0f, 0.1f, fn_800C2EE0, (MindowsListener*)this);
    folder->AddFloat("Reflect Y", &mUnk154.mDistance, -10000.0f, 100000.0f, 0.01f, fn_800C2EE0,
                     (MindowsListener*)this);
}

void Scene::fn_800C2EE0(MindowsListener* listener, int** value) {
    Scene* scene = (Scene*)listener;
    scene->mUnk154.mNormal.fn_800F7FF0();
    scene->fn_800C2C20(scene->mUnk154);
}

}  // namespace atn
