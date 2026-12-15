#include "atn/LoadEffect.h"
#include "atn/FadeCapture.h"

#define ATN_JOIN(a, b) a##b
extern "C" void ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv)(atn::FadeCaptureMember*, int);
extern "C" void fn_802396A0(atn::EffectSub* sub);
extern "C" void __dl__FPv(atn::EffectEntry* entry);

namespace atn {

LoadEffect::~LoadEffect() {
    for (unsigned int i = 0; i < mCount; i++) {
        unsigned int* typePtr = &mEntries[i].mType104;
        EffectEntry* entry = mResults[i];
        if (entry != 0) {
            unsigned int type = *typePtr;
            if (type == 1) {
                delete mResults[i];
            } else if (type == 2) {
                if (mResults[i] != 0) {
                    ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv)(
                        (atn::FadeCaptureMember*)&entry->mSub30, -1);
                    ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv)(
                        (atn::FadeCaptureMember*)entry, -1);
                    __dl__FPv(entry);
                }
            } else {
                ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv)(
                    (atn::FadeCaptureMember*)entry, 1);
            }
            mResults[i] = 0;
        }
    }
    fn_802396A0(&mSub);
}

void LoadEffect::VFunc01() {}

} // namespace atn
