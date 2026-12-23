#pragma once
#ifndef CHARAPOINTMOVE_H
#define CHARAPOINTMOVE_H

#include "atn/Vector3.h"

class CharaTask;

// sizeof 0xA8, constructor 0x80125320, which calls the reset at 0x8012539C.
// CharaTask holds one at +0x1030 and CharaAIData one at +0x0C.
// The class name is in LastWorld_tools.rso; it is matched to this layout by the
// "invalid pointmove" messages of the CharaTask functions that drive it (0x8016F824).
class CharaPointMove {
public:
    CharaPointMove();

    // Weak functions in the game, names unknown.
    const atn::Vector3& GetUnk58() const { return mUnk58; }  // 0x80139F58
    int GetUnk2C() const { return mUnk2C; }                  // 0x8013C3F4
    void SetUnkA0(int a) { mUnkA0 = a; }  // 0x800EC24C, the name is unknown

    int mUnk00;               // +0x00
    int mUnk04;               // +0x04
    int mUnk08;               // +0x08
    int mUnk0C;               // +0x0C
    atn::Vector3 mUnk10;      // +0x10
    int mUnk1C;               // +0x1C
    int mUnk20;               // +0x20
    CharaTask* mTarget;       // +0x24, its position is read
    float mUnk28;             // +0x28
    int mUnk2C;               // +0x2C, initially 1
    atn::Vector3 mUnk30;      // +0x30
    float mUnk3C;             // +0x3C
    int mUnk40;               // +0x40
    int mUnk44;               // +0x44, previous mUnk40
    int mUnk48;               // +0x48
    atn::Vector3 mUnk4C;      // +0x4C, copied from the owner's or target's position
    atn::Vector3 mUnk58;      // +0x58
    atn::Vector3 mUnk64;      // +0x64
    atn::Vector3 mUnk70;      // +0x70
    atn::Vector3 mUnk7C;      // +0x7C, initially (0, 0, 1)
    float mUnk88;             // +0x88
    float mUnk8C;             // +0x8C
    int mUnk90;               // +0x90
    int mUnk94;               // +0x94
    int mUnk98;               // +0x98
    float mUnk9C;             // +0x9C
    int mUnkA0;               // +0xA0
    CharaTask* mOwner;        // +0xA4
};

#endif  // CHARAPOINTMOVE_H
