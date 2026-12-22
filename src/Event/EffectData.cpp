#include "Event/EffectData.h"
#include "MemoryTag.h"

#include <string.h>

extern const char lbl_8073E780[];

namespace Event {

void EffectData::load() {
    const char* name = mName.c_str();
    char* efp = strstr(name, lbl_8073E780 + 5);
    char* eff = strstr(name, lbl_8073E780 + 10);
    if (efp > eff) {
        mEfp = new (MEMORY_TAG_4, lbl_8073E780, lbl_8073E780, 0) atn::EfpFile;
        mEfp->LoadRequest(name);
        mType = 1;
    } else if (efp < eff) {
        mEff = new (MEMORY_TAG_4, lbl_8073E780, lbl_8073E780, 0) atn::EffFile;
        mEff->LoadRequest(name);
        mType = 2;
    }
}

void EffectData::release() {
    if (mEfp != 0) {
        if (mType == 1) {
            mEfp->Destroy();
            delete mEfp;
        } else if (mType == 2) {
            mEff->Destroy();
            delete mEff;
        }
        mEfp = 0;
    }
}

int EffectData::check() const {
    if (mType == 1) {
        if (mEfp->IsLoading() != 0) {
            return 0;
        }
    }
    if (mType == 2) {
        if (mEff->IsLoading() != 0) {
            return 0;
        }
    }
    return 1;
}

}  // namespace Event
