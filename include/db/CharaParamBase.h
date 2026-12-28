#pragma once
#ifndef DB_CHARAPARAMBASE_H
#define DB_CHARAPARAMBASE_H

#include <string.h>

// The part of a character parameter that CharaStatus copies. It is in a header of its own because db/CharaParam.cpp does not
// see CharaStatus::SetSkillPack: SkillPack::operator= (0x8020A808) comes after the tokenizer functions there. The file name is
// descriptive.

struct ParamCommon {
    ParamCommon()
        : mUnk00(0.0f), mUnk04(0.0f), mUnk08(0.0f), mUnk0C(0.0f), mUnk10(1.0f), mUnk14(1.0f),
          mUnk18(0.0f), mUnk1C(0.0f), mUnk20(0), mUnk24(0), mUnk28(0.0f), mUnk2C(0.0f),
          mUnk30(0), mUnk34(0) {
        for (int i = 0; i < 7; i++) {
            mUnk38[i] = 0.0f;
            mUnk54[i] = 0.0f;
        }
    }

    float mUnk00;     // +0x00
    float mUnk04;     // +0x04
    float mUnk08;     // +0x08
    float mUnk0C;     // +0x0C
    float mUnk10;     // +0x10
    float mUnk14;     // +0x14
    float mUnk18;     // +0x18
    float mUnk1C;     // +0x1C
    int mUnk20;       // +0x20, no column in equip_param.csv
    int mUnk24;       // +0x24, no column in equip_param.csv
    float mUnk28;     // +0x28
    float mUnk2C;     // +0x2C
    int mUnk30;       // +0x30
    int mUnk34;       // +0x34
    float mUnk38[7];  // +0x38, one column, separated
    float mUnk54[7];  // +0x54, only chara_param.csv has a column for it
    int mUnk70[2];    // +0x70, copied, but neither the constructors nor the parsers write it
};

// sizeof 0xC0: the block 0x8012C6D4 copies as a unit out of the character parameter
// table. The type name is in LastWorld_tools.rso; that it is this block is inferred.
// 0x8012D628 combines two blocks: +0x10 and +0x14 multiply, +0x00..+0x34 otherwise add.
class CharaParamBase : public ParamCommon {
public:
    CharaParamBase()
        : mUnk78(1), mUnk7C(0), mUnk80(0), mUnk84(0), mUnk88(0),
          mUnk8C(0.0f), mUnk90(0.0f), mUnk94(0), mUnk98(0), mUnk9C(0) {}

    // Weak function in the game, name descriptive.
    bool CheckParamFlag(unsigned int mask) const { return (mUnk9C & mask) == mask; }  // 0x801404E0
    void SetParamFlag(unsigned int flags) { mUnk9C |= flags; }  // 0x802660FC, name descriptive
    void fn_802660EC(unsigned int flags) { mUnk9C &= ~flags; }  // 0x802660EC

    int mUnk78;        // +0x78
    int mUnk7C;        // +0x7C
    int mUnk80;        // +0x80
    int mUnk84;        // +0x84, bit flags
    int mUnk88;        // +0x88
    float mUnk8C;      // +0x8C
    float mUnk90;      // +0x90
    int mUnk94;        // +0x94
    int mUnk98;        // +0x98
    unsigned int mUnk9C;  // +0x9C
    int mUnkA0[8];     // +0xA0, copied but never written by the constructor; type unknown
};

struct SkillPack {
    SkillPack() { memset(this, 0, sizeof(*this)); }  // inlined in 0x800E2F20
    SkillPack(int id) {                              // 0x80339718
        memset(this, 0, sizeof(*this));
        mUnk00[0] = id;
    }

    int mUnk00[2];  // +0x00, numbers of two skills, the second one is 0 for most
};

#endif  // DB_CHARAPARAMBASE_H
