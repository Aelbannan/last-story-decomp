#include "atn/LH_Scene.h"

#include "atn/ChunkFile.h"
#include "atn/LoadScene.h"
#include "atn/Loader.h"
#include "atn/SceneChunk.h"

extern "C" void fn_804778DC(atn::LoadScene* scene, const atn::SceneChunk* chunk);

namespace atn {

LoadScene::~LoadScene() {}

void LoadScene::VFunc01() {
    if (mState == 2) {
        SetState(3);
        ChunkFile file;
        file.fn_804714B0(mBuffer, mBufferSize, ChunkFile::Callback(), 0);
        fn_804778DC(this, GetFirstChunk<SceneChunk>(mBuffer));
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
