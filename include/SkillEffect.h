#pragma once
#ifndef SKILLEFFECT_H
#define SKILLEFFECT_H

#include "atn/Matrix3x4.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "boost/function.h"

class CharaTask;

namespace db {
struct Skill;
}

// Area on the ground made by a skill, sizeof 0x140 (elements of SkillEffectManager::mEffects), constructor 0x80598878,
// destructor 0x80598904. The class name is in LastWorld_tools.rso (SkillEffect::SkillEffect); that it is this
// type is inferred.
struct SkillEffect {
    SkillEffect();
    ~SkillEffect();

    // 0x80599C70, also inlined in 0x8059B670.
    bool IsActive() const { return mSkill != 0 && mState != 3; }
    float GetRadius() const { return mRadius * mScale; }  // inlined in Em205Ogre, name descriptive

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
    boost::function<void()> mUnk68;  // +0x068: last argument of 0x805989A8, the signature is unknown
    int mUnk7C;                      // +0x07C
    unsigned char mUnk080[0xBC];     // +0x080: member with the constructor 0x8021A4E0, a changed copy of the skill
    int mUnk13C;                     // +0x13C
};

#endif  // SKILLEFFECT_H
