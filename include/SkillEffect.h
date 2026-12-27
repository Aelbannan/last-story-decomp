#pragma once
#ifndef SKILLEFFECT_H
#define SKILLEFFECT_H

#include "atn/MatrixUtil.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "boost/function.h"
#include "db/Skill.h"

class CharaTask;

namespace atn {
class EffFile;
}

// Area on the ground made by a skill, sizeof 0x140 (elements of SkillEffectManager::mEffects), constructor 0x80598878,
// destructor 0x80598904. The class name is in LastWorld_tools.rso (SkillEffect::SkillEffect); that it is this
// type is inferred.
struct SkillEffect {
    SkillEffect();
    ~SkillEffect();

    // Inlined in 0x8059B670 and 0x80599C70.
    bool IsActive() const { return mSkill != 0 && mState != 3; }
    // Inlined in 0x8059D310, the name is from the offset.
    const db::SkillBase* GetUnk080() const { return &mUnk080; }
    float GetRadius() const { return mRadius * mScale; }  // inlined in Em205Ogre, name descriptive
    // Inlined in 0x805989A8 and 0x80599458, the name is descriptive.
    void UpdateMatrix() {
        atn::SetIdentity(mMatrix);
        mMatrix.Rotate(mRotation);
        mMatrix.m[0][3] = mPosition.x;
        mMatrix.m[1][3] = mPosition.y;
        mMatrix.m[2][3] = mPosition.z;
    }
    // The skill, or the changed copy of it when there is one. Inlined, the name is descriptive.
    const db::SkillBase* GetSkill() const {
        const db::SkillBase* skill = mSkill;
        if (fn_8059A268()) {
            skill = &mUnk080;
        }
        return skill;
    }

    // Inlined in 0x8059D3B4, which tests the address of mUnk080. The name is descriptive.
    void SetRadius(const db::SkillBase* skill) {
        if (skill != 0) {
            mRadius = skill->mEffect.mUnk44;
        }
    }

    // Names unknown.
    // Starts the effect.
    void fn_805989A8(const db::SkillBase* skill, CharaTask* owner, CharaTask* target, const atn::Vector3& position,
                     const atn::Vector3& rotation, float scale, boost::function<void(SkillEffect*)> callback);
    void fn_805991E4();                                             // ends the effect
    void fn_80599458(int a);                                        // called for every effect in every frame
    void fn_80599C70();                                             // called by SkillEffectManager::Draw, does nothing
    bool fn_80599C94(const CharaTask* chara) const;                 // does it apply to the character
    bool fn_80599D64(const CharaTask* chara, int checkSide) const;  // is the character hit by it
    float fn_80599FB8(int a) const;                                 // scale for its effects; without a also for 15 to 150
    // Weak functions in the game, names unknown.
    bool fn_8013C514() const { return mSkill != 0 && mState != 3; }  // is it active
    const atn::Vector3& fn_8013C53C() const { return mPosition; }
    float fn_8013C544() const { return mRadius * mScale; }

    void fn_8059A000(const atn::Vector3& position);                 // plays the effect Skill +0xB0 there
    void fn_8059A0B8(const atn::EffFile* eff);
    void fn_8059A200(int a);                                        // clears the effects of mMatrix
    bool fn_8059A268() const;                                       // is mUnk080 in use
    void fn_8059C3F8(boost::function<void(SkillEffect*)> callback) { mUnk68 = callback; }

    int mState;                                    // +0x000: 3 when it is free
    const db::Skill* mSkill;                       // +0x004
    CharaTask* mOwner;                             // +0x008
    CharaTask* mTarget;                            // +0x00C
    atn::Vector3 mPosition;                        // +0x010
    atn::Vector3 mRotation;                        // +0x01C
    float mScale;                                  // +0x028: 1
    atn::Matrix3x4 mMatrix;                        // +0x02C: made of mPosition and mRotation by 0x805989A8
    float mRadius;                                 // +0x05C: copied from Skill +0x58
    int mUnk60;                                    // +0x060
    atn::SoundHandle mSound;                       // +0x064
    boost::function<void(SkillEffect*)> mUnk68;    // +0x068: last argument of 0x805989A8, called with this by fn_805991E4
    int mUnk7C;                                    // +0x07C
    db::SkillBase mUnk080;                         // +0x080: a changed copy of the skill
    int mUnk13C;                                   // +0x13C
};

// 0x8059A29C: moves a position to the ground below it and turns the rotation to the ground; false without ground.
bool fn_8059A29C(atn::Vector3& position, atn::Vector3& rotation, int a);

#endif  // SKILLEFFECT_H
