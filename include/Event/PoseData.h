#ifndef EVENT_POSEDATA_H
#define EVENT_POSEDATA_H

#include "Event/CommonData.h"
#include "atn/LH_Binary.h"
#include "atn/SimpleVector.h"
#include "atn/Vector3.h"

namespace Event {

// Element of the list a PoseData owns, sizeof 0x2C. The name is not known.
struct PoseElement {
    PoseElement() {}  // 0x8000FAE4

    int mUnk00;           // +0x00
    int mUnk04;           // +0x04
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    atn::Vector3 mUnk20;  // +0x20
};

class PoseData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

    // Reads the elements from the loaded file, once. Called at 0x80540624.
    void fn_80204230();

private:
    atn::LH_Binary* mPose;  // vtable 0x8078FBB0
    atn::SimpleVector<PoseElement>* mField1C;
};

}  // namespace Event

// Reads the lines NODE_EDIT of a text file.
extern "C" void fn_8008A00C(atn::SimpleVector<Event::PoseElement>* elements, const char* text, unsigned int size);

#endif  // EVENT_POSEDATA_H
