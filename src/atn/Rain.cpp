#include "atn/Rain.h"
#include "atn/RenderManager.h"

extern "C" void fn_800B1C44(atn::Rain* rain, atn::RenderManager* render);
extern "C" int fn_800502A8(const atn::Frustum* frustum, const atn::AABB* box);

extern "C" void fn_800B23C4() {}

namespace atn {

Rain::Rain()
    : mDirection(0.25f, -1.0f, 0.0f), mColor(0.2f, 0.3f, 0.4f, 0.5f), mCount(-1), mSpeed(3.0f), mUnk50(5.0f),
      mSize(2.5f), mLength(2.5f), mLengthV(1.0f) {}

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

int Rain::VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box) {
    return fn_800502A8(frustum, &mBox);
}

void Rain::VFunc04(RenderManager* render) {}

}  // namespace atn
