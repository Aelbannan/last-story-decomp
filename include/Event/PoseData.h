#ifndef EVENT_POSEDATA_H
#define EVENT_POSEDATA_H

#include "Event/CommonDataW4.h"
#include "atn/LH_Binary.h"
#include "atn/SimpleVector.h"

namespace Event {

// Element of the list a PoseData owns. It has a constructor, which shows in the array header; its size is unknown.
struct PoseElement {
    PoseElement() {}

    int mUnk00;  // +0x00
};

class PoseData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded();

private:
    atn::LH_Binary* mPose;  // vtable 0x8078FBB0
    atn::SimpleVector<PoseElement>* mField1C;
};

}  // namespace Event

#endif  // EVENT_POSEDATA_H
