#include "atn/LoadModel.h"

#include "atn/GraphicsDevice.h"


namespace atn {

LoadModel::~LoadModel() {
    for (unsigned int i = 0; i < mUnk7C.size(); i++) {
        GraphicsDevice::instance_->fn_80076F88(mUnk7C[i]);
    }
}

void LoadModel::VFunc01() {}

} // namespace atn
