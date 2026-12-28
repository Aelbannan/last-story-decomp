#pragma once
#ifndef DB_CHARAPARAMBASE_H
#define DB_CHARAPARAMBASE_H

#include <string.h>

// The part of a character parameter that CharaStatus copies. It is in a header of its own because db/CharaParam.cpp does not
// see CharaStatus::SetSkillPack: SkillPack::operator= (0x8020A808) comes after the tokenizer functions there. The file name is
// descriptive.

struct ParamCommon {
    ParamCommon()
        : mAtk(0.0f), mMAtk(0.0f), mDef(0.0f), mMDef(0.0f), mGuardDefRate(1.0f), mGuardMDefRate(1.0f),
          mCriticalRate(0.0f), mGuardPower(0.0f), mShotMax(0), mReloadTime(0), mRange(0.0f), mSpread(0.0f),
          mPower(0), mPowerResist(0) {
        for (int i = 0; i < 7; i++) {
            mUnk38[i] = 0.0f;
            mAttributeRates[i] = 0.0f;
        }
    }

    float mAtk;                // +0x00, debug text "Atk %.2f"
    float mMAtk;               // +0x04, debug text "MAtk %.2f"
    float mDef;                // +0x08, debug text "Def %.2f"
    float mMDef;               // +0x0C, debug text "MDef %.2f"
    float mGuardDefRate;       // +0x10
    float mGuardMDefRate;      // +0x14
    float mCriticalRate;       // +0x18
    float mGuardPower;         // +0x1C, 0: the guard does not work
    int mShotMax;              // +0x20, no column in equip_param.csv
    int mReloadTime;           // +0x24, no column in equip_param.csv
    float mRange;              // +0x28
    float mSpread;             // +0x2C
    int mPower;                // +0x30
    int mPowerResist;          // +0x34
    float mUnk38[7];           // +0x38, one column, separated; never read
    float mAttributeRates[7];  // +0x54, only chara_param.csv has a column for it
    int mUnk70[2];             // +0x70, never used
};

// sizeof 0xC0: the block 0x8012C6D4 copies as a unit out of the character parameter
// table. The type name is in LastWorld_tools.rso; that it is this block is inferred.
// 0x8012D628 combines two blocks: +0x10 and +0x14 multiply, +0x00..+0x34 otherwise add.
// The names of the members are descriptive, also in ParamCommon, unless a comment names a text for them.
class CharaParamBase : public ParamCommon {
public:
    CharaParamBase()
        : mLv(1), mLevelAdd(0), mUnk80(0), mMaxHP(0), mMaxMP(0),
          mHPRecovery(0.0f), mMPRecovery(0.0f), mAgi(0), mMaxLife(0), mFlags(0) {}

    // Bits of mFlags (column 「特殊フラグ」 of chara_param.csv), names descriptive from the uses. The others are not clear.
    enum {
        FLAG_NO_GRAVITY = 0x1,           // does not fall
        FLAG_NO_KYORO = 0x2,             // does not look around (CharaTask::IsEnableKyoro)
        FLAG_NO_COUNTER = 0x4,           // a guard against its attack does not become a counter
        FLAG_NO_OTTOTTO = 0x8,           // does not sway at an edge (CharaTask::StartOttotto)
        FLAG_NO_GUARD_MOTION = 0x10,     // no reaction when it guards or avoids
        FLAG_NO_FALL = 0x20,             // does not start to fall without a floor
        FLAG_CEILING = 0x40,             // hangs from the ceiling: everything upside down
        FLAG_NO_SWAP = 0x80,             // CharaTask::CanSwap refuses it
        FLAG_HIT_IN_MAGIC = 0x100,       // attacks also hit it during CTRL_SUB_MAGIC (CharaTask::IsIgnoreHit)
        FLAG_NO_WATER_EFFECT = 0x200,    // no effects of steps in water
        FLAG_NO_PHYSICAL_DAMAGE = 0x400,
        FLAG_NO_MAGIC_DAMAGE = 0x800,
        FLAG_NO_ATTACK_SETUP = 0x1000,   // no ACTION_MODE_ATTACK_SETUP
        FLAG_BATTLE_RESULT = 0x4000,     // BattleCharaTask::NotifyDefeat gives it to BattleResult
        FLAG_POISON_ATTACKER = 0x8000,   // who hits it gets COND_WEAK_POISON
        FLAG_NO_SILENCE = 0x10000,       // immune to COND_SILENCE
        FLAG_BOSS_LEVEL = 0x20000,       // level like that of a boss
        FLAG_RESIST_CIRCLE = 0x40000     // the circles of the enemies take hardly any HP
    };

    // Weak function in the game, name descriptive.
    bool CheckParamFlag(unsigned int mask) const { return (mFlags & mask) == mask; }  // 0x801404E0
    void SetParamFlag(unsigned int flags) { mFlags |= flags; }  // 0x802660FC, name descriptive
    void ClearFlag(unsigned int flags) { mFlags &= ~flags; }    // 0x802660EC, name descriptive

    int mLv;              // +0x78, debug text "Lv %d"
    int mLevelAdd;        // +0x7C
    int mUnk80;           // +0x80
    int mMaxHP;           // +0x84
    int mMaxMP;           // +0x88
    float mHPRecovery;    // +0x8C
    float mMPRecovery;    // +0x90
    int mAgi;             // +0x94, menu variable "oldAgi"
    int mMaxLife;         // +0x98
    unsigned int mFlags;  // +0x9C, bit flags
    int mUnkA0[8];        // +0xA0, copied but never written by the constructor; never used
};

struct SkillPack {
    SkillPack() { memset(this, 0, sizeof(*this)); }  // inlined in 0x800E2F20
    SkillPack(int id) {                              // 0x80339718
        memset(this, 0, sizeof(*this));
        mSkillIds[0] = id;
    }

    int mSkillIds[2];  // +0x00, numbers of two skills, the second one is 0 for most
};

#endif  // DB_CHARAPARAMBASE_H
