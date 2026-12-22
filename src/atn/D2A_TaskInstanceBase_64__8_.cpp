#include "atn/D2A_TaskInstanceBase_64__8_.h"

extern "C" {
extern atn::D2A_TaskGlobal* lbl_8087F138;
extern float lbl_80882C90;
extern D2A_InstanceListGlobal_64__8* lbl_8087F148;
extern char lbl_8073E508[];

void fn_800D2338(atn::D2A_Task* task);
D2A_InstanceListGlobal_64__8* __nw__FUl9MemoryTagPCcPCci(int size, int flags, char* name, char* name2, int value);
void fn_801F54CC(atn::D2A_TaskInstanceBase_64__8_* instance);
void fn_801F465C(atn::D2A_Task* task, int flag);
}

namespace atn {

D2A_TaskInstanceBase_64__8_::~D2A_TaskInstanceBase_64__8_() {
    if (lbl_8087F148 == 0) {
        D2A_InstanceListGlobal_64__8* created = __nw__FUl9MemoryTagPCcPCci(3076, 1, lbl_8073E508, lbl_8073E508, 0);
        if (created != 0) created->mCount = 0;
        lbl_8087F148 = created;
    }
    D2A_Task* task = mTask;
    D2A_InstanceListGlobal_64__8* list = lbl_8087F148;
    for (unsigned int i = 0; i < list->mCount; i++) {
        if (list->mEntries[i].mTask == task) {
            D2A_InstanceList_64__8* entry = &list->mEntries[i];
            entry->mRefCount--;
            if (entry->mRefCount <= 0) {
                fn_800D2338(task);
                int idx = entry - list->mEntries;
                for (unsigned int j = idx; j < list->mCount - 1; j++) {
                    list->mEntries[j] = list->mEntries[j + 1];
                }
                list->mCount--;
            }
            break;
        }
    }
}

bool D2A_TaskInstanceBase_64__8_::Query() {
    if ((mTask->GetFlags() & 2) == 2) {
        mTask->SetTaskPause(0);
        mTask->SetFlag4();
        return true;
    }
    return false;
}

void D2A_TaskInstanceBase_64__8_::LoopExecute() {
    if (mField4E == 0) return;
    if (mTask == 0) return;
    if (mField4C == 0) return;
    mTimer = mTimer + mStep;
    float maxValue = mTask->mData.mField58;
    if (mTimer >= maxValue) {
        if (mField4D != 0) mTimer = mTimer - maxValue;
        else mTimer = maxValue;
    }
    if (mTimer < lbl_80882C90) {
        if (mField4D != 0) mTimer = mTimer + mTask->mData.mField58;
        else mTimer = lbl_80882C90;
    }
}

void D2A_TaskInstanceBase_64__8_::Draw() {
    if (mField4E != 0) {
        if (lbl_8087F138 != 0) {
            lbl_8087F138->mTask1AC = this;
        }
        fn_801F54CC(this);
        fn_801F465C(mTask, 1);
        if (lbl_8087F138 != 0) {
            lbl_8087F138->mTask1AC = 0;
        }
    }
}

}  // namespace atn
