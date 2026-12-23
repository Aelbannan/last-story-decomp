#include "GimmickManager.h"
#include "GimmickCommon.h"
#include "MemoryTag.h"
#include "gmk/DropItem.h"
#include "gmk/SavePoint.h"

#include <string.h>

GimmickManager* GimmickManager::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) GimmickManager(parent);
    }
    return instance_;
}

GimmickManager::GimmickManager(atn::Task* parent)
    : atn::Task(parent),
      mHead(0),
      mCount(0),
      mSeTableArg0(2),
      mSeTableArg1(0),
      mSeTableArg2(0),
      mLoadSeTableTask(0),
      mSeTableLoading(0),
      mState(0) {
    mUnk74 = mFolder.CreateFolder("GimmickManager");
    mUnk78.Create(68, MEMORY_TAG_1);
    memset(&mUnk78[0], 0, mUnk78.size() * sizeof(atn::MindowsFolder*));
}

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
