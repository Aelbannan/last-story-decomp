#include "atn/ColliBase.h"

namespace atn {

int ColliBase::Collide1(ColliEntry*, int, ColliQuery*) {
    return 0;
}

int ColliBase::Collide2(ColliEntry*, int, ColliQuery*) {
    return 0;
}

int ColliBase::Collide3(ColliEntry*, int, ColliQuery*) {
    return 0;
}

void ColliBase::Update() {}

void ColliBase::GetGridPos(ColliVec*) {}

}  // namespace atn
