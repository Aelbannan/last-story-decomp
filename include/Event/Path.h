#pragma once
#ifndef EVENT_PATH_H
#define EVENT_PATH_H

#include "Event/CommonData.h"
#include "Unk8032AF90.h"
#include "std/vector.h"

namespace Event {
class Path : public CommonData {
public:
    virtual int check() const;
    virtual void release();
    virtual void load();

    // The members follow the constructor and the destructor of Event::Camera (0x80112254, 0x8047DC98). sizeof 0x84.
    int mUnk18;               // +0x18: 1
    String mUnk1C;            // +0x1C
    std::vector<atn::Vector3> mUnk28;  // +0x28
    Unk8032AF90 mUnk34;       // +0x34
};
}  // namespace Event

#endif  // EVENT_PATH_H
