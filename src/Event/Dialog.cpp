#include "Event/Dialog.h"

#include "Event/DialogHead.h"
#include "MemoryTag.h"


namespace Event {

Dialog* Dialog::SetTask(atn::Task* parent) {
    return new (MEMORY_TAG_1, "", "", 0) Dialog(parent);
}

bool Dialog::Query() {
    for (int i = 0; i < mHeadNum; i++) {
        if (mHeads[i].mTask != 0) {
            if (!mHeads[i].mTask->IsQueriedTask()) {
                return false;
            }
            mHeads[i].mTask->SetTaskPause(0);
            mHeads[i].mTask->FreezeTask();
        }
    }
    if (!mButton->IsQueriedTask()) {
        return false;
    }
    if (mFilter.IsLoading() != 0) {
        return false;
    }
    mButton->FreezeTask();
    mButton->SetLoop(0);
    return true;
}

Dialog::~Dialog() {}

void Dialog::LoopExecute() {}

}  // namespace Event
