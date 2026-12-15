#include "atn/TextAnimation.h"

namespace atn {

TextAnimation::~TextAnimation() {
}

bool TextAnimation::Query() {
    return true;
}

void TextAnimation::LoopExecute() {
}

void TextAnimation::Draw() {
    int i;
    for (i = 0; i < mCount4C; i++) {
        if (*(mFlags84 + i) == 0) {
            TextAnimDrawElem(this, mElems48 + i, *(mValues54 + i) + 1, i);
        }
    }
}

} // namespace atn
