#pragma once
#ifndef EVENT_ACTIONCAMERASETTING_H
#define EVENT_ACTIONCAMERASETTING_H

#include "atn/SingletonNoStatic_Event/ActionCameraSetting_.h"

namespace Event {

struct SettingParamValue {
    int field0;
    union {
        int intValue;
        float value;
    };
};

struct SettingNode {
    unsigned char pad0[0x10];
    unsigned int field10;
    unsigned char pad14[4];
    unsigned int field18;
    int field1C;
    unsigned char pad20[0xC];
    SettingParamValue* values;
    int count;
};

struct SettingCameraRef {
    unsigned char pad0[0x10];
    int index;
    unsigned char pad14[0x184];
    float field198;
};

struct SettingCameraSub {
    unsigned char pad0[0x50];
    float field50;
    float field54;
    unsigned char pad58[0x1A4];
    float field1FC;
    unsigned char pad200[0x394];
};

struct SettingCameraSlot {
    unsigned char pad0[0xB4];
    float fieldB4;
    unsigned char padB8[0x10];
    SettingCameraSub sub;
};

class ActionCameraSetting : public atn::SingletonNoStatic_Event::ActionCameraSetting_ {
public:
    virtual int Update(SettingNode* node);
    virtual int Execute(SettingNode* node, int mode);
};

}  // namespace Event

extern Event::SettingCameraSlot* lbl_8087F540;
extern float lbl_80887E70;
extern float lbl_80887E78;
extern float lbl_80887E7C;

#endif  // EVENT_ACTIONCAMERASETTING_H
