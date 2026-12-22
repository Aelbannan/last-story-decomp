#include "atn/TextureComposite.h"
#include "atn/RenderManager.h"

namespace atn {

TextureComposite::~TextureComposite() {}

void TextureComposite::Setup(int arg2, int arg3) {
    mField08 = arg3;
    mField0C = arg2;
    mField04 = 0;
    RenderManager::instance_->AddRender(this, 1, 0.0f);
}

}  // namespace atn
