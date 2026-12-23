#include "atn/LH_Scene.h"

#include "atn/Loader.h"

namespace atn {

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
