#pragma once
#ifndef ATTACKRESULT_H
#define ATTACKRESULT_H

#include "atn/Vector3.h"

// Result of one hit, sizeof 0x98; first argument of BattleTask::Attack. The type name is in LastWorld_tools.rso.
// The constructor is inline (0x800F18CC in the BattleTask constructor) and ends with fn_800E2A24.
class AttackResult {
public:
    // Set by the constructor before the reset below. The type name is unknown.
    struct Unk64 {
        Unk64() : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(0), mUnk14(-1), mUnk18(-1), mUnk1C_F0(0) {}

        int mUnk00;                  // +0x00
        int mUnk04;                  // +0x04
        int mUnk08;                  // +0x08
        int mUnk0C;                  // +0x0C
        int mUnk10;                  // +0x10
        int mUnk14;                  // +0x14
        int mUnk18;                  // +0x18
        unsigned int mUnk1C_F0 : 4;  // +0x1C, the only bits that are cleared; may be several fields
        unsigned int mUnk1C_0F : 28;
    };

    int mUnk00;            // +0x00
    int mUnk04;            // +0x04
    int mUnk08;            // +0x08
    int mUnk0C;            // +0x0C
    atn::Vector3 mUnk10;   // +0x10
    atn::Vector3 mUnk1C;   // +0x1C
    atn::Vector3 mUnk28;   // +0x28
    int mUnk34;            // +0x34
    int mUnk38;            // +0x38
    int mUnk3C;            // +0x3C, 3
    int mUnk40;            // +0x40, -1
    int mUnk44;            // +0x44, 4
    int mUnk48;            // +0x48
    int mUnk4C;            // +0x4C, 1
    int mUnk50;            // +0x50
    int mUnk54;            // +0x54, -1
    int mUnk58;            // +0x58, -1
    float mUnk5C;          // +0x5C, 1
    float mUnk60;          // +0x60, 1
    Unk64 mUnk64;          // +0x64
    int mUnk84;            // +0x84, 3
    int mUnk88;            // +0x88, 2
    int mUnk8C;            // +0x8C
    int mUnk90;            // +0x90
    int mUnk94;            // +0x94
};

#endif  // ATTACKRESULT_H
