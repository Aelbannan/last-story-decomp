// Auto-generated scaffold for Event::ActionActorPosition
// primary vtable: 0x80794D48  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionActorPosition>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONACTORPOSITION
#define SCAFFOLD_EVENT_ACTIONACTORPOSITION

#include "atn/SingletonNoStatic_Event/ActionActorPosition_.h"

namespace Event {

struct PositionNode {
    unsigned char pad0[0x10];
    int field10;
    unsigned char pad14[4];
    int field18;
};

struct PositionRef {
    unsigned char pad0[0x10];
    int index;
    unsigned char pad14[0x184];
    float field198;
};

struct PositionSlot {
    unsigned char pad0[0xB4];
    float fieldB4;
};

class ActionActorPosition : public atn::SingletonNoStatic_Event::ActionActorPosition_ {
public:
    virtual int vfunc0(PositionNode* node);  // slot 0 0x805534A8
    virtual int vfunc1(PositionNode* node, int mode);  // slot 1 0x80552464
};

}  // namespace Event

extern Event::PositionSlot* lbl_8087F540;
extern float lbl_80887E30;

#endif
