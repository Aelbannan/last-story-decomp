#include "MP/SaveLoad.h"

#include <string.h>

#include "GameLoadBackground.h"
#include "GameLoadTask.h"
#include "GameSaveBackground.h"
#include "GameSaveLoadCommon.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/CalenderTime.h"
#include "atn/Loader.h"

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
                GameSaveLoadCommon::GetSystemFileName(name, offset);
                mTransferBuffer.reset(new (MEMORY_TAG_1, "", "", 0) signed char[(request.mSize + 31) & ~31]);
                mLoad->Start(name, mTransferBuffer.get(), (request.mSize + 31) & ~31, offset);
                mState = STATE_LOAD;
            } else if (request.mType == REQUEST_SAVE) {
                char name[0x100];
                int offset;
                GameSaveLoadCommon::GetSystemFileName(name, offset);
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
        atn::Loader::Order()->SetNowLoading(0);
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

void SaveLoad::TakeSaveData() {
    mUnk48 = GameLoadTask::saveData_;
    mSlot = GameLoadTask::saveDataIndex_;
    mVersion = GameLoadTask::saveDataVersion_;
    GameLoadTask::saveData_ = 0;
}

void SaveLoad::WriteSaveData() {
    if (mUnk48 == 0 || mUnk54.get() == 0 || mSlot < 0) {
        return;
    }
    mUnk48->SetCrc();
    memcpy(mUnk54->mData, mUnk48, sizeof(GameSaveData));
    mUnk54->GetHeader()->Create(*mUnk54->GetData(), atn::GetCalenderTime());
    mUnk54->GetHeader()->SetMembers(GameLoadTask::backupHeader_);
    mUnk54->GetHeader()->mVersion = mVersion;
    mUnk54->GetHeader()->SetCrc();
    mRequests.push_back(Request(REQUEST_SAVE_SLOT, mUnk54.get(), mSlot));
}

int SaveLoad::IsProcessing() const {
    if (mState == STATE_IDLE && mRequests.empty()) {
        return 0;
    }
    return 1;
}

int SaveLoad::AddRequest(RequestType type, void* buffer, int size) {
    mRequests.push_back(Request(type, buffer, size));
    return 1;
}

}  // namespace MP
