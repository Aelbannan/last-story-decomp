#include "Em306GurgBeast.h"

void Em306GurgBeast::Draw() {
    DrawRegister();
    if (mUnk14E8 != 0) {
        mUnk14E8->DrawRegister();
    }
}
