#pragma once
#ifndef CHARAPOINTMOVE_H
#define CHARAPOINTMOVE_H

#include "atn/Vector3.h"

class CharaTask;

// sizeof 0xA8, constructor 0x80125320, which calls the reset at 0x8012539C.
// CharaTask holds one at +0x1030 and CharaAIData one at +0x0C.
// 0x80126214 and the other methods get its address in r3 (0x801399B8).
// The class name is in LastWorld_tools.rso; it is matched to this layout by the
// "invalid pointmove" messages of the CharaTask functions that drive it (0x8016F824).
class CharaPointMove {
public:
    CharaPointMove();

    void fn_8012539C();                 // back to no destination
    bool fn_80125474() const;           // is the destination usable
    int fn_801255C8();                  // the return type is that of its last calls
    void fn_80126214();                 // per-frame update
    void fn_80127D8C(int a, int b, int c);  // stops; the arguments go to CharaTask::fn_8016EB48
    bool fn_80127EF4();                 // stops unless bit 0 of mUnk48 is set
    // Each sets a destination. position is the present position, flags goes to mUnk48.
    void fn_80128508(int no, const atn::Vector3& position, int flags);           // point of GameScene::mUnk98, from 1
    void fn_801286F0(int no, const atn::Vector3& position, int flags);           // point of GameScene::mUnkAC, from 1
    void fn_80128818(int id, const atn::Vector3& position, int flags);           // gs::WarpPoint by id
    void fn_80128930(CharaTask* target, const atn::Vector3& position, int flags);
    void fn_80128A30(const atn::Vector3& target, const atn::Vector3& position, int flags, float a);
    void fn_80128B20(CharaTask* target, const atn::Vector3& position, int flags, float distance);
    void fn_80128C08(CharaTask* target, const atn::Vector3& position, int flags, float a);

    // Weak functions in the game, names unknown.
    int GetUnk2C() const { return mUnk2C; }                       // 0x8013C3F4
    int GetUnk94() const { return mUnk94; }                       // 0x8013C424
    const atn::Vector3& GetUnk58() const { return mUnk58; }       // 0x80139F58
    const atn::Vector3& GetUnk70() const { return mUnk70; }       // 0x8013C3FC
    void SetUnkA0(int a) { mUnkA0 = a; }  // 0x800EC24C, value of "movePointType="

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
    unsigned int mUnk48;      // +0x48, bit flags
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
