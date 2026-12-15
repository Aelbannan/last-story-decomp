#ifndef MP_TEXT_H
#define MP_TEXT_H

#include "atn/Task.h"
#include "Event/PoseData.h"

namespace MP {

struct TextSlot {
    unsigned int mField00;
    unsigned int mField04;
};

struct TextPose {
    unsigned int mField00;
    unsigned int mField04;
};

class Text : public atn::Task {
public:
    virtual ~Text();
    virtual bool Query();

private:
    TextSlot mSlots[313];  // +0x48
    TextPose mPose;        // +0xA10
};

}  // namespace MP

#endif  // MP_TEXT_H
