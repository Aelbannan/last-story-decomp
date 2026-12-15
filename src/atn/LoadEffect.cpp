#include "atn/LoadEffect.h"

extern "C" void fn_800D5808(unsigned int* object, int flag);
extern "C" void fn_802396A0(atn::EffectSub* sub);
extern "C" void __dl__FPv(atn::EffectEntry* entry);

namespace atn {

LoadEffect::~LoadEffect() {
    for (unsigned int i = 0; i < mCount; i++) {
        unsigned int type = mEntries[i].mType104;
        EffectEntry* entry = mResults[i];
        if (entry != 0) {
            if (type == 1) {
                delete entry;
            } else if (type == 2) {
                fn_800D5808(&entry->mSub30, -1);
                fn_800D5808((unsigned int*)entry, -1);
                __dl__FPv(entry);
            } else {
                fn_800D5808((unsigned int*)entry, 1);
            }
            mResults[i] = 0;
        }
    }
    fn_802396A0(&mSub);
}

void LoadEffect::VFunc01() {}

} // namespace atn
