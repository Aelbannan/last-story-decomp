#include "Em306GurgBeast.h"

extern "C" void fn_80149A30(CharaTask* chara);

void Em306GurgBeast::Draw() {
    fn_80149A30(this);
    if (mUnk14E8 != 0) {
        fn_80149A30(mUnk14E8);
    }
}
