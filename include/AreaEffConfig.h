#ifndef AREAEFFCONFIG_H
#define AREAEFFCONFIG_H

#include "atn/LoadHandle.h"
#include "atn/Task.h"

namespace Event {

class PoseObj : public atn::LoadHandle {
public:
    virtual void VFunc01(const char* name);
};

}  // namespace Event

class AreaEffConfig : public atn::Task {
public:
    virtual ~AreaEffConfig();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    struct Info;

    struct InfoArray {
        unsigned int mCount;  // +0x00
        Info* mItems;         // +0x04

        ~InfoArray();
    };

    Event::PoseObj mPoseObj;  // +0x48
    InfoArray mInfos;         // +0x50
    float mFloats[16];        // +0x58
};

#endif  // AREAEFFCONFIG_H
