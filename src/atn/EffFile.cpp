#include "atn/EffFile.h"

#include "atn/EffectManager.h"
#include "atn/LoadEffect.h"

namespace atn {

// 0x80237518
EffFile::EffFile() : mField00(0) {}

// 0x802375C4
EffFile::~EffFile() {
    Destroy();
}

// 0x80237654
void EffFile::LoadRequest(const char* name) {
    Destroy();
    mHandle.LoadRequest(name);
}

// 0x802376D0
int EffFile::IsLoading() {
    if (mHandle.IsLoading()) {
        return 1;
    }
    if (mField00 == 0) {
        mField00 = mHandle.fn_804738C4();
    }
    return 0;
}

// 0x8023772C
void EffFile::Destroy() {
    if (mField00 != 0) {
        if (EffectManager::instance_ != 0) {
            EffectManager::instance_->StopFile(this);
        }
        mHandle.Release();
        mField00 = 0;
    }
}

// 0x80237784
int EffFile::fn_80237784(int frame) const {
    return mField00 != 0 ? CalcEndFrame(mField00, frame) : 0;
}

// 0x8023779C
int EffFile::GetEndFrame() const {
    return mField00 != 0 ? mField00->mEndFrame : 0;
}

}  // namespace atn
