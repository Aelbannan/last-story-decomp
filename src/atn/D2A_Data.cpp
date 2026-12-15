#include "atn/D2A_Data.h"

extern "C" float fn_801F0544(atn::D2A_DataAnim* anim, int flag);

namespace atn {

D2A_Data::~D2A_Data() {
}

void D2A_Data::Update() {
    for (unsigned int i = 0; i < mCount88; ++i) {
        D2A_DataAnim* anim = &mAnims[i];
        anim->mField0C = fn_801F0544(anim, 0);
    }
    for (unsigned int i = 0; i < mChildren.mCount; ++i) {
        mChildren.mPtr[i]->Slot3();
    }
}

void D2A_Data::Draw() {
    for (unsigned int i = 0; i < mChildren.mCount; ++i) {
        mChildren.mPtr[i]->Draw();
    }
}

void D2A_Data::Release() {
}

} // namespace atn
