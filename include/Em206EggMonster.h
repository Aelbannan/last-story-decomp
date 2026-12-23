#pragma once
#ifndef EM206EGGMONSTER_H
#define EM206EGGMONSTER_H

#include "EnemyTask.h"
#include "atn/ColliCapsule.h"
#include "atn/ColliSphere.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

// sizeof 0x1718 (operator new before 0x805A5674). Constructor 0x802C0C38, destructor 0x802C7AA8, vtable 0x807866F0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em206EggMonster : public EnemyTask {
public:
    Em206EggMonster(atn::Task* parent, int charaId);

    virtual ~Em206EggMonster();                           // slot 0  0x802C7AA8
    virtual bool Query();                                 // slot 1  0x802C0F28
    virtual void LoopExecute();                           // slot 2  0x802C1208
    virtual void ControlMotion();                         // slot 7  0x802C2B68
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802C25C4
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802C2944
    virtual void InitDamageSphere();                      // slot 18 0x802C5068
    virtual void UpdateDamageSphere();                    // slot 19 0x802C5D4C
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802C3DF8
    virtual float GetConditionEffScale() const;           // slot 34 0x802C7AA0
    virtual bool HasWeakPoint(wchar_t* name) const;       // slot 44 0x802C2AE8
    virtual bool vfunc55();                               // slot 55 0x802C7A60
    virtual void vfunc57();                               // slot 57 0x802C46BC
    virtual int vfunc59();                                // slot 59 0x802C64DC

    atn::Vector3 mUnk14B0;          // +0x14B0, 0x802C35B4
    float mUnk14BC;                 // +0x14BC, 0x802C0E94
    float mUnk14C0;                 // +0x14C0, 0x802C0E98
    atn::Vector3 mUnk14C4;          // +0x14C4, 0x802C13F8
    int mUnk14D0;                   // +0x14D0, 0x802C0C70
    int mUnk14D4;                   // +0x14D4, 0x802C0C74
    int mUnk14D8;                   // +0x14D8, 0x802C0C78
    atn::Vector3 mUnk14DC;          // +0x14DC, 0x802C14F8
    atn::Vector3 mUnk14E8;          // +0x14E8, 0x802C7838
    atn::Matrix3x4 mUnk14F4;        // +0x14F4, copied at 0x802C1894
    CharaTask* mUnk1524;            // +0x1524, 0x802C0C7C
    CharaTask* mUnk1528;            // +0x1528, 0x802C495C
    unsigned char mUnk152C[0x40];   // +0x152C, unknown
    atn::EffFile mUnk156C;          // +0x156C, constructed at 0x802C0C80
    atn::EfpFile mUnk1578;          // +0x1578, constructed at 0x802C0C88
    CharaTask* mUnk1584;            // +0x1584, 0x802C0C94
    int mUnk1588;                   // +0x1588, 0x802C0CA0
    int mUnk158C;                   // +0x158C, 0x802C0CA4
    int mUnk1590;                   // +0x1590, 0x802C0CA8
    int mUnk1594;                   // +0x1594, 0x802C0CAC
    unsigned char mUnk1598[0xC];    // +0x1598, unknown
    float mUnk15A4;                 // +0x15A4, 0x802C35FC
    float mUnk15A8;                 // +0x15A8, 0x802C37E8
    unsigned char mUnk15AC[0x4];    // +0x15AC, unknown
    int mUnk15B0;                   // +0x15B0, 0x802C0EBC
    int mUnk15B4;                   // +0x15B4, 0x802C0EC0
    int mUnk15B8;                   // +0x15B8, 0x802C0EC4
    int mUnk15BC;                   // +0x15BC, 0x802C0EC8
    int mUnk15C0;                   // +0x15C0, 0x802C0ECC
    int mUnk15C4;                   // +0x15C4, 0x802C0ED0
    int mUnk15C8;                   // +0x15C8, 0x802C0CB0
    int mUnk15CC;                   // +0x15CC, 0x802C0CB4
    float mUnk15D0;                 // +0x15D0, 0x802C0E9C
    float mUnk15D4;                 // +0x15D4, 0x802C0EA0
    float mUnk15D8;                 // +0x15D8, 0x802C0EA4
    float mUnk15DC;                 // +0x15DC, 0x802C0EA8
    float mUnk15E0;                 // +0x15E0, 0x802C0EAC
    float mUnk15E4;                 // +0x15E4, 0x802C0EB0
    float mUnk15E8;                 // +0x15E8, 0x802C0EB4
    float mUnk15EC;                 // +0x15EC, 0x802C0EB8
    int mUnk15F0;                   // +0x15F0, 0x802C0CB8
    int mUnk15F4;                   // +0x15F4, 0x802C0CBC
    int mUnk15F8;                   // +0x15F8, 0x802C0CC0
    int mUnk15FC;                   // +0x15FC, 0x802C0CC4
    atn::ColliSphere mUnk1600;      // +0x1600, constructed at 0x802C0CC8
    atn::ColliCapsule mUnk164C;     // +0x164C, constructed at 0x802C0CE4
    atn::EfpFile mUnk16A4;          // +0x16A4, constructed at 0x802C0CF8
    atn::EfpFile mUnk16B0;          // +0x16B0, constructed at 0x802C0D00
    int mUnk16BC;                   // +0x16BC, 0x802C0E24
    float mUnk16C0;                 // +0x16C0, 0x802C0E28
    atn::Vector3 mUnk16C4;          // +0x16C4, 0x802C27D0
    float mUnk16D0;                 // +0x16D0, 0x802C0E44
    float mUnk16D4;                 // +0x16D4, 0x802C0E40
    float mUnk16D8;                 // +0x16D8, 0x802C0E54
    float mUnk16DC;                 // +0x16DC, 0x802C0E3C
    float mUnk16E0;                 // +0x16E0, 0x802C0E38
    float mUnk16E4;                 // +0x16E4, 0x802C0E34
    float mUnk16E8;                 // +0x16E8, 0x802C0E30
    float mUnk16EC;                 // +0x16EC, 0x802C0E50
    float mUnk16F0;                 // +0x16F0, 0x802C0E2C
    atn::EffFile mUnk16F4;          // +0x16F4, constructed at 0x802C0D08
    int mUnk1700;                   // +0x1700, 0x802C0D20
    int mUnk1704;                   // +0x1704, 0x802C0EEC
    int mUnk1708;                   // +0x1708, 0x802C0EF8
    atn::MindowsScopePtr mUnk170C;  // +0x170C, destroyed at 0x802C7AF0
    int mDebugDisp;                 // +0x1710, debug label "DebugDisp"
    // +0x1714: tail padding or an unused member
};

#endif  // EM206EGGMONSTER_H
