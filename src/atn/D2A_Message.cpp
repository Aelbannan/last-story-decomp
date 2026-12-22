#include "atn/D2A_Message.h"

extern "C" void fn_801FEA9C(atn::D2ADataList* list, atn::D2AMessagePart* part);
extern "C" void fn_801EC784(atn::D2A_Common* common);

namespace atn {

D2A_Message::~D2A_Message() {
    if (mData != 0) {
        fn_801FEA9C(&mData->mList10, &mHolder.mPart);
    }
}

void D2A_Message::Slot1() {
    fn_801EC784(this);
    if (mData == 0) {
        return;
    }
    mData->mVec40.push_back(&mHolder.mPart);
}

void D2A_Message::Slot3() {
}

void D2A_Message::Draw() {
}

} // namespace atn
