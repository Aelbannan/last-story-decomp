#include "GimmickManager.h"

extern "C" {
extern GimmickManager* lbl_8087F4A0;
void fn_800D2338(atn::Task* task);
void fn_803ED8F4(GimmickTaskBase* owner, GimmickTaskBase* task);
GimmickTaskBase* fn_80435CE4(GimmickManager* parent, int id, int flag);
GimmickTaskBase* fn_804093B4(GimmickManager* parent, int id, int flag);
int CheckCommonTask__13GimmickCommonFv(GimmickManager* manager);
}

GimmickManager::~GimmickManager() {
    lbl_8087F4A0 = 0;
}

bool GimmickManager::Query() {
    if (mState == 0) {
        mState = 1;
        mUnk80 = fn_80435CE4(this, 63000, -1);
        mUnk80->SetTaskPause(1);
        GimmickTaskBase* task80 = mUnk80;
        if (mHead != 0) {
            if (mHead == task80) {
                GimmickTaskBase* next = mHead->mNext5C;
                if (next != 0) {
                    mHead = next;
                } else {
                    mHead = 0;
                }
            } else {
                fn_803ED8F4(mHead, task80);
            }
        }
        mUnk84 = fn_804093B4(this, 18000, -1);
        mUnk84->SetTaskPause(1);
        GimmickTaskBase* task84 = mUnk84;
        if (mHead != 0) {
            if (mHead == task84) {
                GimmickTaskBase* next = mHead->mNext5C;
                if (next != 0) {
                    mHead = next;
                } else {
                    mHead = 0;
                }
            } else {
                fn_803ED8F4(mHead, task84);
            }
        }
    } else if (CheckCommonTask__13GimmickCommonFv(this) != 0) {
        mUnk80->SetFlag4();
        mUnk84->SetFlag4();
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
