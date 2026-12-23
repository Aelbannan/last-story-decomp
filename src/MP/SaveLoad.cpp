#include "MP/SaveLoad.h"

#include <string.h>

#include "GameLoadBackground.h"
#include "GameSaveBackground.h"
#include "GameSaveLoadCommon.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/Loader.h"

extern int lbl_8087DD60;                 // slot of the save data for the next GameTask
extern int lbl_8087DD64;                 // and its version
extern GameSaveData* lbl_8087F460;       // save data for the next GameTask
extern GameSaveDataHeader lbl_807C8508;  // header of the save data that was loaded

extern "C" {
OSCalendarTime fn_8004B20C();                     // the current time
void fn_803B8454(char* name, int* offset);        // path of the system file and the offset of the data in it
}

namespace MP {

SaveLoad* SaveLoad::SetTask(atn::Task* parent) {
    return new (MEMORY_TAG_1, "", "", 0) SaveLoad(parent);
}

SaveLoad::SaveLoad(atn::Task* parent)
    : atn::Task(parent), mUnk48(0), mSlot(-1), mVersion(-1), mLoad(0), mSave(0), mState(STATE_IDLE), mUnk370(0) {
    mUnk54.reset(new (MEMORY_TAG_1, "", "", 0) GameSaveWriteBuffer);
    mLoad = GameLoadBackground::SetTask(this);
    mSave = GameSaveBackground::SetTask(this);
}

SaveLoad::~SaveLoad() {
    if (mUnk48 != 0) {
        delete mUnk48;
        mUnk48 = 0;
        mSlot = -1;
    }
}

void SaveLoad::LoopExecute() {
    switch (mState) {
    case STATE_IDLE:
        if (!mRequests.empty()) {
            Request& request = mRequests.front();
            if (request.mType == REQUEST_LOAD) {
                char name[0x100];
                int offset;
                fn_803B8454(name, &offset);
                mTransferBuffer.reset(new (MEMORY_TAG_1, "", "", 0) signed char[(request.mSize + 31) & ~31]);
                mLoad->Start(name, mTransferBuffer.get(), (request.mSize + 31) & ~31, offset);
                mState = STATE_LOAD;
            } else if (request.mType == REQUEST_SAVE) {
                char name[0x100];
                int offset;
                fn_803B8454(name, &offset);
                mTransferBuffer.reset(new (MEMORY_TAG_1, "", "", 0) signed char[(request.mSize + 31) & ~31]);
                memcpy(mTransferBuffer.get(), request.mBuffer, request.mSize);
                mSave->Start(name, mTransferBuffer.get(), request.mSize, offset, 1);
                mState = STATE_SAVE;
            } else if (request.mType == REQUEST_SAVE_SLOT) {
                mSave->Start(*(GameSaveWriteBuffer*)request.mBuffer, request.mSize, 1);
                mSave->SetWriteInfo(false);
                mState = STATE_SAVE;
            }
        }
        break;
    case STATE_LOAD:
        if (!mLoad->mUnk154) {
            if (mLoad->GetLastError() == 0) {
                Request& request = mRequests.front();
                memcpy(request.mBuffer, mTransferBuffer.get(), request.mSize);
                mState = STATE_IDLE;
            } else {
                mUnk370 = mLoad->GetLastError();
                mState = STATE_ERROR;
            }
            mRequests.pop_front();
        }
        atn::Loader::GetInstance()->SetNowLoading(0);
        break;
    case STATE_SAVE:
        if (!mSave->mUnk154) {
            if (mSave->GetLastError() == 0) {
                mState = STATE_IDLE;
            } else {
                mUnk370 = mLoad->GetLastError();
                mState = STATE_ERROR;
            }
            mRequests.pop_front();
        }
        break;
    case STATE_ERROR:
        mState = STATE_IDLE;
        break;
    }
}

void SaveLoad::fn_8050270C() {
    mUnk48 = lbl_8087F460;
    mSlot = lbl_8087DD60;
    mVersion = lbl_8087DD64;
    lbl_8087F460 = 0;
}

void SaveLoad::fn_80502730() {
    if (mUnk48 == 0 || mUnk54.get() == 0 || mSlot < 0) {
        return;
    }
    mUnk48->fn_803BE550();
    memcpy(mUnk54->mData, mUnk48, sizeof(GameSaveData));
    mUnk54->GetHeader()->Create(*mUnk54->GetData(), fn_8004B20C());
    mUnk54->GetHeader()->SetMembers(lbl_807C8508);
    mUnk54->GetHeader()->mVersion = mVersion;
    mUnk54->GetHeader()->fn_803BEA7C();
    mRequests.push_back(Request(REQUEST_SAVE_SLOT, mUnk54.get(), mSlot));
}

int SaveLoad::fn_8050284C() const {
    if (mState == STATE_IDLE && mRequests.empty()) {
        return 0;
    }
    return 1;
}

int SaveLoad::fn_80502874(RequestType type, void* buffer, int size) {
    mRequests.push_back(Request(type, buffer, size));
    return 1;
}

}  // namespace MP
