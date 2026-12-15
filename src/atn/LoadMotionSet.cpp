#include "atn/LoadMotionSet.h"

extern "C" void fn_80473104(atn::LoadCore* core, int state);
extern "C" int fn_800A0448(unsigned int* field);
extern "C" void fn_80476ED4(atn::LoadMotionSet* core);

namespace atn {

LoadMotionSet::~LoadMotionSet() {}

void LoadMotionSet::VFunc01() {
    if (mState == 2) {
        if (mFlag68 != 0) {
            if (mRefCount == 0) {
                fn_80473104(this, 5);
            } else {
                bool ok = true;
                for (unsigned int i = 0; i < mEntryHolder.mCount; i++) {
                    if (fn_800A0448(&mEntryHolder.mTypedEntries[i].mField04) != 0) {
                        ok = false;
                    }
                }
                if (ok) {
                    fn_80470528(&mRefHolder);
                    fn_80473104(this, 3);
                }
            }
        } else {
            fn_80476ED4(this);
            mFlag68 = 1;
        }
    }
}

} // namespace atn
