#include "Em306GurgBeast.h"

extern "C" void fn_80149A30(Em306GurgBeast* obj);

void Em306GurgBeast::vfunc3() {
    fn_80149A30(this);
    if (mField14E8 != 0) {
        fn_80149A30(mField14E8);
    }
}
