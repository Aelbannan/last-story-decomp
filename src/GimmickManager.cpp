#include "GimmickManager.h"

extern "C" {
void fn_800D2338(GimmickTaskBase* task);
void fn_803ED8F4(GimmickTaskBase* owner, GimmickTaskBase* task);
GimmickTaskBase* fn_80435CE4(GimmickManager* parent, int id, int flag);
GimmickTaskBase* fn_804093B4(GimmickManager* parent, int id, int flag);
int CheckCommonTask__13GimmickCommonFv(GimmickManager* manager);
}

GimmickManager::~GimmickManager() {
    lbl_8087F4A0 = 0;
}

bool GimmickManager::Query() {
    if (mState88 == 0) {
        mState88 = 1;
        mTask80 = fn_80435CE4(this, 63000, -1);
        mTask80->SetTaskPause(1);
        GimmickTaskBase* task80 = mTask80;
        if (mField48 != 0) {
            if (mField48 == task80) {
                GimmickTaskBase* next = mField48->mNext5C;
                if (next != 0) {
                    mField48 = next;
                } else {
                    mField48 = 0;
                }
            } else {
                fn_803ED8F4(mField48, task80);
            }
        }
        mTask84 = fn_804093B4(this, 18000, -1);
        mTask84->SetTaskPause(1);
        GimmickTaskBase* task84 = mTask84;
        if (mField48 != 0) {
            if (mField48 == task84) {
                GimmickTaskBase* next = mField48->mNext5C;
                if (next != 0) {
                    mField48 = next;
                } else {
                    mField48 = 0;
                }
            } else {
                fn_803ED8F4(mField48, task84);
            }
        }
    } else if (CheckCommonTask__13GimmickCommonFv(this) != 0) {
        mTask80->SetFlag4();
        mTask84->SetFlag4();
        return true;
    }
    return false;
}

void GimmickManager::LoopExecute() {
    if (mField6C != 0) {
        if (mField68->IsPaused()) {
            fn_800D2338(mField68);
            mField68 = 0;
            mField6C = 0;
        }
    }
}

void GimmickManager::Draw() {
}
