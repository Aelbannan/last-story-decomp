#include "atn/LensFlare.h"
#include "atn/RenderManager.h"

namespace atn {

LensFlare::~LensFlare() {}

int LensFlare::CheckChildren() {
    int result = 0;
    for (int i = 0; i < 6; i++) {
        result |= mChild20[i].IsLoading();
    }
    return result;
}

void LensFlare::DebugDraw() {
    RenderManager::instance_->AddRender(this, 12, 0.0f);
}

int LensFlare::VFunc03(const Matrix3x4* matrix, const Vector3* position, const RenderFrustum* frustum, AABB* box) {
    return 1;
}

void LensFlare::VFunc04(RenderManager* render) {}

}  // namespace atn
