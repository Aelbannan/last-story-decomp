#pragma once
#ifndef EVENT_ACTIONCAMERAINERTIA_H
#define EVENT_ACTIONCAMERAINERTIA_H

#include "atn/SingletonNoStatic_Event/ActionCameraInertia_.h"

namespace Event {

struct InertiaParamValue {
    int field0;
    float value;
};

struct InertiaNode {
    unsigned char pad0[0x10];
    int field10;
    unsigned char pad14[4];
    int field18;
    int field1C;
    unsigned char pad20[0xC];
    InertiaParamValue* values;
    int count;
};

struct InertiaCameraRef {
    unsigned char pad0[0x10];
    int index;
};

struct InertiaCameraSub {
    int field0;
    unsigned char pad4[0x590];
};

struct InertiaCameraSlot {
    unsigned char pad0[0xC8];
    InertiaCameraSub sub;
};

class ActionCameraInertia : public atn::SingletonNoStatic_Event::ActionCameraInertia_ {
public:
    virtual int Update(InertiaNode* node);
    virtual int Execute(InertiaNode* node, int mode);
};

}  // namespace Event

extern Event::InertiaCameraSlot* lbl_8087F540;

#endif  // EVENT_ACTIONCAMERAINERTIA_H
