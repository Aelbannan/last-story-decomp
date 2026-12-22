#include "atn/D2A_Message.h"

#include "MemoryTag.h"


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
    D2ACommonData* data = mData;
    if (data == 0) {
        return;
    }
    if (data->mVec40.mPtr == 0 || data->mVec40.mCapacity == 0) {
        if (data->mVec40.mCapacity <= 8) {
            D2APartNode** newPtr = new (MEMORY_TAG_0, "", "", 0) D2APartNode*[8];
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
                    new (MEMORY_TAG_0, "", "", 0) D2APartNode*[newCapacity];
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
