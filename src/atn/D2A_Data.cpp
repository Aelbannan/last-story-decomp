#include "atn/D2A_Data.h"

namespace atn {

D2A_Data::~D2A_Data() {
    Release();
    for (unsigned int i = 0; i < mAnims.size(); i++) {
        mVars.fn_801FE89C(&mAnims[i]);
    }
    mAnims.Destroy();
    mPartMemory.Destroy();
}

void D2A_Data::Update() {
    for (unsigned int i = 0; i < mAnims.size(); ++i) {
        mAnims[i].Update(0);
    }
    for (unsigned int i = 0; i < mChildren.size(); ++i) {
        mChildren[i]->Slot3();
    }
}

void D2A_Data::Draw() {
    for (unsigned int i = 0; i < mChildren.size(); ++i) {
        mChildren[i]->Draw();
    }
}

void D2A_Data::Release() {
}

} // namespace atn
