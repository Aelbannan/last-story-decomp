#pragma once
#ifndef CHR_CONTROL_MAGIC_H
#define CHR_CONTROL_MAGIC_H

#include "atn/SoundHandle.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlMoveCursor.h"

namespace db {
struct Skill;
}

namespace chr {

// Vtable 0x80781840, sizeof 0x4C.
class ControlChant : public ControlMoveCursor {
public:
    // The order of the float and the integer arguments is not proven.
    ControlChant(CharaTask* owner, CharaTask* target, const atn::Vector3& position, float range, int time);  // 0x801BC5B8
    virtual ~ControlChant();  // slot 0, 0x801BC904
    virtual int VFunc01();  // slot 1, 0x801BC97C
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801BDA9C
    virtual void VFunc21() { mUnk30.Stop(5, 0); }  // slot 21, 0x801C038C

    // Inlined in 0x80160170, names descriptive.
    void SetTarget(CharaTask* target) { mUnk34 = target; }
    void SetTime(int time) { mUnk38 = time; }

private:
    // The skill that is used if the chant is cut short; inlined in 0x801BC97C, the name is descriptive.
    const db::Skill* GetBaseSkill() const {
        const db::Skill* skill = mUnk3C;
        if (skill->mBaseSkillId > 0) {
            skill = db::GetSkill(skill->mBaseSkillId);
        }
        return skill;
    }

    float mUnk28;             // +0x28, range of the magic, mUnk58 of the skill
    float mUnk2C;             // +0x2C, time of the chant
    atn::SoundHandle mUnk30;  // +0x30
    CharaTask* mUnk34;        // +0x34, target
    int mUnk38;               // +0x38, time that the chant needs
    const db::Skill* mUnk3C;  // +0x3C, skill of the owner
    float mUnk40;             // +0x40, given to 0x8010CB2C
    bool mUnk44;              // +0x44, the magic starts at the end
    bool mUnk45;              // +0x45, the chant is long enough
    bool mUnk46;              // +0x46, the effect of the last 90 frames is shown
    bool mUnk47;              // +0x47
    float mUnk48;             // +0x48
};

// Vtable 0x807817C8.
class ControlMagic : public ControlBase {
public:
    float GetMagicHitFrame() const;  // frame of the motion at which the magic starts, inlined, descriptive
    ControlMagic(CharaTask* owner, CharaTask* target, const atn::Vector3& position, int atPosition, float b);  // 0x801BE10C
    virtual int VFunc01();  // slot 1, 0x801BE630
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801BFF28
    virtual atn::Vector3 VFunc04() const;  // slot 4, 0x801C0280
    virtual int VFunc08() const;  // slot 8, 0x801C0144
    virtual int VFunc15() { return mUnk1D && mUnk18 < 2.0f; }  // slot 15, 0x801C0360
    virtual int VFunc16() { return 0x41; }  // slot 16, 0x801C0358
    virtual atn::Vector3 VFunc17() const { return mUnk08; }  // slot 17, 0x801C0344
    virtual bool VFunc18() const;  // slot 18, 0x801C01E0

    bool IsUnk1D() const { return mUnk1D; }  // inlined at 0x8025B254
    void SetUnk1D(bool a) { mUnk1D = a; }  // inlined at 0x80258B3C
    CharaTask* GetUnk14() const { return mUnk14; }  // inlined at 0x80258CC8

private:
    // sizeof 0x24.
    atn::Vector3 mUnk08;  // +0x08
    CharaTask* mUnk14;    // +0x14
    float mUnk18;         // +0x18
    bool mUnk1C;          // +0x1C
    bool mUnk1D;          // +0x1D
    bool mUnk1E;          // +0x1E
    bool mUnk1F;          // +0x1F
    float mUnk20;         // +0x20
};

// Vtable 0x80781748.
class ControlMagicEnd : public ControlDropDown {
public:
    explicit ControlMagicEnd(CharaTask* owner);  // 0x801C02F4
};

}  // namespace chr

#endif  // CHR_CONTROL_MAGIC_H
