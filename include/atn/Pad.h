#pragma once
#ifndef ATN_PAD_H
#define ATN_PAD_H

namespace atn {

// Menu input of the four controllers, sizeof 1. The state itself is in atn::WiiPad.
// The type and method names are in LastWorld_tools.rso. The enumerators are not: they are named by value.
class Pad {
public:
    enum Port { PORT_0, PORT_1, PORT_2, PORT_3 };

    enum Key {
        KEY_0 = 0,    // up, like KEY_26 (menu cursor in MP::D2AMpMenuSetRule)
        KEY_1 = 1,    // down, like KEY_25
        KEY_2 = 2,    // like KEY_23
        KEY_3 = 3,    // like KEY_24
        KEY_4 = 4,    // decide
        KEY_5 = 5,    // cancel
        KEY_6 = 6,
        KEY_7 = 7,
        KEY_8 = 8,
        KEY_9 = 9,
        KEY_10 = 10,
        KEY_11 = 11,
        KEY_12 = 12,
        KEY_13 = 13,
        KEY_14 = 14,
        KEY_15 = 15,
        KEY_16 = 16,
        KEY_17 = 17,  // home button
        KEY_23 = 23,
        KEY_24 = 24,
        KEY_25 = 25,
        KEY_26 = 26,
        KEY_31 = 31,
        KEY_32 = 32,
        KEY_33 = 33  // no key (0x80122C70)
    };

    // The enumerators are named by value.
    enum AnalogStick {
        ANALOG_STICK_0,
        ANALOG_STICK_1,
        ANALOG_STICK_2,
        ANALOG_STICK_3,
        ANALOG_STICK_4,
        ANALOG_STICK_5,
        ANALOG_STICK_6,
        ANALOG_STICK_7,
        ANALOG_STICK_8,
        ANALOG_STICK_9
    };

    static void fn_800A5508();  // 0x800A5508: creates the instances of WiiPad and of this class
    void fn_800A5554();         // 0x800A5554: once per frame, calls WiiPad::fn_800DDD18

    int Press(Port port, Key key) const;   // 0x800A555C, down since this frame
    int fn_800A5584(Port port, Key key) const;  // 0x800A5584, one of the other states of the key
    int Repeat(Port port, Key key) const;  // 0x800A55AC, down since this frame or repeating
    int On(Port port, Key key) const;      // 0x800A55D4, held
    int fn_800A55FC(Port port, Key key) const;  // 0x800A55FC, not held
    float fn_800A5648(Port port, Key key) const;  // 0x800A5648, how far the key is pressed
    float Analog(Port port, AnalogStick stick, int axis) const;  // 0x800A56A8; the last argument is 0 or 1
    int fn_800A5870(Port port, AnalogStick stick, float value) const;  // 0x800A5870
    // 0x800A58D0, name descriptive: bit 0 of WiiPad +0x3C00; the callers pick the classic controller buttons if it is set.
    unsigned int IsClassicController(Port port) const;
    int fn_800A58F8(Port port) const;  // 0x800A58F8

    int fn_800A5920(Port port, int a) const;  // 0x800A5920
    int fn_800A59F0(Port port) const;         // 0x800A59F0
    int fn_800A5AA4(Port port) const;         // 0x800A5AA4
    void fn_800A5B30(int minutes);            // 0x800A5B30: time until the controllers turn off
    int fn_800A5B38() const;                  // 0x800A5B38: level of the batteries, 0x8046ECDC tests it for 1 or less

    static Pad* GetInstance() { return instance_; }  // 0x801156BC
    // A key of the first controller, 0 without a pad. Inlined, the names are descriptive.
    static int IsPress(Key key) { return instance_ != 0 ? instance_->Press(PORT_0, key) : 0; }
    static bool IsRepeat(Key key) { return instance_ != 0 ? instance_->Repeat(PORT_0, key) : 0; }

    static Pad* instance_;  // 0x8087EF70
};

}  // namespace atn

#endif  // ATN_PAD_H
