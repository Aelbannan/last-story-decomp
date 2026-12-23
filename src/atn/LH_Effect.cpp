#include "atn/LH_Effect.h"

#include "atn/Loader.h"

namespace atn {

EffectSub* LH_Effect::fn_804738C4() const {
    return mCore != 0 ? &((LoadEffect*)mCore)->mSub : 0;
}

void LH_Effect::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadEffect>(name, 1);
}

} // namespace atn
