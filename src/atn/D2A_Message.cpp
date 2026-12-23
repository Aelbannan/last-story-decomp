#include "atn/D2A_Message.h"
#include "atn/D2A_Data.h"

namespace atn {

D2A_Message::~D2A_Message() {
    if (mData != 0) {
        mData->mVars.fn_801FEA9C(&mText);
    }
}

void D2A_Message::Slot1() {
    fn_801EC784();
    if (mData == 0) {
        return;
    }
    mData->mVars.AddVariable(&mText);
}

void D2A_Message::Slot3() {
}

void D2A_Message::Draw() {
}

} // namespace atn
