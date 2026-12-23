#pragma once
#ifndef EVENT_ANIMATIONDATA_H
#define EVENT_ANIMATIONDATA_H

#include "Event/CommonData.h"
#include "atn/D2A_Task.h"

namespace Event {

class AnimationData : public CommonData {
public:
    AnimationData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), mType(0) { mObject = 0; }

    virtual void load();
    virtual void release();
    virtual int check() const;

    atn::D2A_Task* GetObject() const { return mObject; }
    int GetType() const { return mType; }

private:
    atn::D2A_Task* mObject;
    int mType;
};

}  // namespace Event

#endif  // EVENT_ANIMATIONDATA_H
