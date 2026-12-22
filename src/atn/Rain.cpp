#include "atn/Rain.h"
#include "atn/RenderManager.h"

extern "C" void fn_800B1C44(atn::Rain* rain, atn::RenderManager* render);
extern "C" int fn_800502A8(const atn::RenderFrustum* frustum, const atn::AABB* box);

extern "C" void fn_800B23C4() {}

namespace atn {

Rain::~Rain() {}

void Rain::DebugDraw() {
    RenderManager::instance_->AddRender(this, 8, 0.0f);
}

void Rain::Render(RenderManager* render) {
    if (render->mKind != 8) {
        return;
    }
    fn_800B1C44(this, render);
}

int Rain::VFunc03(const Matrix3x4* matrix, const Vector3* position, const RenderFrustum* frustum, AABB* box) {
    return fn_800502A8(frustum, &mBox);
}

void Rain::VFunc04(RenderManager* render) {}

}  // namespace atn
