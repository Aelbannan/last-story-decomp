#include "atn/LoadModel.h"

#include "atn/GraphicsDevice.h"

extern "C" void fn_80076F88(atn::GraphicsDevice* device, int index);

namespace atn {

LoadModel::~LoadModel() {
    for (unsigned int i = 0; i < mUnk7C.size(); i++) {
        fn_80076F88(GraphicsDevice::instance_, mUnk7C[i]);
    }
}

void LoadModel::VFunc01() {}

} // namespace atn
