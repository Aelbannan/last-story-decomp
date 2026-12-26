#include "atn/EfpFile.h"

#include "atn/EffectManager.h"
#include "atn/LoadEfp.h"
#include "std/ios_base/Init.h"

namespace atn {

// 0x802377B8
EfpFile::EfpFile() : mField00(0) {}

// 0x8023780C
void EfpFile::LoadRequest(const char* name) {
    mHandle.VFunc01(name);
}

// 0x8023781C
void EfpFile::Destroy() {
    if (mField00 != 0) {
        if (EffectManager::instance_ != 0) {
            EffectManager::instance_->fn_8023A340(this);
        }
        mHandle.Release();
        mField00 = 0;
    }
}

// 0x80237874
int EfpFile::IsLoading() {
    if (!mHandle.IsLoading()) {
        mField00 = mHandle.fn_80473C20();
        return 0;
    }
    return 1;
}

// 0x802378C4
int EfpFile::GetEndFrame() const {
    return mField00 != 0 ? mField00->mUnk0C : 0;
}

}  // namespace atn
