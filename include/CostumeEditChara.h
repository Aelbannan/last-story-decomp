#pragma once
#ifndef COSTUMEEDITCHARA_H
#define COSTUMEEDITCHARA_H

#include "atn/Matrix3x4.h"
#include "atn/Model.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

class CharaTask;

namespace atn {
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

// sizeof 0x4B0. Creator 0x801E7FF8, constructor 0x801E807C, destructor 0x801E81DC, vtable 0x807828C8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class CharaTask;

class CostumeEditChara : public atn::Task {
public:
    CostumeEditChara(atn::Task* parent, int arg1, int arg2);
    virtual ~CostumeEditChara();  // slot 0, 0x801E81DC
    virtual bool Query();         // slot 1, 0x801E8244
    virtual void LoopExecute();   // slot 2, 0x801E8534
    virtual void Draw();          // slot 3, 0x801E8F9C

    // The character with the number of the player at a place of the page; parent 0: none.
    static CostumeEditChara* fn_801E7FF8(atn::Task* parent, CharaTask* chara, int playerType);  // 0x801E7FF8

    void fn_801E9164();                                              // 0x801E9164: empty, before it is deleted
    void fn_801E9168(atn::Vector3 position);                         // 0x801E9168: sets mUnk47C
    void fn_801E917C(atn::Vector3 position);                         // 0x801E917C: sets mUnk47C and mUnk488
    void fn_801E91A0(atn::Vector3 rotation);                         // 0x801E91A0: sets mUnk8C
    bool fn_801E91B4();                                              // 0x801E91B4: is it at mUnk488
    void fn_801E9218(atn::Vector3 rotation, atn::Vector3 scale);     // 0x801E9218: shows it
    void fn_801E92D4(atn::Vector3 target, atn::Vector3 position);    // 0x801E92D4: lets it walk

    // Inlined in 0x801CE148 and 0x801CD648; the names are descriptive.
    int GetPlayerType() const { return mUnk4C; }
    void SetUnk488(atn::Vector3 position) { mUnk488 = position; }
    void SetUnk4A0(atn::Vector3 offset) { mUnk4A0 = offset; }

    CharaTask* mUnk48;                          // +0x48, 0x801E814C, may be 0, passed to 0x801DC42C
    int mUnk4C;                                 // +0x4C, 0x801E8104, type of the player
    atn::Matrix3x4 mUnk50;                      // +0x50, copied at 0x801E82E0
    atn::Vector3 mUnk80;                        // +0x80, 0x801E86D8
    float mUnk8C;                               // +0x8C, 0x801E80D0
    float mUnk90;                               // +0x90, 0x801E80D4
    float mUnk94;                               // +0x94, 0x801E80D8
    float mUnk98;                               // +0x98, 0x801E80DC
    float mUnk9C;                               // +0x9C, 0x801E80E0
    float mUnkA0;                               // +0xA0, 0x801E80E4
    atn::Model mUnkA4;                          // +0xA4, constructed at 0x801E80E8
    atn::D2A_TaskInstanceBase<32, 8>* mUnk474;  // +0x474, data/d2anime/equip_face.d2a
    int mUnk478;                                // +0x478, 0x801E8C5C
    atn::Vector3 mUnk47C;                       // +0x47C, 0x801E8128
    atn::Vector3 mUnk488;                       // +0x488, 0x801E813C
    atn::Vector3 mUnk494;                       // +0x494, 0x801E8144
    atn::Vector3 mUnk4A0;                       // +0x4A0, 0x801E8118
    unsigned char mUnk4AC[0x4];                 // +0x4AC, unknown
};

#endif  // COSTUMEEDITCHARA_H
