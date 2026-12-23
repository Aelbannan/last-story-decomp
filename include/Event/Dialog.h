#pragma once
#ifndef EVENT_DIALOG_H
#define EVENT_DIALOG_H

#include "atn/D2A_Task.h"
#include "atn/Texture.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"

class CharaTask;

namespace Event {

class Actor;
class DialogHead;

// Window with the texts of an event and the heads of the characters. sizeof 0x1A0 (allocation in 0x802288D0),
// constructor 0x802280B4, primary vtable 0x807839E0.
class Dialog : public atn::Task {
public:
    static Dialog* SetTask(atn::Task* parent);  // 0x802288D0, name as in the other tasks

    explicit Dialog(atn::Task* parent);
    virtual ~Dialog();           // slot 0, 0x80229D20
    virtual bool Query();        // slot 1, 0x802296BC
    virtual void LoopExecute();  // slot 2, 0x80229DEC, empty
    virtual void Draw();         // slot 3, 0x80229AC0

    // The names of the parameters are descriptive.
    void fn_80228AF4(int place, const Actor* actor, int expression, int number, int length, int a);  // 0x80228AF4
    // Shows the head of a character at this place.
    void fn_80228AF8(int place, const Actor* actor, int expression, int number, int length, int a);  // 0x80228AF8
    void fn_80228CA0(int section, const wchar_t* text, int, int, int, int, int, float length, float scale,
                     int line);                    // 0x80228CA0: writes a line of the text
    void fn_80228FD8();                            // 0x80228FD8
    void fn_80229240();                            // 0x80229240
    CharaTask* fn_8022960C(const Actor* actor);    // 0x8022960C: head that shows this actor, 0 if there is none
    void fn_802297AC();                            // 0x802297AC

private:
    // The names of the nested types are descriptive.
    struct Head {
        Head() : mKey(0) {}

        unsigned int mKey;   // +0x00: made of the character and of the costume by 0x802280B4
        DialogHead* mTask;   // +0x04
    };

    struct Place {
        const float* mRate;  // +0x00: x and y as a part of the screen (0x80742E58)
        float mX;            // +0x04
        float mY;            // +0x08
        int mUnk0C;          // +0x0C: 0
    };

    struct Unk184 {
        Unk184() : mUnk00(5), mUnk04(0.0f) {}  // 0x8007A748

        int mUnk00;    // +0x00
        float mUnk04;  // +0x04
    };

    int mHeadNum;                         // +0x048
    Head mHeads[16];                      // +0x04C
    Place mPlaces[4];                     // +0x0CC
    atn::D2A_Task* mButton;               // +0x10C: ui_c_event_button.d2a
    int mUnk110;                          // +0x110: 0
    int mUnk114;                          // +0x114: -1
    int mUnk118;                          // +0x118: 0
    int mUnk11C;                          // +0x11C: -1
    atn::Texture mFilter;       // +0x120: ui_c_event_under_filter.texture
    int mFilterFrame;                     // +0x150: -1, the filter is drawn from 0 on (0x80229AC0)
    int mUnk154;                          // +0x154: 1
    int mUnk158;                          // +0x158: 0
    int mUnk15C;                          // +0x15C: 0
    int mUnk160;                          // +0x160: 1
    float mUnk164;                        // +0x164: 200
    float mUnk168;                        // +0x168: 500
    float mUnk16C;                        // +0x16C: 30
    float mUnk170;                        // +0x170: 10
    int mUnk174;                          // +0x174: 320
    int mUnk178;                          // +0x178: 224
    float mUnk17C;                        // +0x17C: 1.5
    float mUnk180;                        // +0x180: 1.5
    atn::SimpleArray<Unk184> mUnk184;     // +0x184: copy of mUnk190
    int mUnk18C;                          // +0x18C: 30
    atn::SimpleArray<Unk184> mUnk190;     // +0x190: eight elements with 5 and 1
    unsigned char mUnk198;                // +0x198: 0
    unsigned char mUnk199;                // +0x199: 0
};

}  // namespace Event

#endif  // EVENT_DIALOG_H
