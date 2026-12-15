#include "atn/LoadEfp.h"

extern "C" void fn_80473104(atn::LoadCore* core, int state);
extern "C" void fn_80473130(atn::LoadCore* core);
extern "C" int fn_80243814(atn::EfpEntryHolder* holder, char* buffer, unsigned int size);

namespace atn {

LoadEfp::~LoadEfp() {}

void LoadEfp::VFunc01() {
    if (mState == 2) {
        if (fn_80243814(&mHolder, mBuffer, mBufferSize) == 0) {
            fn_80473104(this, 3);
            fn_80473130(this);
        }
    }
}

} // namespace atn
