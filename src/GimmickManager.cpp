#include "GimmickManager.h"
#include "GimmickCommon.h"

extern "C" {
extern GimmickManager* lbl_8087F4A0;
void fn_800D2338(atn::Task* task);
GimmickCommon* fn_80435CE4(GimmickManager* parent, int id, int flag);
GimmickCommon* fn_804093B4(GimmickManager* parent, int id, int flag);
int CheckCommonTask__13GimmickCommonFv(GimmickManager* manager);  // atn::Task::IsChildTaskAllQueried
}

GimmickManager::~GimmickManager() {
    lbl_8087F4A0 = 0;
}

bool GimmickManager::Query() {
    if (mState == 0) {
        mState = 1;
        mUnk80 = fn_80435CE4(this, 63000, -1);
        mUnk80->SetTaskPause(1);
        GimmickCommon* task80 = mUnk80;
        if (mHead != 0) {
            if (mHead == task80) {
                GimmickCommon* next = mHead->mNext;
                if (next != 0) {
                    mHead = next;
                } else {
                    mHead = 0;
                }
            } else {
                mHead->fn_803ED8F4(task80);
            }
        }
        mUnk84 = fn_804093B4(this, 18000, -1);
        mUnk84->SetTaskPause(1);
        GimmickCommon* task84 = mUnk84;
        if (mHead != 0) {
            if (mHead == task84) {
                GimmickCommon* next = mHead->mNext;
                if (next != 0) {
                    mHead = next;
                } else {
                    mHead = 0;
                }
            } else {
                mHead->fn_803ED8F4(task84);
            }
        }
    } else if (CheckCommonTask__13GimmickCommonFv(this) != 0) {
        mUnk80->FreezeTask();
        mUnk84->FreezeTask();
        return true;
    }
    return false;
}

void GimmickManager::LoopExecute() {
    if (mSeTableLoading != 0) {
        if ((mLoadSeTableTask->GetFlags() & 2) == 2) {
            fn_800D2338(mLoadSeTableTask);
            mLoadSeTableTask = 0;
            mSeTableLoading = 0;
        }
    }
}

void GimmickManager::Draw() {
}
