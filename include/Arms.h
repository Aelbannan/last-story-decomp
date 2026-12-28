#pragma once
#ifndef ARMS_H
#define ARMS_H

#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/ModelBase.h"
#include "atn/Vector3.h"
#include "db/EquipParam.h"
#include <boost/scoped_ptr.hpp>

class CharaTask;

namespace db {
struct Skill;
}

// Weapon in the hand of a character, sizeof 0x2A4. Vtable 0x80777494. Bases of Sword and Gun, which 0x800457A4 creates.
// The class name comes from the RTTI; no method name is recovered.
class Arms {
public:
    // The last argument is not used.
    Arms(int category, int number, int c, CharaTask* owner, int e);  // 0x80043EAC

    virtual ~Arms();                  // slot 0, 0x80044134
    virtual int VFunc01();            // slot 1, 0x8004424C: loads the weapon, returns 0 once it is ready
    virtual void VFunc02();           // slot 2, 0x80044780: puts the model at the node of the hand
    virtual void VFunc03();           // slot 3, 0x80044BB0: draws the model
    // Called by the shot controls (0x801562A0); Gun looks the skill up.
    virtual void VFunc04(const atn::Vector3& a, const atn::Vector3& b, int c, int skillId);  // slot 4, 0x800457A0

    // Inlined in 0x80145334, the name is descriptive: a weapon that can be used only so many times.
    bool IsUsedUp() const { return mUnk28C != 0 && mUnk288 <= 0; }
    int GetCategory() const { return mCategory; }  // 0x8013C43C, weak function in the game
    int GetNumber() const { return mNumber; }      // inlined in 0x80266254, name descriptive
    void fn_8004439C();                    // 0x8004439C: reads the .chr file
    atn::Vector3 fn_80044BD4() const;      // 0x80044BD4: position of the node "shot", else of the weapon
    const db::Skill* fn_80044C30(int index) const;  // 0x80044C30: one of mSkills, 0 for a negative index
    int fn_80044C50(const CharaTask* chara) const;  // 0x80044C50: does the character meet the condition of mEffect
    void PlayEfp();                        // 0x80044CCC, name descriptive: starts the effect of the weapon
    void StopEfp(unsigned int a);          // 0x80044E0C, name descriptive: stops it; the argument goes to GroupClear
    // Is the condition of the special ability met when attacker hits target.
    int fn_80044E98(int index, int a, const atn::Vector3& b, unsigned int flags, const CharaTask* attacker,
                    const CharaTask* target, const db::Skill* skill) const;  // 0x80044E98
    int fn_80044F54(int index, const CharaTask* chara) const;                // 0x80044F54: the same for one character
    // Special ability with this condition (mUnk08, mUnk0C) or this kind (mUnk00, mUnk04); -1 means any.
    const db::wp::SP* fn_80045694(int condition, int conditionArg, int kind, int kindArg) const;  // 0x80045694
    bool HasSp(int condition, int conditionArg, int kind, int kindArg) const {  // inlined, name descriptive
        return fn_80045694(condition, conditionArg, kind, kindArg) != 0;
    }

    // Inlined in 0x8014EF48, the names are descriptive.
    void SetParentMtx(const atn::Matrix3x4* mtx) { mParentMtx = mtx; }
    atn::ModelBase* GetModel() { return &mModel; }
    void SetMtx(const atn::Matrix3x4& mtx) { mMtx = mtx; }

    // Weak functions in the game, names unknown or descriptive.
    const atn::ModelBase* GetModelBase() const { return &mModel; }  // 0x8026615C, name descriptive
    void SetParam(ArmsParam* param) { mParam = param; }            // 0x804D63E4
    const ArmsParam* fn_80266FAC() const { return mParam; }        // 0x80266FAC

    int mCategory;                         // +0x004, 0: Sword, 1 and 2: Gun; ArmsParam::mCategory
    int mNumber;                           // +0x008, ArmsParam::mNumber
    int mUnk00C;                           // +0x00C, third argument of the constructor
    atn::ModelBase mModel;                 // +0x010
    const atn::Matrix3x4* mParentMtx;      // +0x224, matrix of the node that holds the weapon, or 0
    atn::Matrix3x4 mMtx;                   // +0x228, relative to it
    atn::Vector3 mRotation;                // +0x258, "ROTATION" of the .chr file
    atn::Vector3 mScale;                   // +0x264, "SCALE" of the .chr file
    CharaTask* mOwner;                     // +0x270
    ArmsParam* mParam;                     // +0x274
    int mShotNodeNo;                       // +0x278, node "shot", -1 if there is none
    atn::LH_Binary mFile;                  // +0x27C, /database/equipment/%s.chr
    int mState;                            // +0x284, 0 file, 1 parse, 2 model, 3 ready
    int mUnk288;                           // +0x288, -1
    int mUnk28C;                           // +0x28C
    const db::Skill* mSkills[3];           // +0x290, ArmsParam::mSkillIds
    boost::scoped_ptr<atn::EfpFile> mEfp;  // +0x29C
    int mEfpPlaying;                       // +0x2A0
    db::WeaponEffect* mEffect;             // +0x2A4, 0 if the weapon has none
};

// Conditions of the special abilities; the parameters are those of the methods of Arms.
int fn_80044FBC(const db::wp::SP& sp, int a, const atn::Vector3& b, unsigned int flags,
                           const CharaTask* attacker, const CharaTask* target, const db::Skill* skill);
int fn_80045510(const db::wp::SP& sp, const CharaTask* chara);

// Creates the Sword or Gun of a category, 0 if there is no such weapon.
Arms* fn_800457A4(int category, int number, int c, CharaTask* owner, int e);

#endif  // ARMS_H
