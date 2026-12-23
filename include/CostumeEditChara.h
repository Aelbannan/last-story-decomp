#pragma once
#ifndef COSTUMEEDITCHARA_H
#define COSTUMEEDITCHARA_H

#include "atn/Matrix3x4.h"
#include "atn/Model.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

namespace atn {
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

// sizeof 0x4B0. Creator 0x801E7FF8, constructor 0x801E807C, destructor 0x801E81DC, vtable 0x807828C8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class CostumeEditChara : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk48;

    CostumeEditChara(atn::Task* parent, int arg1, int arg2);
    virtual ~CostumeEditChara();  // slot 0, 0x801E81DC
    virtual bool Query();         // slot 1, 0x801E8244
    virtual void LoopExecute();   // slot 2, 0x801E8534
    virtual void Draw();          // slot 3, 0x801E8F9C

    Unk48* mUnk48;                              // +0x48, 0x801E814C
    int mUnk4C;                                 // +0x4C, 0x801E8104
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
