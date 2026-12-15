#include "Event/AnimationData.h"

extern "C" void fn_800D2338(Event::AnimationObject*);
extern "C" void fn_8006AD24(Event::String*, Event::String*);
extern "C" Event::AnimationObject* D3CreateModel__3atnFPQ23atn7D3AnimePci(
    Event::CommonOwner*, const char*, int);

extern const char lbl_8073E780[];

namespace Event {

void AnimationData::load() {
    CommonOwner* owner = mOwner;
    String name = mName;
    {
        String suffix(lbl_8073E780 + 1);
        fn_8006AD24(&name, &suffix);
    }
    mObject = D3CreateModel__3atnFPQ23atn7D3AnimePci(owner, name.c_str(), 0);
    mType = 1;
    mObject->SetTaskPause(1);
}

void AnimationData::release() {
    bool flag = ((mOwner->mFlags >> 26) & 1) != 0;
    if (mObject != 0) {
        if (flag && mType == 1) {
            fn_800D2338(mObject);
            mObject = 0;
        }
        mObject = 0;
    }
}

int AnimationData::check() const {
    if (mType == 1 && (mObject->mFlags & 2) == 2) {
        mObject->SetTaskPause(0);
        mObject->mFlags |= 4;
        return 1;
    }
    return 0;
}

}  // namespace Event
