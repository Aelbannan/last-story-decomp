#pragma once
#ifndef EVENT_ANIMATIONDATA_H
#define EVENT_ANIMATIONDATA_H

#include "Event/CommonData.h"

namespace Event {

// The playing animation inside a model task. The name is not known.
struct AnimationPlayer {
    unsigned char mUnk00[0x48];  // +0x00
    float mUnk48;                // +0x48: last frame
    unsigned char mUnk4C[0x58];  // +0x4C
    unsigned int mUnkA4Rest0 : 3;
    unsigned int mUnkA4Loop : 1;  // +0xA4
    unsigned int mUnkA4Rest1 : 28;
    float mUnkA8;                // +0xA8: current frame
    float mUnkAC;                // +0xAC: speed
};

struct AnimationObject : atn::Task {
public:
    using atn::Task::mFlags;

    bool IsStopped() const { return (mFlags & 4) == 4; }

    unsigned char mUnk48[0x10];  // +0x48
    AnimationPlayer mPlayer;     // +0x58
};

class AnimationData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

    AnimationObject* GetObject() const { return mObject; }
    int GetType() const { return mType; }

private:
    AnimationObject* mObject;
    int mType;
};

}  // namespace Event

#endif  // EVENT_ANIMATIONDATA_H
