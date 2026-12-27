#include "atn/Pad.h"

#include "MemoryTag.h"
#include "atn/WiiPad.h"

namespace atn {

// Channels of the ports.
static const WiiPad::Channel sUnk80732898[] = {
    WiiPad::CHANNEL_0,
    WiiPad::CHANNEL_1,
    WiiPad::CHANNEL_2,
    WiiPad::CHANNEL_3,
};

// WiiPad numbers of the keys.
static const int sUnk807328A8[] = {
    3,  2,  0,  1,  11, 10, 14, 4,  12, 13, 16, 17, 9,  8,  4,  12, 15,
    15, 24, 24, 24, 24, 24, 20, 21, 22, 23, 24, 24, 24, 24, 18, 19, 0,
};

// WiiPad axes of the sticks: with the nunchuk, then with the classic controller.
static const int sUnk80732930[] = {0, 1, 0, 1, 4, 5, 6, 7, 8, 9};
static const int sUnk80732958[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

Pad* Pad::instance_;

void Pad::fn_800A5508() {
    WiiPad::fn_800DDA70();
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) Pad;
    }
}

void Pad::fn_800A5554() {
    WiiPad::instance_->fn_800DDD18();
}

int Pad::Press(Port port, Key key) const {
    return WiiPad::instance_->fn_800DEEDC(sUnk80732898[port], sUnk807328A8[key]);
}

int Pad::fn_800A5584(Port port, Key key) const {
    return WiiPad::instance_->fn_800DEF04(sUnk80732898[port], sUnk807328A8[key]);
}

int Pad::Repeat(Port port, Key key) const {
    return WiiPad::instance_->fn_800DEF2C(sUnk80732898[port], sUnk807328A8[key]);
}

int Pad::On(Port port, Key key) const {
    return WiiPad::instance_->fn_800DEF54(sUnk80732898[port], sUnk807328A8[key]);
}

int Pad::fn_800A55FC(Port port, Key key) const {
    return !WiiPad::instance_->fn_800DEF54(sUnk80732898[port], sUnk807328A8[key]);
}

float Pad::fn_800A5648(Port port, Key key) const {
    float value = 0.0f;
    value += WiiPad::instance_->fn_800DEF7C(sUnk80732898[port], sUnk807328A8[key]);
    return value;
}

float Pad::Analog(Port port, AnalogStick stick, int axis) const {
    float value = 0.0f;
    switch (stick) {
        case ANALOG_STICK_0:
        case ANALOG_STICK_1:
            if (fn_800A58D0(port) == 1) {
                value += WiiPad::instance_->fn_800DEF94(sUnk80732898[port], sUnk80732958[stick]);
            } else if (!axis || !WiiPad::instance_->fn_800DEF54(sUnk80732898[port], WiiPad::KEY_FS_Z)) {
                value += WiiPad::instance_->fn_800DEF94(sUnk80732898[port], sUnk80732930[stick]);
            }
            break;
        case ANALOG_STICK_2:
        case ANALOG_STICK_3:
            if (fn_800A58D0(port) == 1) {
                value += WiiPad::instance_->fn_800DEF94(sUnk80732898[port], sUnk80732958[stick]);
            } else if (axis && WiiPad::instance_->fn_800DEF54(sUnk80732898[port], WiiPad::KEY_FS_Z)) {
                value += WiiPad::instance_->fn_800DEF94(sUnk80732898[port], sUnk80732930[stick]);
            }
            break;
        case ANALOG_STICK_4:
        case ANALOG_STICK_5:
        case ANALOG_STICK_6:
            value += WiiPad::instance_->fn_800DEF94(sUnk80732898[port], sUnk80732930[stick]);
            break;
        default:
            value += WiiPad::instance_->fn_800DEF94(sUnk80732898[port], sUnk80732930[stick]);
            break;
    }
    return value;
}

int Pad::fn_800A5870(Port port, AnalogStick stick, float value) const {
    int result = 0;
    if (WiiPad::instance_->fn_800DEFAC(sUnk80732898[port], sUnk80732930[stick], value)) {
        result = 1;
    }
    return result;
}

unsigned int Pad::fn_800A58D0(Port port) const {
    return WiiPad::instance_->IsClassic(sUnk80732898[port]);
}

int Pad::fn_800A58F8(Port port) const {
    return WiiPad::instance_->IsUnk2(sUnk80732898[port]);
}

int Pad::fn_800A5920(Port port, int a) const {
    for (int key = 0; key < 23; key++) {
        if (!a && (key == KEY_17 || key == KEY_16)) {
            continue;
        }
        if (Press(port, (Key)key)) {
            return 1;
        }
    }
    if (WiiPad::instance_->fn_800DEEDC(sUnk80732898[port], WiiPad::KEY_18)) {
        return 1;
    }
    return WiiPad::instance_->fn_800DEEDC(sUnk80732898[port], WiiPad::KEY_19) != 0;
}

int Pad::fn_800A59F0(Port port) const {
    for (int stick = 0; stick < 4; stick++) {
        float value = 0.0f;
        value += WiiPad::instance_->fn_800DEF94(sUnk80732898[port], sUnk80732930[stick]);
        if (value > 0.1f) {
            return 1;
        }
    }
    return 0;
}

int Pad::fn_800A5AA4(Port port) const {
    for (int stick = 0; stick < 4; stick++) {
        if (WiiPad::instance_->fn_800DEFAC(sUnk80732898[port], sUnk80732930[stick], 1.0f)) {
            return 1;
        }
    }
    return 0;
}

void Pad::fn_800A5B30(int minutes) {
    WiiPad::instance_->fn_800DF16C(minutes);
}

int Pad::fn_800A5B38() const {
    return WiiPad::instance_->fn_800DF1D0();
}

}  // namespace atn
