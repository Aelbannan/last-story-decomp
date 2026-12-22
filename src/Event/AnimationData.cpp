#include "Event/AnimationData.h"

#include "atn/D2A_Task.h"

extern "C" void fn_8006AD24(Event::String*, Event::String*);

extern const char lbl_8073E780[];

namespace Event {

void AnimationData::load() {
    CommonOwner* owner = mOwner;
    String name = mName;
    {
        String suffix(lbl_8073E780 + 1);
        fn_8006AD24(&name, &suffix);
    }
    mObject = atn::D2A_Task::SetTask(owner, name.c_str(), 0);
    mType = 1;
    mObject->SetTaskPause(1);
}

void AnimationData::release() {
    bool flag = ((mOwner->mFlags >> 26) & 1) != 0;
    if (mObject != 0) {
        if (flag && mType == 1) {
            mObject->DeleteTask();
            mObject = 0;
        }
        mObject = 0;
    }
}

int AnimationData::check() const {
    if (mType == 1 && mObject->IsQueriedTask()) {
        mObject->SetTaskPause(0);
        mObject->FreezeTask();
        return 1;
    }
    return 0;
}

}  // namespace Event
