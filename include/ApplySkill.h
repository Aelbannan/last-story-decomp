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
    ApplyFactor() : mUnk00(1), mUnk04(1.0f), mUnk08(1.0f), mUnk0C(0), mUnk10(1.0f), mUnk14(0) {}

    int mUnk00;    // +0x00, number of hits: each one after the first makes the skill stronger
    float mUnk04;  // +0x04, 80 % of the damage depend on it
    float mUnk08;  // +0x08
    int mUnk0C;    // +0x0C, a tenth of it is added to the damage
    float mUnk10;  // +0x10, factor for the whole damage
    int mUnk14;    // +0x14, 1: the defense counts although the skill ignores it
};

extern ApplyFactor gNullFactor;  // 0x807C6B90: the values without a factor

}  // namespace Battle

// Parameter of the events 6 (item) and 7 (skill) of the EventHookList, sizeof 0x18. The name is descriptive.
struct DefeatEvent {
    CharaTask* mAttacker;   // +0x00
    CharaTask* mTarget;     // +0x04
    int mSkill;             // +0x08
    unsigned int mFlags;    // +0x0C
    int mDefeated;          // +0x10
    float mUnk14;           // +0x14, Battle::ApplyFactor::mUnk04, not set for an item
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

extern "C" {
// The same for an item.
int fn_8003F1E4(Battle::ApplyResult* result, const db::Item* item, CharaTask* attacker, CharaTask* target,
                unsigned int flags);
bool fn_8003F440(const CharaTask* chara, const SkillPack* pack);  // has the character enough MP for the skills
// Damage without the change of the target.
int fn_8003F538(const db::SkillBase* skill, CharaStatus* attacker, CharaStatus* target, unsigned int flags,
                const Battle::ApplyFactor* option);

// Seven values, one for every attribute: what the weapon adds to those of a skill.
void fn_80040434(float* values, CharaStatus* attacker, unsigned int flags);
// Product with the resistance of the target that is the furthest from 0. With damageOnly 0 for a resistance.
float fn_80040588(const float* values, const CharaStatus* target, int damageOnly);
// Index of the attribute that the target is the weakest against, or -1.
int fn_80040664(const db::SkillBase* skill, CharaStatus* attacker, const CharaStatus* target, unsigned int flags);
int fn_800407F4(const db::SkillBase* skill, CharaStatus* attacker, const CharaStatus* target, unsigned int flags);
// Does the target absorb the skill?
bool fn_80040994(const db::SkillBase* skill, CharaStatus* attacker, const CharaStatus* target, unsigned int flags);

int fn_80040B40(Battle::ApplyResult* result, const db::SkillBase* skill, CharaStatus* attacker, CharaStatus* target,
                unsigned int flags, const Battle::ApplyFactor* option);
int fn_80040B44(Battle::ApplyResult* result, const db::SkillBase* skill, CharaStatus* attacker, CharaStatus* target,
                unsigned int flags, const Battle::ApplyFactor* option);

// Bonus of an attack, 0 for none. kind 0 is an attack and 1 a counter-attack.
int fn_800413EC(int kind, const CharaTask* attacker, const CharaTask* target);  // of a player character
int fn_800417E8(int kind, const CharaTask* attacker, const CharaTask* target);  // of the others
int fn_80041A28(int kind, const CharaTask* attacker, const CharaTask* target);
}

#endif  // APPLYSKILL_H
