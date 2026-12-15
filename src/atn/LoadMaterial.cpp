#include "atn/LoadMaterial.h"

extern "C" void fn_8007C3F8(atn::MaterialEntry* entry, int flag);

namespace atn {

LoadMaterial::~LoadMaterial() {
    MaterialArrayHolder* holder = &mHolder.mInner.mInner.mInner;
    for (MaterialEntry** entry = holder->mArray; entry != holder->mArray + holder->mCount; entry++) {
        fn_8007C3F8(*entry, 1);
    }
}

void LoadMaterial::VFunc01() {}

} // namespace atn
