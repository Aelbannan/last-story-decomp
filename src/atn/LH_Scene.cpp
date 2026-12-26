#include "atn/LH_Scene.h"

#include "atn/LoadScene.h"
#include "atn/Loader.h"

namespace atn {

struct SceneParseFnHolder {
    void (*mFn)(unsigned int* obj, unsigned int* arg, int flag); // +0x00
};

struct SceneParseSub {
    SceneParseFnHolder* mPtr; // +0x00
    unsigned int mTail;       // +0x04
    unsigned int mPad08[5];   // +0x08

    ~SceneParseSub() {
        SceneParseSub* self = this;
        if (self->mPtr != 0) {
            if (self->mPtr->mFn != 0) {
                self->mPtr->mFn(&self->mTail, &self->mTail, 1);
            }
            self->mPtr = 0;
        }
    }
};

struct SceneParseResult {
    unsigned int mPad00;   // +0x00
    SceneParseSub mSub;    // +0x04
};

} // namespace atn

extern "C" void fn_804714A4(atn::SceneParseResult* result);
extern "C" void fn_804714B0(atn::SceneParseResult* result, char* buffer, unsigned int size, atn::SceneParseFnHolder** out, int flag);
extern "C" void fn_804778DC(atn::LoadScene* scene, char* buffer);

namespace atn {

LoadScene::~LoadScene() {}

void LoadScene::VFunc01() {
    if (mState == 2) {
        SetState(3);
        {
            SceneParseResult result;
            fn_804714A4(&result);
            result.mSub.mPtr = 0;
            fn_804714B0(&result, mBuffer, mBufferSize, &result.mSub.mPtr, 0);
        }
        fn_804778DC(this, mBuffer + 0x10);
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

unsigned int LH_Scene::fn_80477FDC() const {
    return mCore != 0 ? ((LoadScene*)mCore)->mLights.size() : 0;
}

unsigned int LH_Scene::fn_80477FF8() const {
    return mCore != 0 ? ((LoadScene*)mCore)->mCameras.size() : 0;
}

} // namespace atn
