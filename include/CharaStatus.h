#pragma once
#ifndef CHARASTATUS_H
#define CHARASTATUS_H

#include "atn/static_vector.h"
#include "db/CharaParamBase.h"

#include <string.h>

class CharaTask;

// What a character has got by experience and items, sizeof 0x7C, cleared as one block (0x8012AE50). Inventory uses the
// same type for the growth of a member, which 0x8013354C fills. The name is in LastWorld_tools.rso, and so are
// LearnSkill, ForgetSkill and IsLearnedSkill.
struct CharaGrowth {
    CharaGrowth() { memset(this, 0, sizeof(*this)); }

    // Inlined in 0x80449ABC.
    CharaGrowth& operator+=(const CharaGrowth& other) {
        mTotalExp += other.mTotalExp;
        mExp += other.mExp;
        mLv += other.mLv;
        mMaxHP += other.mMaxHP;
        mAtk += other.mAtk;
        mMAtk += other.mMAtk;
        mDef += other.mDef;
        mMDef += other.mMDef;
        mAgi += other.mAgi;
        for (int i = 0; i < 4; i++) {
            mLearned[i] |= other.mLearned[i];
        }
        return *this;
    }

    // Bit of mLearned. Inlined in GameTask.cpp.
    bool IsLearnedSkill(int no) const {
        return (mLearned[no / 32] & GetMask(no)) == GetMask(no);
    }

    // Inlined in 0x803701E0; the name of GetMask is descriptive.
    static unsigned int GetMask(int no) { return 1 << (no % 32); }
    void LearnSkill(int no) { mLearned[no / 32] |= GetMask(no); }
    void ForgetSkill(int no) { mLearned[no / 32] &= ~GetMask(no); }

    int mTotalExp;                   // +0x00, all experience
    int mExp;                        // +0x04, experience since the last level
    float mLv;                       // +0x08, levels, added to CharaParamBase::mLv
    float mMaxHP;                    // +0x0C, added to mMaxHP
    float mAtk;                      // +0x10, added to ParamCommon::mAtk
    float mMAtk;                     // +0x14, added to ParamCommon::mMAtk
    float mDef;                      // +0x18, added to ParamCommon::mDef
    float mMDef;                     // +0x1C, added to ParamCommon::mMDef
    int mAgi;                        // +0x20, added to CharaParamBase::mAgi
    int mUnk24[8];                   // +0x24, never used
    unsigned int mLearned[4];        // +0x44, 128 bits, one for every number of a db::SkillGrowth
    unsigned int mEffectValues[10];  // +0x54, values of the growth effects from number 8 on;
                                     // the first one raises the tension
};

namespace db {
struct Item;
struct Skill;
struct SkillBase;

namespace wp {

struct SP {
    SP() : mType(0), mValue(0), mCondition(0), mArgument(0), mRate(0) {}

    int mType;       // +0x00
    int mValue;      // +0x04
    int mCondition;  // +0x08
    int mArgument;   // +0x0C
    int mRate;       // +0x10
};

struct BuffSP {
    BuffSP() : mSP(0), mSource(0), mOwner(0), mCount(-1), mUnk10(0) {}
    // Inlined in 0x8010C00C.
    BuffSP(const SP* sp, unsigned int source, const CharaTask* owner, int count, int c)
        : mSP(sp), mSource(source), mOwner(owner), mCount(count), mUnk10(c) {}

    const SP* mSP;             // +0x00
    unsigned int mSource;       // +0x04
    const CharaTask* mOwner;   // +0x08, 0x8013407C removes the entries of the owner itself
    int mCount;                // +0x0C, initially -1, debug text "SP [%s] count=%d"
    int mUnk10;  // +0x10, only set by the constructor
};

}  // namespace wp
}  // namespace db

// sizeof 0x240 (the constructor clears that many bytes); vtable 0x8077A710, destructor 0x8012AFE8. The names of the
// members are descriptive here and in the next class, unless a comment names a text for them.
class CharaStatusBase {
public:
    // Bits of mCondition, mPermanentCondition, mImmuneCondition and of db::SkillBase::Condition::mFlags. Names from the
    // table at 0x807375C0 (sConditionNames in CharaTask.cpp, in the order of the bits), which the debug text
    // "COND [%s] count=%d" shows; COND_BOMB has no text there, its name follows StartBombDead.
    enum {
        COND_POISON = 1 << 0,           // "ポイズン", dead at the end of the time
        COND_CONFUSION = 1 << 1,        // "混乱"
        COND_SILENCE = 1 << 2,          // "サイレンス"
        COND_SLOW = 1 << 3,             // "スロウ"
        COND_SLEEP = 1 << 4,            // "スリープ"
        COND_DEAD = 1 << 5,             // "死亡"
        COND_STONE = 1 << 6,            // "石化"
        COND_PARALYSIS = 1 << 7,        // "マヒ"
        COND_SHADE = 1 << 8,            // "シェード"
        COND_WEAK_SLOW = 1 << 9,        // "弱スロウ"
        COND_LEVEL_DOWN = 1 << 10,      // "レベルダウン"
        COND_HATE = 1 << 11,            // "HATE集中影響"
        COND_INVINCIBLE = 1 << 12,      // "擬似無敵"
        COND_DARKNESS = 1 << 13,        // "暗闇"
        COND_DIZZY = 1 << 14,           // "フラフラ"
        COND_BETOBETO = 1 << 15,        // "ベトベト"
        COND_CHARM = 1 << 16,           // "チャーム"
        COND_PSYCHO = 1 << 17,          // "精神異常"
        COND_SHIELD_BREAK = 1 << 18,    // "盾破壊"
        COND_GUARD_BREAK = 1 << 19,     // "ガードブレイク"
        COND_CURSE = 1 << 20,           // "呪い"
        COND_FRIENDLY_FIRE = 1 << 21,   // "味方に当たる"
        COND_WEAK_POISON = 1 << 22,     // "弱いポイズン"
        COND_GATHERING_SLOW = 1 << 23,  // "ギャザリングスロウ"
        COND_STOP = 1 << 24,            // "ストップ"
        COND_SLIP = 1 << 25,            // "スリップ"
        COND_NO_SKILL_GAUGE = 1 << 26,  // "スキルゲージ溜まらない"
        COND_BOMB = 1 << 31
    };

    CharaStatusBase();
    virtual ~CharaStatusBase();

    // Weak function in the game, name descriptive: copies the whole object with memcpy.
    void Copy(const CharaStatusBase& other) { memcpy(this, &other, sizeof(CharaStatusBase)); }  // 0x8052C668

    // 0x8029F3AC: mHP as a part of its maximum. The name is descriptive.
    float GetHPRate() const { return mBaseParam.mMaxHP > 0 ? mHP / mBaseParam.mMaxHP : 0.0f; }
    // Weak function in the game, name descriptive: is condition 4 set.
    bool IsSilence() const { return (mCondition & COND_SILENCE) == COND_SILENCE; }  // 0x8029597C
    // Weak function in the game, name descriptive: are all bits of condition set.
    bool CheckCondition(unsigned int condition) const { return (mCondition & condition) == condition; }  // 0x8013A16C

    // Inlined in 0x804FB96C, the name is descriptive.
    bool HasImmuneCondition(unsigned int flags) const { return (mImmuneCondition & flags) == flags; }

    int IsDead() const { return (mCondition >> 5) & 1; }    // 0x80139F4C, name descriptive
    int IsHateGathered() const { return (mCondition >> 11) & 1; }  // 0x80151188, name descriptive

    // Inlined four times in 0x800E62AC. The name is descriptive.
    float GetMPRate() const { return mBaseParam.mMaxMP > 0 ? mMP / mBaseParam.mMaxMP : 0.0f; }
    // Weak functions in the game: is one of two conditions set.
    // 0x80267B30, name descriptive
    bool IsDefenseDown() const {
        return (mCondition & COND_GUARD_BREAK) == COND_GUARD_BREAK || (mCondition & COND_STOP) == COND_STOP;
    }
    // 0x80316F74, name descriptive
    bool IsSlow() const {
        return (mCondition & COND_SLOW) == COND_SLOW || (mCondition & COND_WEAK_SLOW) == COND_WEAK_SLOW;
    }
    // Inlined at 0x80307404, 0x803074BC and 0x8030756C.
    bool IsSlowOrStopped() const {  // name descriptive: slow, gathering slow or stop
        return IsSlow() || (mCondition & COND_GATHERING_SLOW) == COND_GATHERING_SLOW ||
               (mCondition & COND_STOP) == COND_STOP;
    }

    // Names of members without a debug text in the comment are descriptive.
    // Some enemies divide (float)mHP by the maximum, others plain mHP. The cast changes no value, but
    // the registers of several functions need it (0x8025E930, 0x8028B47C, 0x802EB61C); a getter does not give them all.
    float mHP;                         // +0x04, debug label "HP"
    float mMP;                         // +0x08, debug label "MP"
    unsigned int mCondition;           // +0x0C, condition flags
    unsigned int mPermanentCondition;  // +0x10, bit flags
    unsigned int mSkillFlags;          // +0x14
    unsigned int mImmuneCondition;     // +0x18, bit flags
    int mLevelOffset;                  // +0x1C
    float mUnk20;                      // +0x20, never read
    float mUnk24;                      // +0x24, never read
    CharaParamBase mNakedParam;        // +0x28, result of CalcNakedParam
    CharaParamBase mBaseParam;         // +0xE8, starts as a copy of mNakedParam, then has modifiers applied, result of
                                       // CalcBaseParam
    CharaGrowth mGrowth;               // +0x1A8
    int mLife;                         // +0x224, debug text "Life %d"
    float mTension;                    // +0x228, the word of AddTension
    int mUnk22C;                       // +0x22C, never used
    unsigned char mHiddenArmor;        // +0x230, 4 bits, set by 0x80134774
    unsigned char mArmorEffect;        // +0x231, copied with the class at 0x8028D5C8, like the next one
    unsigned char mUnk232[14];  // +0x232, never used
};

// sizeof 0x43C (CharaTask +0x7D4 up to +0xC10); vtable 0x8077A6F0,
// constructor 0x8012B0B0, destructor 0x8012B3A8.
class CharaStatus : public CharaStatusBase {
public:
    CharaStatus();
    virtual ~CharaStatus();

    // Weak functions in the game, the names are descriptive.
    void SetArmorEffect(unsigned char armorEffect) { mArmorEffect = armorEffect; }  // 0x804D6404
    // inlined in 0x800E9110 and 0x800E62AC
    const atn::static_vector<SkillPack, 4>& GetSkillPacks() const { return mSkillPacks; }
    void SetSkillPack(unsigned int index, const SkillPack& pack) { mSkillPacks[index] = pack; }  // 0x803396FC
    void SetOwner(CharaTask* owner) { mOwner = owner; }                             // 0x8052C670
    // Inlined in 0x8010B398: the loops there add base and offset at every use, as with GetArmsList of CharaTask.
    atn::static_vector<db::wp::SP, 6>& GetSPs() { return mSPs; }
    const atn::static_vector<db::wp::BuffSP, 8>& GetBuffSPs() const { return mBuffSPs; }
    void ClearBuffSPs() { mBuffSPs.clear(); }                                       // 0x8052C678
    void SetTensionRate(float tensionRate) { mTensionRate = tensionRate; }          // 0x80265804

    // The condition is a bit number tested in mCondition; the time is in frames.
    void SetCondition(unsigned int condition, int permanent);  // 0x8013310C
    int GetSlowStage() const;  // inlined in 0x8012DB04, the name is descriptive
    void ClearCondition(unsigned int condition);          // 0x8013322C
    // The names of the next functions are those of LastWorld_tools.rso whose signature and
    // purpose fit; the condition functions follow each other there in this order.
    // 0x8012F440
    int SetConditionChange(unsigned int condition, int time, int clear, int damage, int instant, int permanent,
                           int show);
    float GetTensionTime() const { return mTensionTime; }
    void SetLevelGuardCount(int count) { mLevelGuardCount = count; }  // inlined, name in LastWorld_tools.rso
    int GetLevelGuardCount() const { return mLevelGuardCount; }  // inlined in 0x805AC75C, the name is descriptive

    // Inlined in 0x803E0E10, the name is descriptive: mLevelGuardCount without the one that a death uses up right now.
    int GetRestLevelGuardCount() const {
        int count = mLevelGuardCount;
        if (mHP == 0.0f) {
            count--;
            if (count > 0) {
                return count;
            }
            return 0;
        }
        return count;
    }
    float GetTensionTimeMax() const { return mTensionTimeMax; }  // inlined in 0x803E0E10
    bool HasTensionTime() const { return GetTensionTime() > 0.0f; }  // inlined at 0x801A5D3C
    void AddTension(float rate);     // 0x8012F034, adds to mTension
    void CalcNakedParam();           // 0x8012B3E8, mNakedParam from the level
    void CalcBaseParam();            // 0x8012B988, mBaseParam from mNakedParam and the equipment
    void ResetHpMp();                // 0x8012D8B8, also clears the conditions
    int GetNextLevelExp(int level);  // 0x801334CC
    // The names are descriptive.
    int GetRestExp();  // 0x8012B028, name descriptive: experience that is missing for the next level
    // Fills the values that depend on the level: those of the growth curve at the given level, which stays in a range.
    // 0x8012C6D4, name descriptive
    void CalcLevelParam(CharaParamBase* param, int level, int levelOffset, int curveId);
    // 0x8012CE4C, name descriptive: learns or forgets the db::SkillGrowth of the level
    void UpdateLevelSkills(int playerType);
    void SetPlayerSkills();  // 0x8012D180, name descriptive: the skills of a player character at its level
    void AddParam(ParamCommon* param, const ParamCommon* add);  // 0x8012D628, name descriptive
    // 0x8012D714, name descriptive: adds the mean of two
    void AddMeanParam(ParamCommon* param, const ParamCommon* a, const ParamCommon* b);
    // Inlined 12 times in 0x8010B398, the name is descriptive.
    void AddSP(const db::wp::SP& sp) {
        if (!mSPs.full()) {
            mSPs.push_back(sp);
        }
    }
    float GetMotionSpeedRate() const;  // 0x8012DB04, name descriptive: speed of the motions, 1.0f is normal
    void SetDead();  // 0x8012DD70, name descriptive: the HP are used up
    void ApplyDamage(int damage, unsigned int condition, const db::SkillBase* skill);  // 0x8012DF7C, name descriptive
    void ApplyBufferedSkill(const db::SkillBase* skill);  // 0x8012E244, name descriptive
    bool IsInvincible() const;       // 0x8012E534, name descriptive: condition 0x1000
    // 0x8012E540, name descriptive: one frame: HP and MP, timers of the conditions and the buffs
    void Update();
    void AddExplosion(float rate);   // 0x8012F188, name descriptive: adds to mExplosion
    float GetExplosion() const { return mExplosion; }  // inlined in 0x80149A30
    int GetExplosionStage() const;  // 0x8012F3D8, name descriptive: stage of mExplosion, 0 to 3
    void SetConditionWithTime(unsigned int condition, int time, int permanent);  // 0x80133130, name descriptive
    // 0x801333A4, name descriptive: mConditionTimes of the condition, -1 if there is none
    int GetConditionCount(unsigned int condition) const;
    void ClampHpMp();  // 0x801333E4, name descriptive: keeps HP and MP between 0 and the maximum
    // 0x8013354C, name descriptive: adds experience, returns the number of new levels
    int AddExp(int exp, CharaGrowth* growth);
    void SetLevelOffset(int levelOffset);  // 0x80133B30, name descriptive
    int CalcLevel(int useTableInMp) const;  // 0x80133BD8, name descriptive: the level that is shown
    // A negative argument stands for any value.
    void RemoveWeaponSP(int id, int condition);  // 0x80133E24, name descriptive: removes one entry of mSPs
    db::wp::SP* FindWeaponSP(int id);      // 0x80133EE8, name descriptive: element of mSPs with this id or null
    int CalcWeaponSPTotal(int id, int condition) const;  // 0x80133F18, name descriptive: sum of mValue in mSPs
    int GetWeaponSPNum(int id, int condition) const;  // 0x80133F6C, name descriptive: number of entries in mSPs
    db::wp::BuffSP* FindBuff(int id, unsigned int source);
    void AddBuffSP(const db::wp::BuffSP& buff, int merge);  // 0x80133FBC, name descriptive
    void ClearBuffSP();  // 0x8013407C, name descriptive: removes the buffs of the owner
    // 0x80134134, name descriptive: element of mBuffSPs with this id or null
    const db::wp::BuffSP* FindBuffSP(int id) const;
    int CalcBuffSPTotal(int id, int condition) const;  // 0x80134168, name descriptive: sum of SP::mValue in mBuffSPs
    int CalcBuffSPRateTotal(int id, int condition) const;  // 0x801341B8, name descriptive: sum of SP::mRate in mBuffSPs
    // Tests of CharaParam::mJob and mJobType of the owner.
    bool IsJobFighter() const;  // 0x80134208, name descriptive: 0 or 1
    bool IsJobDoubleSword() const;  // 0x80134234, name descriptive: mJobType is JOB_TYPE_DOUBLE_SWORD
    bool IsJobArcher() const;  // 0x80134250, name descriptive: 4
    bool IsJobMagic() const;   // 0x80134270, name descriptive: 2
    bool IsJobHeal() const;  // 0x80134290, name descriptive: 3
    // 0x801342B0, a second function with the code of IsJobHeal, tested right behind it; own name unknown
    bool IsJobHealSecond() const;
    void ApplyDoping(const db::Item* item, int growthKind);  // 0x801342D0, name descriptive
    void SetRandomLevelAdd();  // 0x8013459C, name descriptive
    // Clears the bit. Inlined in 0x8012CE4C, the name is descriptive.
    void ClearLearned(int no) {
        if (0 > no || no >= 128) {
            return;
        }
        if (IsLearnedSkill(no, 0)) {
            mGrowth.ForgetSkill(no);
        }
    }
    void LearnSkill(int no);  // 0x80134674, name descriptive: sets a bit of mGrowth.mLearned
    // 0x801346C8, name descriptive: tests a bit of mGrowth.mLearned; all callers pass 0 for a
    bool IsLearnedSkill(int no, int unused) const;
    void AddHateAttLv(int add);  // 0x80134724, name descriptive
    void SetHiddenArmor(int no, int on);  // 0x80134774, name descriptive: stores a bit of mHiddenArmor
    bool IsHiddenArmor(int no) const;     // 0x801347C8, name descriptive: tests a bit of mHiddenArmor
    // The parameters of a player character with other equipment, for the menus. A kind is 1 for a weapon and 2 for an
    // armor, the slot is its place and the number that of the ArmsParam or EquipParam.
    // 0x80134800, name descriptive
    CharaParamBase CalcEquipParam(int playerType, int kind0, int slot0, int number0, int kind1, int slot1, int number1);

private:
    void UpdateWeaponCondition();             // the condition of ArmsParam::mIsCursed; inlined, the name is descriptive
    void AddSkillParam(const db::SkillBase* skill);  // inlined in 0x8012E244, the name is descriptive
    int GetBuffNum(int id);                   // entries of mBuffSPs with this id; inlined, the name is descriptive

public:
    int mSkillImmuneCondition;                       // +0x240
    float mShownHP;                                  // +0x244, copy of mHP
    int mUnk248;                                     // +0x248, only set by the constructor
    int mConditionTimes[32];                         // +0x24C, timer per condition bit
    atn::static_vector<SkillPack, 4> mSkillPacks;    // +0x2CC
    CharaTask* mOwner;                               // +0x2F0
    float mTensionTime;                              // +0x2F4, tested by HasTensionTime at 0x801A5D3C
    float mTensionTimeMax;                           // +0x2F8
    float mTensionRate;                              // +0x2FC
    int mLevelGuardCount;                            // +0x300, deaths left that cost no life
    atn::static_vector<db::wp::SP, 6> mSPs;          // +0x304
    atn::static_vector<db::wp::BuffSP, 8> mBuffSPs;  // +0x380
    int mLevelAdd;                                   // +0x424
    float mDefenseDownRate;                                   // +0x428
    float mExplosion;                                // +0x42C, debug text "Explosion %.3f"
    int mHateAttLv;                                  // +0x430, debug text "HateAtt: Lv%d"
    float mHateAttTime;                              // +0x434
    float mHateAttRest;                              // +0x438
};

#endif  // CHARASTATUS_H
