#include "atn/LoadEffect.h"
#include "atn/ModelBase.h"

extern "C" void fn_802396A0(atn::EffectSub* sub);

namespace atn {

LoadEffect::~LoadEffect() {
    for (unsigned int i = 0; i < mCount; i++) {
        EffectEntry* entry = &mEntries[i];
        if (mResults[i].mModel != 0) {
            if (entry->mType104 == 1) {
                delete mResults[i].mModel;
            } else if (entry->mType104 == 2) {
                delete mResults[i].mTextures;
            } else {
                delete mResults[i].mTexture;
            }
            mResults[i].mModel = 0;
        }
    }
    fn_802396A0(&mSub);
}

void LoadEffect::VFunc01() {}

} // namespace atn
