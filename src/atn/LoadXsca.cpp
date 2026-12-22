#include "atn/LoadXsca.h"

extern "C" void fn_80473104(atn::LoadCore* core, int state);
extern "C" atn::XscaData* __nw__FUl9MemoryTagPCcPCci(unsigned int size, int tag, const char* file, const char* name, int line);
extern "C" atn::XscaData* fn_805BDD20(atn::XscaData* data, char* buffer);
extern "C" char lbl_807560D0[];
extern "C" void fn_805BDD78(atn::XscaData* data, int flag);

namespace atn {

LoadXsca::~LoadXsca() {
    if (mXscaData != 0) {
        fn_805BDD78(mXscaData, 1);
    }
}

void LoadXsca::VFunc01() {
    if (mState == 2) {
        XscaData* data = __nw__FUl9MemoryTagPCcPCci(0x20, 6, lbl_807560D0, lbl_807560D0, 0);
        if (data != 0) {
            data = fn_805BDD20(data, mBuffer);
        }
        mXscaData = data;
        fn_80473104(this, 3);
    }
}

} // namespace atn
