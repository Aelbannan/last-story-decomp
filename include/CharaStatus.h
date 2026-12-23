#pragma once
#ifndef CHARASTATUS_H
#define CHARASTATUS_H

#include "atn/static_vector.h"

#include <string.h>

class CharaTask;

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

    int mUnk00;  // +0x00
    int mUnk04;  // +0x04
};

namespace db {
struct Skill;

namespace wp {

struct SP {
    SP() : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(0) {}

    int mUnk00;  // +0x00
    int mUnk04;  // +0x04
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C
    int mUnk10;  // +0x10
};

struct BuffSP {
    BuffSP() : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(-1), mUnk10(0) {}

    int mUnk00;  // +0x00
    int mUnk04;  // +0x04
    int mUnk08;  // +0x08
    int mUnk0C;  // +0x0C, initially -1
    int mUnk10;  // +0x10
};

}  // namespace wp
}  // namespace db

// sizeof 0x240 (the constructor clears that many bytes); vtable 0x8077A710, destructor 0x8012AFE8.
class CharaStatusBase {
public:
    CharaStatusBase();
    virtual ~CharaStatusBase();

    // 0x8029F3AC: mHP as a part of its maximum.
    float fn_8029F3AC() const { return mUnkE8.mUnk84 > 0 ? mHP / mUnkE8.mUnk84 : 0.0f; }
    // Weak function in the game, name unknown: is condition 4 set.
    bool fn_8029597C() const { return (mUnk0C >> 2) & 1; }  // 0x8029597C

    // Inlined at 0x80246D30 and 0x80251570. The name is descriptive.
    float GetHPRate() const { return mUnkE8.mUnk84 > 0 ? mHP / mUnkE8.mUnk84 : 0.0f; }
    // Weak functions in the game, names unknown: is one of two conditions set.
    bool fn_80267B30() const { return (mUnk0C & 0x80000) == 0x80000 || (mUnk0C & 0x1000000) == 0x1000000; }  // 0x80267B30
    bool fn_80316F74() const { return (mUnk0C & 8) == 8 || (mUnk0C & 0x200) == 0x200; }                      // 0x80316F74
    // Inlined at 0x80307404, 0x803074BC and 0x8030756C.
    bool IsUnkA() const {
        return fn_80316F74() || (mUnk0C & 0x800000) == 0x800000 || (mUnk0C & 0x1000000) == 0x1000000;
    }

    float mHP;                 // +0x04, debug label "HP"
    float mUnk08;              // +0x08
    unsigned int mUnk0C;       // +0x0C, condition flags
    unsigned int mUnk10;       // +0x10, bit flags
    unsigned int mUnk14;       // +0x14
    unsigned int mUnk18;       // +0x18, bit flags
    int mUnk1C;                // +0x1C
    float mUnk20;              // +0x20
    float mUnk24;              // +0x24
    CharaParamBase mUnk28;     // +0x28
    CharaParamBase mUnkE8;     // +0xE8, starts as a copy of mUnk28, then has modifiers applied
    // +0x1A8..+0x224 is cleared as one 0x7C-byte block of its own.
    // The types up to +0x1C4 and after +0x22C are those of the member copy in 0x8028D5C8.
    int mUnk1A8;               // +0x1A8
    int mUnk1AC;               // +0x1AC
    float mUnk1B0;             // +0x1B0
    float mUnk1B4;             // +0x1B4
    float mUnk1B8;             // +0x1B8
    float mUnk1BC;             // +0x1BC
    float mUnk1C0;             // +0x1C0
    float mUnk1C4;             // +0x1C4
    int mUnk1C8;               // +0x1C8
    int mUnk1CC[8];            // +0x1CC, no typed access seen
    int mUnk1EC[14];           // +0x1EC, indexed ints; the array's own end is not proven
    int mUnk224;               // +0x224
    float mUnk228;             // +0x228
    int mUnk22C;               // +0x22C
    unsigned char mUnk230;     // +0x230
    unsigned char mUnk231;     // +0x231
    unsigned char mUnk232[14]; // +0x232
};

// sizeof 0x43C (CharaTask +0x7D4 up to +0xC10); vtable 0x8077A6F0,
// constructor 0x8012B0B0, destructor 0x8012B3A8.
class CharaStatus : public CharaStatusBase {
public:
    CharaStatus();
    virtual ~CharaStatus();

    // The condition is a bit number tested in mUnk0C; the time is in frames.
    void SetCondition(unsigned int condition, int time);  // 0x8013310C
    void ClearCondition(unsigned int condition);          // 0x8013322C
    // Names unknown; the argument types are those of the callers.
    void fn_8012F034(float rate);
    void fn_80133130(unsigned int condition, int time, int a);
    void fn_80133B30(int levelOffset);
    void fn_8012D8B8();
    void fn_8012DF7C(int a, int b, const db::Skill* skill);
    void fn_8012F440(unsigned int condition, int a, int b, int c, int d, int e, int f);
    db::wp::SP* fn_80133EE8(int id);  // element of mUnk304 with this id or null

    int mUnk240;                                 // +0x240
    float mUnk244;                               // +0x244, copy of mHP
    int mUnk248;                                 // +0x248
    int mUnk24C[32];                             // +0x24C, timer per condition bit
    atn::static_vector<SkillPack, 4> mUnk2CC;    // +0x2CC
    CharaTask* mOwner;                           // +0x2F0
    float mUnk2F4;                               // +0x2F4
    float mUnk2F8;                               // +0x2F8
    float mUnk2FC;                               // +0x2FC
    int mUnk300;                                 // +0x300, timer
    atn::static_vector<db::wp::SP, 6> mUnk304;   // +0x304
    atn::static_vector<db::wp::BuffSP, 8> mUnk380;  // +0x380
    int mUnk424;                                 // +0x424
    float mUnk428;                               // +0x428
    float mUnk42C;                               // +0x42C
    int mUnk430;                                 // +0x430
    float mUnk434;                               // +0x434
    float mUnk438;                               // +0x438
};

#endif  // CHARASTATUS_H
