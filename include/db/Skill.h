#pragma once
#ifndef DB_SKILL_H
#define DB_SKILL_H

// Type names are in LastWorld_tools.rso (db::Skill, db::SkillBase, db::SkillBase::Condition, ...).
// The names of the members are descriptive. Offsets and types come from the
// constructor 0x8021A4E0 and the parser 0x80219F84, which reads one column after the other.
namespace atn {
class Csv;
class CsvU;
}  // namespace atn

namespace db {

// Common part of skill_param.csv and item_param.csv, sizeof 0xBC.
struct SkillBase {
    struct Effect {  // sizeof 0x60, copied as a block at 0x80597880
        int mDamage;                // +0x00
        int mDamageRand;            // +0x04
        int mMagicDamage;           // +0x08
        int mMagicDamageRand;       // +0x0C
        int mLifeOrLevelNum;        // +0x10, column 「レベルダメージ」, lives that it gives or levels that it takes
        float mAtkRate;             // +0x14
        float mMAtkRate;            // +0x18
        float mDefRate;             // +0x1C
        float mMDefRate;            // +0x20
        float mDamageRate;          // +0x24
        int mKnockBackPower;        // +0x28, column 「効果：ノックバック力」 of skill_param.csv
        float mRange;               // +0x2C, column 「効果：間合い補正（近距離射程）」 of skill_param.csv
        float mDistance;            // +0x30, column 「効果：遠距離射程」 of skill_param.csv
        int mBulletNum;             // +0x34, column 「効果：発射数」, added to CharaTask +0xFB4 for every shot
        float mBulletSpeed;         // +0x38, column 「効果：投射スピード」 of skill_param.csv
        float mAngle;               // +0x3C, column 「効果：角度」, converted from degrees by 0x801125F8
        float mWidth;               // +0x40, column 「効果：最大幅」 of skill_param.csv
        float mRadius;              // +0x44, column 「効果：半径」 of skill_param.csv
        int mDuration;              // +0x48, column 「効果：時間」, 100 by default
        int mEffectDelay;           // +0x4C, column 「効果：効果ディレイ」, only Skill has a column for it
        int mTargetType;            // +0x50, column 「効果：対象」, 6 by default, 4 in a Skill, 0 in an Item
        int mInterval;              // +0x54, column 「効果：攻撃間隔」, frames chr::ControlShoot waits after the shot
        int mSubSkillId;            // +0x58, column 「効果：付随マップ継続スキル」 of skill_param.csv
        int mLinkSkillId;  // +0x5C, column 「リンクスキル」, skill that follows when it hits; only Skill has a column for it

        float GetMAtkRate() const { return mMAtkRate; }  // inlined in 0x8003F538
    };

    struct Condition {  // one column "a:b"
        // 0x80151168, weak: are all bits of mask set? The name and the int are in LastWorld_tools.rso.
        bool Check(int mask) const { return (mFlags & mask) == mask; }

        unsigned int mFlags;        // +0x00, one column "a:b" together with mTime
        int mTime;                  // +0x04
    };

    struct Doping {
        // Values of mKind. Names from the words behind the numbers in the column 「ドーピングタイプ」 of item_param.csv. The file
        // does not use 8 and 9; GameUI::StartItemGet shows ID_DOPING_SKILL_HASTE and ID_DOPING_SKILL_GATHERING for
        // them.
        enum {
            KIND_NONE = 0, KIND_PATK = 1, KIND_PDEF = 2, KIND_MATK = 3, KIND_MDEF = 4, KIND_SPD = 5, KIND_HP = 6,
            KIND_SKILL_HASTE = 8, KIND_SKILL_GATHERING = 9, KIND_ARROW_DAMAGE = 11
        };
        int mKind;                  // +0x00, only Item has a column for it
        float mValue;               // +0x04, only Item has a column for it
    };

    SkillBase();  // 0x8021A4E0

    // 0x80219F84, name descriptive: reads the common columns. buffer and text are the memory for the texts of all
    // records, the last two parameters count what is used of them.
    void ReadParam(atn::Csv& csv, int version, char* buffer, wchar_t* text, int& bufferSize, int& textSize);
    // 0x80219F1C, name descriptive: adds the space for the two texts of one record.
    static void CountTextSize(atn::CsvU& csv, int& bufferSize, int& textSize);
    // 0x8021A5F8, name descriptive: reads the two texts.
    void ReadText(atn::CsvU& csv, int version, char* buffer, wchar_t* text, int& bufferSize, int& textSize);

    signed char mKind;           // +0x00, 0 in a Skill, 1 in an Item, 2 until one of them sets it
    // Values of mType (column of skill_param.csv), names descriptive from the uses; SkillBase starts with 12.
    enum {
        TYPE_ATTACK = 0,
        TYPE_MAGIC = 1,
        TYPE_RECOVER = 2,         // undoes conditions
        TYPE_SUPPORT = 3,
        TYPE_MAGIC_CIRCLE = 4,    // the same three with a circle on the ground (SkillEffect)
        TYPE_RECOVER_CIRCLE = 5,
        TYPE_SUPPORT_CIRCLE = 6
    };
    // Bits of mFlags (column 「特殊効果」 of skill_param.csv), names descriptive from the uses. The other bits are not clear.
    enum {
        FLAG_NO_DAMAGE = 0x1,               // while it works, hits do no damage to the character
        FLAG_NO_MAGIC_RATE = 0x2,           // mParamRates[0] does not count for the magic attack
        FLAG_IGNORE_GUARD = 0x4,            // no guard and no reflection against it
        FLAG_DRAIN = 0x8,                   // the attacker gets half of the damage
        FLAG_NO_DIFFUSE = 0x40,             // the magic circle cannot be diffused
        FLAG_RANDOM_CONDITION = 0x80,       // one of the conditions, by chance
        FLAG_INSTANT_CONDITION = 0x100,     // condition without the resistance time
        FLAG_PERMANENT_CONDITION = 0x200,   // condition without an end
        FLAG_AVOID_HIDE = 0x400,            // misses a character that hides
        FLAG_HASTE = 0x2000,                // the character acts faster while it works
        FLAG_ALWAYS_HIT = 0x4000,           // hits in every action of the target
        FLAG_SLIP = 0x8000,                 // the bullet leaves a slippery floor
        FLAG_HIT_AT_END = 0x10000,          // the bullet also hits at the end of its way
        FLAG_HIT_NPC = 0x20000,             // also hits characters that nothing else hits
        FLAG_USE_TENSION = 0x40000,         // costs the tension, not MP
        FLAG_NO_DAMAGE_POPUP = 0x80000,     // no number at the target
        FLAG_AURA = 0x100000,               // the circle moves with its user and ends when the user is disabled
        FLAG_NO_CONDITION_POPUP = 0x200000, // no text for the condition
        FLAG_REFLECT_SHOTS = 0x400000,      // the magic circle throws shots back
        FLAG_TAKE_CIRCLES = 0x800000,       // takes over the magic circles of the enemies
        FLAG_AI_IGNORE = 0x1000000,         // the AI does not walk to the magic circle
        FLAG_DIFFUSION = 0x2000000,         // the skills 「拡散」 of skill_param.csv; weapon property 66 counts
        FLAG_COMBO = 0x4000000,             // hits always continue a combo, which lasts longer
        FLAG_EXPLOSION_HIT_EFFECT = 0x8000000,  // the explosion plays the effect of a hit
        FLAG_IGNORE_NO_DAMAGE = 0x10000000, // works against FLAG_NO_DAMAGE
        FLAG_GUARD_PUSH = 0x20000000,       // a guard is pushed back faster
        FLAG_STRONG_ATTRIBUTE = 0x40000000  // sets AttackInfo::FLAG_STRONG_ATTRIBUTE
    };

    signed char mType;           // +0x01, column 「カテゴリ」, column 5; see the tests below
    signed char mLaunchKind;     // +0x02, column 「軌道」, 0 at the target, 1, 2, 6, 9 bullets, 3 at a place, 4 around it
    signed char mSuccessRate;    // +0x03, column 「成功率」, always 100 in an Item (0x80210ACC)
    int mId;                     // +0x04, column 1; the key of db::GetSkill and db::GetItem
    const wchar_t* mName;        // +0x08, first column of the text file; menus show it as the name
    const wchar_t* mHelp;        // +0x0C, second column; shown in the help line (0x801D80BC)
    int mUsePlace;               // +0x10, column 「使用可能場所」, never read
    Effect mEffect;              // +0x14
    float mAttributes[7];        // +0x74, column 「属性：値（炎：氷：風：水）」, one column, separated
    Condition mCondition;        // +0x90, column 「状態異常：フラグ」 of skill_param.csv
    int mParamRates[4];          // +0x98, one column, separated
    int mHate;                   // +0xA8, column 「HATE：詠唱したときにあがる」 of skill_param.csv
    int mFlags;                  // +0xAC, column 「特殊効果」, bit flags; 0x20: shakes the screen when a shot starts
    int mEffectId;               // +0xB0, column 「EffSeパックID」 of skill_param.csv
    Doping mDoping;              // +0xB4
};

// Record of skill_param.csv, sizeof 0xD0.
struct Skill : public SkillBase {
    Skill();  // 0x80219EC4

    int mMPCost;         // +0xBC, column 「消費MP」 of skill_param.csv
    int mCastTime;       // +0xC0, column 「詠唱時間」 of skill_param.csv
    int mHitEffectType;  // +0xC4, column 「ヒットエフェクト」, 1 by default, -1 if the column is empty
    int mWeakSkillId;    // +0xC8, column 「弱スキルID」, the constructor leaves it out
    int mEffectKind;     // +0xCC, column 「効果種別」, never read
};

const Skill* GetSkillList();     // 0x80219EB4
int GetSkillNum();               // 0x80219EBC
const Skill* GetSkill(int id);   // 0x80219E6C, 0 if there is none

}  // namespace db

// Tests of SkillBase::mType, false for a null pointer.
void LoadSkillParam();                        // 0x8021996C, name descriptive: reads skill_param.csv and its texts
void LoadSkillParamText();                    // 0x80219C30, name descriptive: reads the texts alone
int fn_8021A684(const db::SkillBase* skill);  // 0 or 1
int IsAttackSkill(const db::SkillBase* skill);  // 0x8021A77C, name descriptive: 0
namespace db {
// 0x8021A7A0: 1 to 6. The name is in LastWorld_tools.rso; there SkillDebug starts a skill with StartMagic if it is true
// and else with StartCharge or Attack, so it stands for all kinds of magic.
int IsMagicSkill(const db::SkillBase* skill);
}  // namespace db
int IsAttackMagic(const db::SkillBase* skill);  // 0x8021A888, name descriptive: 1 or 4
int IsHealMagic(const db::SkillBase* skill);  // 0x8021A8D0, name descriptive: 2 or 5
int IsSupportMagic(const db::SkillBase* skill);  // 0x8021A918, name descriptive: 3 or 6
int IsMagicCircle(const db::SkillBase* skill);  // 0x8021A960, name descriptive: 4
int IsRecoverCircle(const db::SkillBase* skill);  // 0x8021A984, name descriptive: 5
int IsSupportCircle(const db::SkillBase* skill);  // 0x8021A9A8, name descriptive: 6
int IsAreaMagic(const db::SkillBase* skill);  // 0x8021A9CC, name descriptive: 4 to 6
// 0x8021AA48, name descriptive: 2 or 5 with the flag 0x20 of mFlags. It also works on a character that is paused or
// that ignores hits.
int IsForcedHealMagic(const db::SkillBase* skill);

#endif  // DB_SKILL_H
