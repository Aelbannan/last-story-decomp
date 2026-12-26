#include "atn/LH_Effect.h"

#include "atn/LoadEffect.h"
#include "atn/Loader.h"
#include "atn/ModelBase.h"

extern "C" void fn_802396A0(atn::EffectSub* sub);

namespace atn {

LoadEffect::~LoadEffect() {
    for (unsigned int i = 0; i < mSub.mCount; i++) {
        EffectEntry* entry = &mSub.mEntries[i];
        if (mSub.mResults[i].mModel != 0) {
            if (entry->mType104 == 1) {
                delete mSub.mResults[i].mModel;
            } else if (entry->mType104 == 2) {
                delete mSub.mResults[i].mTextures;
            } else {
                delete mSub.mResults[i].mTexture;
            }
            mSub.mResults[i].mModel = 0;
        }
    }
    fn_802396A0(&mSub);
}

void LoadEffect::VFunc01() {}

EffectSub* LH_Effect::fn_804738C4() const {
    return mCore != 0 ? &((LoadEffect*)mCore)->mSub : 0;
}

void LH_Effect::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadEffect>(name, 1);
}

} // namespace atn
