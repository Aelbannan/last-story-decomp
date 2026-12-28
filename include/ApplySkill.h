#pragma once
#ifndef APPLYSKILL_H
#define APPLYSKILL_H

#include "AttackInfo.h"
#include "atn/Vector3.h"

class CharaStatus;
class CharaTask;
struct SkillPack;

namespace db {
struct Item;
struct Skill;
struct SkillBase;
}  // namespace db

namespace Battle {

// Factors for what a skill does, sizeof 0x18. The type name and that of gNullFactor are in LastWorld_tools.rso, the
// member names are descriptive.
struct ApplyFactor {
    ApplyFactor()
        : mComboCount(1), mAttackPowerRate(1.0f), mUnk08(1.0f), mExtraDamage(0), mDamageRate(1.0f), mIsBoss(0) {}

    int mComboCount;         // +0x00, number of hits: each one after the first makes the skill stronger
    float mAttackPowerRate;  // +0x04, 80 % of the damage depend on it
    float mUnk08;            // +0x08, never read
    int mExtraDamage;        // +0x0C, added to the damage, in tenths; from the global flag 218 for the skill 0x133
    float mDamageRate;       // +0x10, factor for the whole damage
    int mIsBoss;             // +0x14, 1: the defense counts although the skill ignores it
};

extern ApplyFactor gNullFactor;  // 0x807C6B90: the values without a factor

}  // namespace Battle

// Parameter of the events 6 (item) and 7 (skill) of the EventHookList, sizeof 0x18. The name is descriptive.
struct DefeatEvent {
    CharaTask* mAttacker;    // +0x00
    CharaTask* mTarget;      // +0x04
    int mSkill;              // +0x08
    unsigned int mFlags;     // +0x0C
    int mDefeated;           // +0x10
    float mAttackPowerRate;  // +0x14, Battle::ApplyFactor::mAttackPowerRate, not set for an item
};

// The flags are the same everywhere: 0x8 the target guards, 0x20 no condition, 0x100000 no attribute, 0x800000 to
// 0x8000000 an attribute that the weapon adds.
namespace Battle {

// The two names are in LastWorld_tools.rso.
// Does what a skill does to a character and returns ApplyResult::mKind. The target of a skill that restores something
// is a character as well. Without an attacker the values of an empty CharaStatus are used. 0x8003EA3C.
int ApplySkillChara(ApplyResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                    unsigned int flags, ApplyFactor& factor, const atn::Vector3* position,
                    const atn::Vector3* rotation);
// The same for a skill that explodes at a position. 0x8003F030.
int ApplySkillGround(ApplyResult* result, const db::Skill* skill, CharaTask* attacker, atn::Vector3 position,
                     const atn::Vector3& rotation, unsigned int flags);

}  // namespace Battle

// The same for an item.
int ApplyItem(Battle::ApplyResult* result, const db::Item* item, CharaTask* attacker, CharaTask* target,
              unsigned int flags);  // 0x8003F1E4, name descriptive
// 0x8003F440, name descriptive: has the character enough MP for the skills
bool HasEnoughMp(const CharaTask* chara, const SkillPack* pack);
// Damage without the change of the target.
int CalcDamage(const db::SkillBase* skill, CharaStatus* attacker, CharaStatus* target, unsigned int flags,
               const Battle::ApplyFactor* option);  // 0x8003F538, name descriptive

// Seven values, one for every attribute: what the weapon adds to those of a skill.
void AddWeaponAttributes(float* values, CharaStatus* attacker, unsigned int flags);  // 0x80040434, name descriptive
// Product with the resistance of the target that is the furthest from 0. With damageOnly 0 for a resistance.
// 0x80040588, name descriptive
float GetStrongestResistance(const float* values, const CharaStatus* target, int damageOnly);
// Index of the attribute that the target is the weakest against, or -1.
// 0x80040664, name descriptive
int FindWeakAttribute(const db::SkillBase* skill, CharaStatus* attacker, const CharaStatus* target, unsigned int flags);
// 0x800407F4, name descriptive
int FindAbsorbAttribute(const db::SkillBase* skill, CharaStatus* attacker, const CharaStatus* target,
                        unsigned int flags);
// Does the target absorb the skill?
// 0x80040994, name descriptive
bool IsAbsorbed(const db::SkillBase* skill, CharaStatus* attacker, const CharaStatus* target, unsigned int flags);

int ApplySkill(Battle::ApplyResult* result, const db::SkillBase* skill, CharaStatus* attacker, CharaStatus* target,
               unsigned int flags, const Battle::ApplyFactor* option);  // 0x80040B40, name descriptive
int ApplySkillMain(Battle::ApplyResult* result, const db::SkillBase* skill, CharaStatus* attacker, CharaStatus* target,
                   unsigned int flags, const Battle::ApplyFactor* option);  // 0x80040B44, name descriptive

// Bonus of an attack, 0 for none. kind 0 is an attack and 1 a counter-attack.
// 0x800413EC, name descriptive: of a player character
int GetPlayerAttackBonus(int kind, const CharaTask* attacker, const CharaTask* target);
// 0x800417E8, name descriptive: of the others
int GetEnemyAttackBonus(int kind, const CharaTask* attacker, const CharaTask* target);
int GetAttackBonus(int kind, const CharaTask* attacker, const CharaTask* target);  // 0x80041A28, name descriptive

#endif  // APPLYSKILL_H
