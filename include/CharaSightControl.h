#pragma once
#ifndef CHARASIGHTCONTROL_H
#define CHARASIGHTCONTROL_H

#include "atn/Vector3.h"

// sizeof 0x7C, constructor 0x8012980C. Member names are the labels of the debug
// folder "Sight" that shows them (type, offset, speed, eyeType, eyeOffset, eyeSpeed).
class CharaSightControl {
public:
    CharaSightControl();

    int mUnk00;               // +0x00, pointer or int
    int mType;                // +0x04
    int mUnk08;               // +0x08
    atn::Vector3 mOffset;     // +0x0C
    atn::Vector3 mUnk18;      // +0x18
    float mUnk24;             // +0x24
    float mUnk28;             // +0x28
    float mUnk2C;             // +0x2C
    int mUnk30;               // +0x30, node index found by name
    unsigned char mUnk34;     // +0x34
    unsigned char mUnk35;     // +0x35
    short mUnk36;             // +0x36, initially 1
    float mSpeed;             // +0x38
    float mUnk3C;             // +0x3C
    float mUnk40;             // +0x40
    float mUnk44;             // +0x44
    float mUnk48;             // +0x48
    int mEyeType;             // +0x4C
    int mUnk50;               // +0x50
    atn::Vector3 mEyeOffset;  // +0x54
    atn::Vector3 mUnk60[2];   // +0x60, indexed
    float mEyeSpeed;          // +0x78
};

#endif  // CHARASIGHTCONTROL_H
