#include "Em403WarLion.h"

extern "C" const float lbl_80885038;
extern "C" const float lbl_8088503C;

bool Em403WarLion::vfunc55() {
    if (mField58C == 16 && mField2E4 < lbl_80885038) {
        return true;
    }
    return false;
}

float Em403WarLion::vfunc34() {
    return lbl_8088503C;
}
