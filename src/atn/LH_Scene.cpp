#include "atn/LH_Scene.h"

#include "atn/ChunkFile.h"
#include "atn/LoadScene.h"
#include "atn/Loader.h"
#include "atn/SceneChunk.h"

namespace atn {

LoadScene::~LoadScene() {}

void LoadScene::VFunc01() {
    if (mState == 2) {
        SetState(3);
        ChunkFile file;
        file.fn_804714B0(mBuffer, mBufferSize, ChunkFile::Callback(), 0);
        fn_804778DC(GetFirstChunk<SceneChunk>(mBuffer));
    }
}

// Value of a curve at a frame, without a key to start from.
static inline float GetCurveValue(const MotionCurve& curve, float frame) {
    short lastKey = 0;
    return fn_8047202C(&curve, &lastKey, frame);
}

void LoadScene::fn_804778DC(const SceneChunk* chunk) {
    mCameras.Create(chunk->mCameraNum);
    for (int i = 0; i < chunk->mCameraNum; i++) {
        const CameraChunk* cameraChunk = chunk->mCameras[i];
        Camera& camera = mCameras[i];
        float x = GetCurveValue(cameraChunk->mCurves[0], 0.0f);
        float y = GetCurveValue(cameraChunk->mCurves[1], 0.0f);
        float z = GetCurveValue(cameraChunk->mCurves[2], 0.0f);
        camera.SetPosition(x, y, z);
        float aspect = GetCurveValue(cameraChunk->mCurves[10], 0.0f);
        camera.SetAspectRate(aspect);
        camera.SetNearClip(GetCurveValue(cameraChunk->mCurves[11], 0.0f));
        camera.SetFarClip(GetCurveValue(cameraChunk->mCurves[12], 0.0f));
        if (cameraChunk->mUnk14 == 1) {
            float targetX = GetCurveValue(cameraChunk->mCurves[3], 0.0f);
            float targetY = GetCurveValue(cameraChunk->mCurves[4], 0.0f);
            float targetZ = GetCurveValue(cameraChunk->mCurves[5], 0.0f);
            camera.SetTarget(targetX, targetY, targetZ);
            camera.mUnk38 = GetCurveValue(cameraChunk->mCurves[9], 0.0f);
            camera.mType = Camera::CAM_TYPE_2;
        } else {
            float angleX = GetCurveValue(cameraChunk->mCurves[6], 0.0f);
            float angleY = GetCurveValue(cameraChunk->mCurves[7], 0.0f);
            float angleZ = GetCurveValue(cameraChunk->mCurves[8], 0.0f);
            camera.mUnk2C = Vector3(angleX, angleY, angleZ);
            camera.mType = Camera::CAM_TYPE_1;
        }
        if (cameraChunk->mUnk18 == 1) {
            camera.SetAngleOfView(GetCurveValue(cameraChunk->mCurves[13], 0.0f));
            camera.SetProjection(Camera::CAM_PROJECTION_0);
        } else {
            float top = GetCurveValue(cameraChunk->mCurves[14], 0.0f);
            camera.SetTop(top);
            camera.SetBottom(-top);
            camera.SetLeft(-top * aspect);
            camera.SetRight(top * aspect);
            camera.SetProjection(Camera::CAM_PROJECTION_1);
        }
        camera.CalcMatrix();
    }
    mLights.Create(chunk->mLightNum);
    for (int i = 0; i < chunk->mLightNum; i++) {
        Light light(chunk->mLights[i]);
        mLights[i] = light;
    }
}

void LH_Scene::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadScene>(name, 1);
}

Light* LH_Scene::fn_80477FA4() const {
    return mCore != 0 ? &((LoadScene*)mCore)->mLights[0] : 0;
}

Camera* LH_Scene::fn_80477FC0() const {
    return mCore != 0 ? &((LoadScene*)mCore)->mCameras[0] : 0;
}

int LH_Scene::fn_80477FDC() const {
    return mCore != 0 ? ((LoadScene*)mCore)->mLights.size() : 0;
}

int LH_Scene::fn_80477FF8() const {
    return mCore != 0 ? ((LoadScene*)mCore)->mCameras.size() : 0;
}

int LH_Scene::fn_80478014() const {
    return mCore != 0 ? GetFirstChunk<SceneChunk>(mCore->mBuffer)->mAmbientLightNum : 0;
}

AmbientLightChunk** LH_Scene::fn_80478034() const {
    return mCore != 0 ? GetFirstChunk<SceneChunk>(mCore->mBuffer)->mAmbientLights : 0;
}

} // namespace atn
