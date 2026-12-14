#include "atn/net/PPDATAU.h"

extern "C" char* memset(char*, int, unsigned int);

int gPPDATAUType = 3;

namespace atn {
namespace net {

void PPDATA::Clear() {
    mField04 = 0;
    mType = 0;
    memset(mBuffer, 0, 0x440);
}

void PPDATAU::ClearData() {
    mField04 = 0;
    mType = 0;
    memset(mBuffer, 0, 0x440);
    NotifyClear();
}

void PPDATAU::InitType() {
    mType = gPPDATAUType;
}

}  // namespace net
}  // namespace atn
