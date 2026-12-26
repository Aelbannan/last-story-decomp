#include "atn/LH_Model.h"

#include "atn/GraphicsDevice.h"
#include "atn/LoadModel.h"
#include "atn/Loader.h"

#include <string.h>

namespace atn {

LoadModel::~LoadModel() {
    for (unsigned int i = 0; i < mUnk7C.size(); i++) {
        GraphicsDevice::instance_->fn_80076F88(mUnk7C[i]);
    }
}

void LoadModel::VFunc01() {}

ModelChunk* LH_Model::fn_80475DF8() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mUnk5C : 0;
}

void LH_Model::VFunc01(const char* name) {
    char nameBuffer[264];
    const char* targetName = name;
    const char* dot = strstr(name, ".");
    if (dot == 0) {
        unsigned int length = strlen(name);
        memcpy(nameBuffer, name, length);
        nameBuffer[length] = 0;
        strcat(nameBuffer, ".model");
        targetName = nameBuffer;
    } else if (strcmp(dot, ".model") != 0 && strcmp(dot, ".shader") != 0) {
        unsigned int length = dot - name;
        memcpy(nameBuffer, name, length);
        nameBuffer[length] = 0;
        strcat(nameBuffer, ".model");
        targetName = nameBuffer;
    }
    Release();
    mCore = Loader::sInstance->Request<LoadModel>(targetName, 1);
}

} // namespace atn
