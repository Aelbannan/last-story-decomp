#pragma once
#ifndef EVENT_ACTIONCAMERACHANGE_H
#define EVENT_ACTIONCAMERACHANGE_H

#include "atn/SingletonNoStatic_Event/ActionCameraChange_.h"

namespace Event {

struct ChangeParamValue {
    int field0;
    int value;
};

struct ChangeNode {
    unsigned char pad0[0x10];
    int field10;
    unsigned char pad14[4];
    int field18;
    int field1C;
    unsigned char pad20[0xC];
    ChangeParamValue* values;
    int count;
    unsigned char pad34[4];
    int field38;
};

struct ChangeVec3 {
    float x;
    float y;
    float z;
};

struct ChangeSlot {
    unsigned char pad0[0xD0];
    ChangeVec3 vecA;
    ChangeVec3 vecB;
    unsigned char padE8[0x220];
    int field308;
    unsigned char pad30C[0x350];
};

struct ChangeMgr {
    ChangeSlot slots[4];
    unsigned char pad1970[0xC8];
    int field1A38;
};

struct ChangeGlobal {
    unsigned char pad0[4];
};

struct ChangeGlobal2 {
    unsigned char pad0[4];
};

class ActionCameraChange : public atn::SingletonNoStatic_Event::ActionCameraChange_ {
public:
    virtual int Update(ChangeNode* node);
    virtual int Execute(ChangeNode* node, int mode);
};

}  // namespace Event

extern Event::ChangeMgr* lbl_8087F540;
extern Event::ChangeGlobal* lbl_8087EF70;
extern Event::ChangeGlobal2* lbl_8087EE98;
extern float lbl_80887ED4;
extern float lbl_80887ED4;

#endif  // EVENT_ACTIONCAMERACHANGE_H
