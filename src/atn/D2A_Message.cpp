#include "atn/D2A_Message.h"

extern unsigned char lbl_8087DAEC;
extern unsigned char lbl_8087DAE8;

extern "C" void fn_801FEA9C(atn::D2ADataList* list, atn::D2AMessagePart* part);
extern "C" void fn_801EC784(atn::D2A_Common* common);
extern "C" atn::D2APartNode** fn_800846FC(unsigned int size, int zero1, unsigned char* file1,
                                         unsigned char* file2, int zero2);

namespace atn {

D2A_Message::~D2A_Message() {
    if (mData != 0) {
        fn_801FEA9C(&mData->mList10, &mHolder.mPart);
    }
}

void D2A_Message::Slot1() {
    fn_801EC784(this);
    D2ACommonData* data = mData;
    if (data == 0) {
        return;
    }
    if (data->mVec40.mPtr == 0 || data->mVec40.mCapacity == 0) {
        if (data->mVec40.mCapacity <= 8) {
            D2APartNode** newPtr = fn_800846FC(0x20, 0, &lbl_8087DAEC, &lbl_8087DAE8, 0);
            if (data->mVec40.mPtr != 0) {
                unsigned int copyCount = data->mVec40.mCount < 8 ? data->mVec40.mCount : 8;
                for (unsigned int i = 0; i < copyCount; ++i) {
                    newPtr[i] = data->mVec40.mPtr[i];
                }
                ((Event::PoseExtraOwner*)data->mVec40.mPtr)->ReleaseExtra();
            }
            data->mVec40.mPtr = newPtr;
            data->mVec40.mCapacity = 8;
        }
    } else {
        if (data->mVec40.mCount >= data->mVec40.mCapacity) {
            if (data->mVec40.mCapacity <= data->mVec40.mCount * 2) {
                unsigned int newCapacity = data->mVec40.mCount * 2;
                D2APartNode** newPtr =
                    fn_800846FC(newCapacity * 4, 0, &lbl_8087DAEC, &lbl_8087DAE8, 0);
                if (data->mVec40.mPtr != 0) {
                    unsigned int copyCount =
                        newCapacity > data->mVec40.mCount ? data->mVec40.mCount : newCapacity;
                    for (unsigned int i = 0; i < copyCount; ++i) {
                        newPtr[i] = data->mVec40.mPtr[i];
                    }
                    ((Event::PoseExtraOwner*)data->mVec40.mPtr)->ReleaseExtra();
                }
                data->mVec40.mPtr = newPtr;
                data->mVec40.mCapacity = newCapacity;
            }
        }
    }
    data->mVec40.mPtr[data->mVec40.mCount] = &mHolder.mPart;
    data->mVec40.mCount++;
}

void D2A_Message::Slot3() {
}

void D2A_Message::Draw() {
}

} // namespace atn
