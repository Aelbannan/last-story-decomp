#pragma once
#ifndef EM204MULUE_H
#define EM204MULUE_H

#include "EnemyTask.h"
#include "atn/ColliCapsule.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1860 (operator new before 0x805A553C). Constructor 0x802A4BBC, destructor 0x802A5054, vtable 0x80785D28.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em204Mulue : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1540;
    struct Unk1584;

    Em204Mulue(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em204Mulue();                                // slot 0  0x802A5054
    virtual bool Query();                                 // slot 1  0x802A51F4
    virtual void LoopExecute();                           // slot 2  0x802A5A1C
    virtual void Draw();                                  // slot 3  0x802A6B90
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802A6D58
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802A6E80
    virtual void UpdateDamageSphere();                    // slot 19 0x802A7F9C
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802A807C
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x802A8140
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x802A8148
    virtual void StartGuarded(int a);                     // slot 29 0x802A7118
    virtual void vfunc57();                               // slot 57 0x802AA89C

    CharaTask* mUnk14B0;                        // +0x14B0, 0x802A5AA0
    CharaTask* mUnk14B4;                        // +0x14B4, 0x802A6AA8
    int mUnk14B8;                               // +0x14B8, 0x802A4C04
    int mUnk14BC;                               // +0x14BC, 0x802A4C08
    int mUnk14C0;                               // +0x14C0, 0x802A4C0C
    int mUnk14C4;                               // +0x14C4, 0x802A4C10
    int mUnk14C8;                               // +0x14C8, 0x802A4C14
    int mUnk14CC;                               // +0x14CC, 0x802A4C18
    int mUnk14D0;                               // +0x14D0, 0x802A4C1C
    int mUnk14D4;                               // +0x14D4, 0x802A4C20
    int mUnk14D8;                               // +0x14D8, 0x802A4C24
    float mUnk14DC;                             // +0x14DC, 0x802A4C28
    int mUnk14E0;                               // +0x14E0, 0x802A4C2C
    int mUnk14E4;                               // +0x14E4, 0x802A4C30
    int mUnk14E8;                               // +0x14E8, 0x802A4C34
    int mUnk14EC;                               // +0x14EC, 0x802A4C38
    int mUnk14F0;                               // +0x14F0, 0x802A4C3C
    int mUnk14F4;                               // +0x14F4, 0x802A4C40
    int mUnk14F8;                               // +0x14F8, 0x802AB5CC
    atn::EfpFile mUnk14FC;                      // +0x14FC, constructed at 0x802A4C44
    atn::EffFile mUnk1508;                      // +0x1508, constructed at 0x802A4C4C
    atn::EfpFile mUnk1514;                      // +0x1514, constructed at 0x802A4C54
    atn::EfpFile mUnk1520;                      // +0x1520, constructed at 0x802A4C5C
    atn::EfpFile mUnk152C;                      // +0x152C, constructed at 0x802A4C64
    atn::SoundHandle mUnk1538;                  // +0x1538, constructed at 0x802A4C6C
    atn::static_vector<Unk1540*, 16> mUnk153C;  // +0x153C, count and items, 0x802A4C80; capacity up to the next known member
    atn::static_vector<Unk1584*, 16> mUnk1580;  // +0x1580, count and items, 0x802A4C84; capacity up to the next known member
    atn::Vector3 mUnk15C4;                      // +0x15C4, 0x802A58A0
    float mUnk15D0;                             // +0x15D0, 0x802A4C88
    atn::Vector3 mUnk15D4;                      // +0x15D4, 0x802A6098
    int mUnk15E0;                               // +0x15E0, 0x802AB95C
    int mUnk15E4;                               // +0x15E4, 0x802A4C8C
    float mUnk15E8;                             // +0x15E8, 0x802A4C90
    int mUnk15EC;                               // +0x15EC, 0x802A4C94
    int mUnk15F0;                               // +0x15F0, 0x802AAB78
    float mUnk15F4;                             // +0x15F4, 0x802A4C98
    float mUnk15F8;                             // +0x15F8, 0x802A4C9C
    float mUnk15FC;                             // +0x15FC, 0x802A4CA0
    float mUnk1600;                             // +0x1600, 0x802A4CA4
    float mUnk1604;                             // +0x1604, 0x802A4CA8
    float mUnk1608;                             // +0x1608, 0x802A4CAC
    float mUnk160C;                             // +0x160C, 0x802A4CB0
    float mUnk1610;                             // +0x1610, 0x802A4CB4
    atn::Matrix3x4 mUnk1614;                    // +0x1614, copied at 0x802A696C
    CharaTask* mUnk1644;                        // +0x1644, 0x802A4CB8
    int mUnk1648;                               // +0x1648, 0x802A4CBC
    int mUnk164C;                               // +0x164C, 0x802A5408
    int mUnk1650;                               // +0x1650, 0x802A5480
    atn::EfpFile mUnk1654;                      // +0x1654, constructed at 0x802A4CC0
    int mUnk1660;                               // +0x1660, 0x802A5430
    const db::Skill* mUnk1664;                  // +0x1664, 0x802A55F4
    const db::Skill* mUnk1668;                  // +0x1668, 0x802A5620
    const db::Skill* mUnk166C;                  // +0x166C, 0x802A564C
    const db::Skill* mUnk1670;                  // +0x1670, 0x802A5678
    const db::Skill* mUnk1674;                  // +0x1674, 0x802A56A4
    const db::Skill* mUnk1678;                  // +0x1678, 0x802A56D0
    const db::Skill* mUnk167C;                  // +0x167C, 0x802A4CDC
    int mUnk1680;                               // +0x1680, 0x802A4CD0
    int mUnk1684;                               // +0x1684, 0x802A4CE0
    int mUnk1688;                               // +0x1688, 0x802A4CE4
    atn::ColliCapsule mUnk168C;                 // +0x168C, constructed at 0x802A4CE8
    atn::ColliCapsule mUnk16E4;                 // +0x16E4, constructed at 0x802A4D04
    atn::ColliCapsule mUnk173C;                 // +0x173C, constructed at 0x802A4D18
    atn::ColliCapsule mUnk1794;                 // +0x1794, constructed at 0x802A4D2C
    atn::ColliCapsule mUnk17EC;                 // +0x17EC, constructed at 0x802A4D40
    atn::LH_Binary mUnk1844;                    // +0x1844, constructed at 0x802A4D50
    atn::MindowsScopePtr mUnk184C;              // +0x184C, destroyed at 0x802A509C
    int mDebugDisp;                             // +0x1850, debug label "DebugDisp"
    int mCommentary;                            // +0x1854, debug label "Commentary"
    int mToStaggTime;                           // +0x1858, debug label "ToStaggTime"
    // +0x185C: tail padding or an unused member
};

#endif  // EM204MULUE_H
