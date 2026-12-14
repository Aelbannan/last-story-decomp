#include "atn/net/PPDATAR.h"

extern "C" char* memset(char*, int, unsigned int);

int gPPDATARType = 5;

namespace atn {
namespace net {

void PPDATAR::ClearData() {
    mField04 = 0;
    mType = 0;
    memset(mBuffer, 0, 0x440);
    NotifyClear();
}

void PPDATAR::InitType() {
    mType = gPPDATARType;
}

}  // namespace net
}  // namespace atn
