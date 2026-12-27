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

    // Weak function in the game, name unknown.
    bool fn_801404E0(unsigned int mask) const { return (mUnk9C & mask) == mask; }  // 0x801404E0
    void fn_802660FC(unsigned int flags) { mUnk9C |= flags; }  // 0x802660FC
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

// What a character has got by experience and items, sizeof 0x7C, cleared as one block (0x8012AE50). Inventory uses the
// same type for the growth of a member, which 0x8013354C fills. The name is descriptive.
struct CharaGrowth {
    CharaGrowth() { memset(this, 0, sizeof(*this)); }

    // Inlined in 0x80449ABC.
    CharaGrowth& operator+=(const CharaGrowth& other) {
        mUnk00 += other.mUnk00;
        mUnk04 += other.mUnk04;
        mUnk08 += other.mUnk08;
        mUnk0C += other.mUnk0C;
        mUnk10 += other.mUnk10;
        mUnk14 += other.mUnk14;
        mUnk18 += other.mUnk18;
        mUnk1C += other.mUnk1C;
        mUnk20 += other.mUnk20;
        for (int i = 0; i < 4; i++) {
            mUnk44[i] |= other.mUnk44[i];
        }
        return *this;
    }

    // Bit of mUnk44. Inlined in GameTask.cpp, the name is descriptive.
    bool IsLearned(int no) const {
        unsigned int bit = 1 << (no % 32);
        return (mUnk44[no / 32] & bit) == bit;
    }

    // Inlined in 0x803701E0, the names are descriptive.
    static unsigned int GetMask(int no) { return 1 << (no % 32); }
    void Learn(int no) { mUnk44[no / 32] |= GetMask(no); }
    void Forget(int no) { mUnk44[no / 32] &= ~GetMask(no); }

    int mUnk00;               // +0x00, all experience
    int mUnk04;               // +0x04, experience since the last level
    float mUnk08;             // +0x08, levels, added to CharaParamBase::mUnk78
    float mUnk0C;             // +0x0C, added to mUnk84, the maximum of the HP
    float mUnk10;             // +0x10, added to mUnk00
    float mUnk14;             // +0x14, added to mUnk04
    float mUnk18;             // +0x18, added to mUnk08
    float mUnk1C;             // +0x1C, added to mUnk0C
    int mUnk20;               // +0x20, added to mUnk94
    int mUnk24[8];            // +0x24, no typed access seen
    unsigned int mUnk44[4];   // +0x44, 128 bits, one for every number of a db::SkillGrowth
    unsigned int mUnk54[10];  // +0x54, values of the growth effects from number 8 on
};

struct SkillPack {
    SkillPack() { memset(this, 0, sizeof(*this)); }  // inlined in 0x800E2F20
    SkillPack(int id) {                              // 0x80339718
        memset(this, 0, sizeof(*this));
        mUnk00[0] = id;
    }

    int mUnk00[2];  // +0x00, numbers of two skills, the second one is 0 for most
};

namespace db {
struct Item;
struct Skill;
struct SkillBase;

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
    // Inlined in 0x8010C00C.
    BuffSP(const SP* sp, unsigned int a, const CharaTask* owner, int b, int c)
        : mUnk00(sp), mUnk04(a), mUnk08(owner), mUnk0C(b), mUnk10(c) {}

    const SP* mUnk00;          // +0x00
    unsigned int mUnk04;       // +0x04
    const CharaTask* mUnk08;   // +0x08, 0x8013407C removes the entries of the owner itself
    int mUnk0C;                // +0x0C, initially -1
    int mUnk10;  // +0x10
};

}  // namespace wp
}  // namespace db

// sizeof 0x240 (the constructor clears that many bytes); vtable 0x8077A710, destructor 0x8012AFE8.
class CharaStatusBase {
public:
    CharaStatusBase();
    virtual ~CharaStatusBase();

    // Weak function in the game, name unknown: copies the whole object with memcpy.
    void fn_8052C668(const CharaStatusBase& other) { memcpy(this, &other, sizeof(CharaStatusBase)); }  // 0x8052C668

    // 0x8029F3AC: mHP as a part of its maximum.
    float fn_8029F3AC() const { return mUnkE8.mUnk84 > 0 ? mHP / mUnkE8.mUnk84 : 0.0f; }
    // Weak function in the game, name unknown: is condition 4 set.
    bool fn_8029597C() const { return (mUnk0C >> 2) & 1; }  // 0x8029597C
    // Weak function in the game, name unknown: are all bits of condition set.
    bool fn_8013A16C(unsigned int condition) const { return (mUnk0C & condition) == condition; }  // 0x8013A16C

    // Inlined in 0x804FB96C, the name is descriptive.
    bool HasUnk18(unsigned int flags) const { return (mUnk18 & flags) == flags; }

    int GetUnk0C_20() const { return (mUnk0C >> 5) & 1; }    // 0x80139F4C
    int GetUnk0C_800() const { return (mUnk0C >> 11) & 1; }  // 0x80151188

    // Inlined at 0x80246D30 and 0x80251570. The name is descriptive.
    float GetHPRate() const { return mUnkE8.mUnk84 > 0 ? mHP / mUnkE8.mUnk84 : 0.0f; }
    // Inlined four times in 0x800E62AC. The name is descriptive.
    float GetUnk08Rate() const { return mUnkE8.mUnk88 > 0 ? mUnk08 / mUnkE8.mUnk88 : 0.0f; }
    // Weak functions in the game, names unknown: is one of two conditions set.
    bool fn_80267B30() const { return (mUnk0C & 0x80000) == 0x80000 || (mUnk0C & 0x1000000) == 0x1000000; }  // 0x80267B30
    bool fn_80316F74() const { return (mUnk0C & 8) == 8 || (mUnk0C & 0x200) == 0x200; }                      // 0x80316F74
    // Inlined at 0x80307404, 0x803074BC and 0x8030756C.
    bool IsUnkA() const {
        return fn_80316F74() || (mUnk0C & 0x800000) == 0x800000 || (mUnk0C & 0x1000000) == 0x1000000;
    }

    bool fn_80139F4C() const { return (mUnk0C >> 5) & 1; }  // 0x80139F4C, weak, name unknown: is condition 5 set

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
    CharaGrowth mGrowth;       // +0x1A8
    int mUnk224;               // +0x224
    float mUnk228;             // +0x228
    int mUnk22C;               // +0x22C, no typed access seen
    unsigned char mUnk230;     // +0x230, 4 bits, set by 0x80134774
    unsigned char mUnk231;     // +0x231, copied with the class at 0x8028D5C8, like the next one
    unsigned char mUnk232[14]; // +0x232
};

// sizeof 0x43C (CharaTask +0x7D4 up to +0xC10); vtable 0x8077A6F0,
// constructor 0x8012B0B0, destructor 0x8012B3A8.
class CharaStatus : public CharaStatusBase {
public:
    CharaStatus();
    virtual ~CharaStatus();

    // Weak functions in the game, names unknown.
    void SetUnk231(unsigned char a) { mUnk231 = a; }                                // 0x804D6404
    const atn::static_vector<SkillPack, 4>& GetUnk2CC() const { return mUnk2CC; }  // inlined in 0x800E9110 and 0x800E62AC
    void SetSkillPack(unsigned int index, const SkillPack& pack) { mUnk2CC[index] = pack; }  // 0x803396FC
    void SetOwner(CharaTask* owner) { mOwner = owner; }                             // 0x8052C670
    void ClearUnk380() { mUnk380.clear(); }                                         // 0x8052C678
    void SetUnk2FC(float a) { mUnk2FC = a; }                                        // 0x80265804

    // The condition is a bit number tested in mUnk0C; the time is in frames.
    void SetCondition(unsigned int condition, int a);     // 0x8013310C
    int GetSlowStage() const;  // inlined in 0x8012DB04, the name is descriptive
    void ClearCondition(unsigned int condition);          // 0x8013322C
    // The names of the next functions are those of LastWorld_tools.rso whose signature and
    // purpose fit; the condition functions follow each other there in this order.
    int SetConditionChange(unsigned int condition, int a, int b, int c, int d, int e, int f);  // 0x8012F440
    float GetUnk2F4() const { return mUnk2F4; }
    // Inlined in 0x803E0E10, the name is descriptive: mUnk300 without the frame that is running after the death.
    int GetRestTime() const {
        int time = mUnk300;
        if (mHP == 0.0f) {
            time--;
            if (time > 0) {
                return time;
            }
            return 0;
        }
        return time;
    }
    float GetUnk2F8() const { return mUnk2F8; }  // inlined in 0x803E0E10
    bool HasUnk2F4() const { return GetUnk2F4() > 0.0f; }  // inlined at 0x801A5D3C
    void AddTension(float rate);     // 0x8012F034, adds to mUnk228
    void CalcNakedParam();           // 0x8012B3E8, mUnk28 from the level
    void CalcBaseParam();            // 0x8012B988, mUnkE8 from mUnk28 and the equipment
    void ResetHpMp();                // 0x8012D8B8, also clears the conditions
    int GetNextLevelExp(int level);  // 0x801334CC
    // Names unknown.
    int fn_8012B028();         // experience that is missing for the next level
    // Fills the values that depend on the level: those of the growth curve at the given level, which stays in a range.
    void fn_8012C6D4(CharaParamBase* param, int level, int levelOffset, int curveId);
    void fn_8012CE4C(int playerType);  // learns or forgets the db::SkillGrowth of the level
    void fn_8012D180();              // the skills of a player character at its level
    void fn_8012D628(ParamCommon* param, const ParamCommon* add);
    void fn_8012D714(ParamCommon* param, const ParamCommon* a, const ParamCommon* b);  // adds the mean of two
    // Inlined 12 times in 0x8010B398, the name is descriptive.
    void AddSP(const db::wp::SP& sp) {
        if (!mUnk304.full()) {
            mUnk304.push_back(sp);
        }
    }
    float fn_8012DB04() const;       // speed of the motions, 1.0f is normal
    void fn_8012DD70();              // the HP are used up
    void fn_8012DF7C(int a, unsigned int b, const db::SkillBase* skill);
    void fn_8012E244(const db::SkillBase* skill);
    bool fn_8012E534() const;        // condition 0x1000
    void fn_8012E540();              // one frame: HP and MP, timers of the conditions and the buffs
    void fn_8012F188(float rate);    // adds to mUnk42C
    float GetUnk42C() const { return mUnk42C; }  // inlined in 0x80149A30
    int fn_8012F3D8() const;         // stage of mUnk42C, 0 to 3
    void fn_80133130(unsigned int condition, int time, int a);
    int fn_801333A4(unsigned int condition) const;  // mUnk24C of the condition, -1 if there is none
    void fn_801333E4();              // keeps HP and MP between 0 and the maximum
    int fn_8013354C(int exp, CharaGrowth* growth);  // adds experience, returns the number of new levels
    void fn_80133B30(int levelOffset);
    int fn_80133BD8(int a) const;    // the level that is shown
    // A negative argument stands for any value.
    // Inlined in 0x804EFF78, the name is descriptive.
    void AddUnk304(const db::wp::SP& sp) {
        if (!mUnk304.full()) {
            mUnk304.push_back(sp);
        }
    }
    void fn_80133E24(int id, int a);       // removes one entry of mUnk304
    db::wp::SP* fn_80133EE8(int id);       // element of mUnk304 with this id or null
    int fn_80133F18(int id, int a) const;   // sum of mUnk04 in mUnk304
    int fn_80133F6C(int id, int a) const;   // number of entries in mUnk304
    db::wp::BuffSP* FindBuff(int id, unsigned int a);
    void fn_80133FBC(const db::wp::BuffSP& buff, int merge);
    void fn_8013407C();                    // removes the buffs of the owner
    const db::wp::BuffSP* fn_80134134(int id) const;   // element of mUnk380 with this id or null
    int fn_80134168(int id, int a) const;   // sum of mUnk04 in mUnk380
    int fn_801341B8(int id, int a) const;   // sum of mUnk10 in mUnk380
    // Tests of CharaParam::mUnk122 and mUnk11C of the owner.
    bool fn_80134208() const;  // 0 or 1
    bool fn_80134234() const;  // mUnk11C is 2
    bool fn_80134250() const;  // 4
    bool fn_80134270() const;  // 2
    bool fn_80134290() const;  // 3
    bool fn_801342B0() const;  // 3 as well
    void fn_801342D0(const db::Item* item, int a);
    void fn_8013459C();
    // Clears the bit. Inlined in 0x8012CE4C, the name is descriptive.
    void ClearLearned(int no) {
        if (0 > no || no >= 128) {
            return;
        }
        if (fn_801346C8(no, 0)) {
            mGrowth.Forget(no);
        }
    }
    void fn_80134674(int no);             // sets a bit of mUnk1EC
    bool fn_801346C8(int no, int a) const;  // tests a bit of mUnk1EC; all callers pass 0 for a
    void fn_80134724(int add);
    void fn_80134774(int no, int on);     // stores a bit of mUnk230
    bool fn_801347C8(int no) const;       // tests a bit of mUnk230
    // The parameters of a player character with other equipment, for the menus. A kind is 1 for a weapon and 2 for an
    // armor, the slot is its place and the number that of the ArmsParam or EquipParam.
    CharaParamBase fn_80134800(int playerType, int kind0, int slot0, int number0, int kind1, int slot1, int number1);

private:
    void UpdateWeaponCondition();             // the condition of ArmsParam::mUnkF0; inlined, the name is descriptive
    void AddSkillParam(const db::SkillBase* skill);  // inlined in 0x8012E244, the name is descriptive
    int GetBuffNum(int id);                   // entries of mUnk380 with this id; inlined, the name is descriptive

public:
    int mUnk240;                                 // +0x240
    float mUnk244;                               // +0x244, copy of mHP
    int mUnk248;                                 // +0x248
    int mUnk24C[32];                             // +0x24C, timer per condition bit
    atn::static_vector<SkillPack, 4> mUnk2CC;    // +0x2CC
    CharaTask* mOwner;                           // +0x2F0
    float mUnk2F4;                               // +0x2F4, tested by HasUnk2F4 at 0x801A5D3C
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
