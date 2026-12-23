#include "GimmickManager.h"
#include "GimmickCommon.h"
#include "gmk/DropItem.h"
#include "gmk/SavePoint.h"

GimmickManager::~GimmickManager() {
    GimmickManager::instance_ = 0;
}

bool GimmickManager::Query() {
    if (mState == 0) {
        mState = 1;
        mUnk80 = gmk::SavePoint::SetTask(this, 63000, -1);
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
        mUnk84 = gmk::DropItem::SetTask(this, 18000, -1);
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
    } else if (IsChildTaskAllQueried() != 0) {
        mUnk80->FreezeTask();
        mUnk84->FreezeTask();
        return true;
    }
    return false;
}

void GimmickManager::LoopExecute() {
    if (mSeTableLoading != 0) {
        if ((mLoadSeTableTask->GetFlags() & 2) == 2) {
            mLoadSeTableTask->DeleteTask();
            mLoadSeTableTask = 0;
            mSeTableLoading = 0;
        }
    }
}

void GimmickManager::Draw() {
}
