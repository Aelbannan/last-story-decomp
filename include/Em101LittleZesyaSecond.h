#pragma once
#ifndef EM101LITTLEZESYASECOND_H
#define EM101LITTLEZESYASECOND_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1558 (operator new before 0x805A6034). Constructor 0x8025FE60, destructor 0x80262840, vtable 0x80784AC8.
class Em101LittleZesyaSecond : public EnemyTask {
public:
    Em101LittleZesyaSecond(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em101LittleZesyaSecond() {}                  // slot 0  0x80262840
    virtual bool Query();                                 // slot 1  0x80260218
    virtual void LoopExecute();                           // slot 2  0x802604E0
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80260EBC
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80260F88
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x802626E4
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x802627E8

    // Methods, by address. Real names are not known.
    void fn_80260324();  // reads the parameter file
    void fn_80261078();  // selects the next action
    void fn_80261948();  // waiting and attacking
    void fn_80261A50();  // action mode 6: light swords
    void fn_80261DC0();  // action mode 11: charged slash with its own camera
    void fn_802620A8();  // defeated: starts action mode 2
    void fn_802621D4(atn::Vector3& position, float& angle);  // position and direction to appear at

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x8025FE98
    CharaTask* mUnk14B8;            // +0x14B8, target, copied from mAIData every frame
    int mUnk14BC;                   // +0x14BC, frames since the start of the action
    int mUnk14C0;                   // +0x14C0, 0x8025FEC4
    int mUnk14C4;                   // +0x14C4, step of the action
    const db::Skill* mNormalAttack;  // +0x14C8, "NormalAttackID"
    int mUnk14CC;                   // +0x14CC, attacks since the last special action
    int mUnk14D0;                   // +0x14D0, special action after more than this number of attacks
    int mUnk14D4;                   // +0x14D4, frames to wait before an attack
    int mUnk14D8;                   // +0x14D8, frames to wait before a warp
    unsigned char mUnk14DC[0xC];    // +0x14DC, unknown
    int mUnk14E8;                   // +0x14E8, 1 = appear behind the target, 0 = far from it
    atn::Vector3 mUnk14EC;          // +0x14EC, position after the warp
    float mUnk14F8;                 // +0x14F8, rotation after the warp
    atn::Vector3 mWarpCenterPoint;  // +0x14FC, "WarpCenterPoint"
    atn::Vector3 mUnk1508;          // +0x1508, position at the start of action mode 11
    atn::Vector3 mUnk1514;          // +0x1514, position while it is defeated
    atn::EfpFile mUnk1520;          // +0x1520, ef_bs007a
    atn::EfpFile mUnk152C;          // +0x152C, ef_sc019a
    atn::EfpFile mUnk1538;          // +0x1538, ef_sk030b2
    float mUnk1544;                 // +0x1544, motion frame of action mode 10
    int mUnk1548;                   // +0x1548, hits taken
    int mUnk154C;                   // +0x154C, 1 while the camera shows action mode 11
    atn::MindowsScopePtr mUnk1550;  // +0x1550, destroyed at 0x80262888
    int mDebugDisp;                 // +0x1554, debug label "DebugDisp"

private:
    // Inlined at every use; the names are descriptive.
    void ResetAction();
    void EndCamera(GameTask* game);
    void UpdateDash();   // action mode 12
    void StartAttack();  // action mode 1
    void PlayEfp(const atn::EfpFile& efp, int group);
    void UpdateDead();
};

#endif  // EM101LITTLEZESYASECOND_H
