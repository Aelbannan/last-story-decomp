#pragma once
#ifndef SKILLEFFECT_H
#define SKILLEFFECT_H

#include "atn/Matrix3x4.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "boost/function.h"
#include "db/Skill.h"

class CharaTask;

// Area on the ground made by a skill, sizeof 0x140 (elements of SkillEffectManager::mEffects), constructor 0x80598878,
// destructor 0x80598904. The class name is in LastWorld_tools.rso (SkillEffect::SkillEffect); that it is this
// type is inferred.
struct SkillEffect {
    SkillEffect();
    ~SkillEffect();

    // 0x80599C70, also inlined in 0x8059B670.
    bool IsActive() const { return mSkill != 0 && mState != 3; }
    float GetRadius() const { return mRadius * mScale; }  // inlined in Em205Ogre, name descriptive
    // The skill, or the changed copy of it when there is one. Inlined, the name is descriptive.
    const db::SkillBase* GetSkill() const {
        const db::SkillBase* skill = mSkill;
        if (fn_8059A268()) {
            skill = &mUnk080;
        }
        return skill;
    }

    // Names unknown.
    void fn_805991E4();                                             // ends the effect
    bool fn_80599C94(const CharaTask* chara) const;                 // does it apply to the character
    bool fn_80599D64(const CharaTask* chara, int checkSide) const;  // is the character hit by it
    float fn_80599FB8(int a) const;                                 // scale for its effects; without a also for 15 to 150
    // Weak functions in the game, names unknown.
    bool fn_8013C514() const { return mSkill != 0 && mState != 3; }  // is it active
    const atn::Vector3& fn_8013C53C() const { return mPosition; }
    float fn_8013C544() const { return mRadius * mScale; }

    void fn_8059A000(const atn::Vector3& position);                 // plays the effect Skill +0xB0 there
    void fn_8059A200(int a);                                        // clears the effects of mMatrix
    bool fn_8059A268() const;                                       // is mUnk080 in use

    int mState;                      // +0x000: 3 when it is free
    const db::Skill* mSkill;         // +0x004
    CharaTask* mOwner;               // +0x008
    CharaTask* mTarget;              // +0x00C
    atn::Vector3 mPosition;          // +0x010
    atn::Vector3 mRotation;          // +0x01C
    float mScale;                    // +0x028: 1
    atn::Matrix3x4 mMatrix;          // +0x02C: made of mPosition and mRotation by 0x805989A8
    float mRadius;                   // +0x05C: copied from Skill +0x58
    int mUnk60;                      // +0x060
    atn::SoundHandle mSound;         // +0x064
    boost::function<void()> mUnk68;  // +0x068: last argument of 0x805989A8, called with this by fn_805991E4
    int mUnk7C;                      // +0x07C
    db::SkillBase mUnk080;           // +0x080: a changed copy of the skill
    int mUnk13C;                     // +0x13C
};

#endif  // SKILLEFFECT_H
