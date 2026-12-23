// Auto-generated scaffold for SkillEffectManager
// primary vtable: 0x80796B30  (5 virtuals)
// base:    atn::Task
#pragma once
#ifndef SCAFFOLD_SKILLEFFECTMANAGER
#define SCAFFOLD_SKILLEFFECTMANAGER

#include "atn/Task.h"
#include "atn/Vector3.h"
#include "db/Skill.h"

class CharaTask;

// Area on the ground made by a skill, sizeof 0x140. The type name is in LastWorld_tools.rso; that it is this
// element is inferred. The names of the members are descriptive.
struct SkillEffect {
    bool IsActive() const { return mSkill != 0 && mState != 3; }
    float GetRadius() const { return mRadius * mScale; }

    int mState;                     // +0x00, 0 at the start, 1 after 0x80599458
    const db::Skill* mSkill;        // +0x04
    CharaTask* mOwner;              // +0x08
    CharaTask* mUnk0C;              // +0x0C
    atn::Vector3 mPosition;         // +0x10
    atn::Vector3 mUnk1C;            // +0x1C
    float mScale;                   // +0x28
    unsigned char mUnk2C[0x30];     // +0x2C, unknown
    float mRadius;                  // +0x5C
    unsigned char mUnk60[0xE0];     // +0x60, unknown
};

class SkillEffectManager : public atn::Task {
public:
    // Inlined; the name is descriptive.
    SkillEffect* GetEffect(unsigned int index) { return index >= 32 ? 0 : &mEffects[index]; }

    static SkillEffectManager* instance_;  // 0x8087F9E8

    virtual ~SkillEffectManager();  // slot 0 0x8059AD10
    virtual bool Query();           // slot 1 0x8059AF70
    virtual void LoopExecute();     // slot 2 0x8059B32C
    virtual void Draw();            // slot 3 0x8059B5FC

private:
    SkillEffect mEffects[32];  // +0x48
    // More members follow.
};

#endif  // SCAFFOLD_SKILLEFFECTMANAGER
