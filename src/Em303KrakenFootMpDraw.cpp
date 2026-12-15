#include "Em303KrakenFootMp.h"

extern "C" void fn_80149A30(Em303KrakenFootMp* obj);

void Em303KrakenFootMp::vfunc3() {
    if (mField58C != 12) {
        fn_80149A30(this);
    }
}
