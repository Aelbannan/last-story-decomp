#include "atn/D2A_Reference.h"

namespace atn {

D2A_Reference::D2A_Reference(D2A_Data* data, int index) : D2A_Common(data, index) {
    mField08 = 5;
    mPos.mValues[4] = -100.0f;
    mPos.mKeys[2].SetKeyValue(0, 1.0f, 1);
    mPos.mKeys[3].SetKeyValue(0, 1.0f, 1);
}

D2A_Reference::~D2A_Reference() {
}

void D2A_Reference::Draw() {
}

} // namespace atn
