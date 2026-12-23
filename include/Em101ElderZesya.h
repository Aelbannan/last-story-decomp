#pragma once
#ifndef EM101ELDERZESYA_H
#define EM101ELDERZESYA_H

#include "EnemyTask.h"
#include "atn/Color.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1710 (operator new before 0x805A5DC4). Constructor 0x802558B0, destructor 0x80256014, vtable 0x807846A0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em101ElderZesya : public EnemyTask {
public:
    // sizeof 0x34, constructor 0x80255F2C, destructor 0x80255F68, which deletes the nine objects.
    struct Unk151C {
        class Object;  // polymorphic, real class unknown

        Unk151C();
        ~Unk151C();

        int mUnk00;             // +0x00
        int mUnk04;             // +0x04, starts as 2; its address is the owner given to the EffectManager
        int mUnk08;             // +0x08
        Object* mObjects[3][3];  // +0x0C, owned
        int mUnk30;             // +0x30
    };

    Em101ElderZesya(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em101ElderZesya();                           // slot 0  0x80256014
    virtual bool Query();                                 // slot 1  0x802561C4
    virtual void LoopExecute();                           // slot 2  0x80256C04
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80259604
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x80257A94
    virtual void InitDamageSphere();                      // slot 18 0x80257B50
    virtual void UpdateDamageSphere();                    // slot 19 0x80258368
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x80257A14

    int mUnk14B0;                   // +0x14B0, 0x802558EC
    atn::LH_Binary mUnk14B4;        // +0x14B4, constructed at 0x802558F0
    int mUnk14BC;                   // +0x14BC, 0x80255914
    int mUnk14C0;                   // +0x14C0, 0x80255924
    int mUnk14C4;                   // +0x14C4, 0x80255928
    int mUnk14C8;                   // +0x14C8, 0x8025592C
    int mBossActPhase;              // +0x14CC, debug label "bossActPhase_"
    int mUnk14D0;                   // +0x14D0, 0x80255934
    int mUnk14D4;                   // +0x14D4, 0x80255938
    atn::Vector3 mUnk14D8;          // +0x14D8, 0x80256CD8
    atn::Vector3 mUnk14E4;          // +0x14E4, 0x80256CE8
    int mUnk14F0;                   // +0x14F0, 0x8025593C
    int mUnk14F4;                   // +0x14F4, 0x80255940
    int mUnk14F8;                   // +0x14F8, 0x80255944
    int mComboWaitTime;             // +0x14FC, debug label "ComboWaitTime"
    const db::Skill* mUnk1500;      // +0x1500, 0x8025594C
    const db::Skill* mUnk1504;      // +0x1504, 0x80256B18
    const db::Skill* mUnk1508;      // +0x1508, 0x80256B70
    const db::Skill* mUnk150C;      // +0x150C, 0x80256B9C
    const db::Skill* mUnk1510;      // +0x1510, 0x80255950
    const db::Skill* mUnk1514;      // +0x1514, 0x80256BC8
    const db::Skill* mUnk1518;      // +0x1518, 0x80256B44
    Unk151C mUnk151C[4];            // +0x151C, constructed at 0x80255954
    int mUnk15EC;                   // +0x15EC, 0x80255958
    int mUnk15F0;                   // +0x15F0, 0x80255960
    int mUnk15F4;                   // +0x15F4, 0x80255964
    atn::EfpFile mUnk15F8;          // +0x15F8, constructed at 0x80255968
    atn::EfpFile mUnk1604;          // +0x1604, constructed at 0x80255970
    atn::EfpFile mUnk1610;          // +0x1610, constructed at 0x80255978
    atn::EfpFile mUnk161C;          // +0x161C, constructed at 0x80255980
    atn::EfpFile mUnk1628;          // +0x1628, constructed at 0x80255988
    atn::EfpFile mUnk1634;          // +0x1634, constructed at 0x80255990
    atn::EfpFile mUnk1640;          // +0x1640, constructed at 0x80255998
    int mUnk164C;                   // +0x164C, 0x80255A9C
    int mUnk1650;                   // +0x1650, 0x80255AA0
    atn::Vector3 mUnk1654;          // +0x1654, 0x80256E58
    int mUnk1660;                   // +0x1660, 0x80255AA4
    unsigned char mUnk1664[0x4];    // +0x1664, unknown
    atn::Vector3 mUnk1668;          // +0x1668, 0x802588A0
    atn::Vector3 mUnk1674;          // +0x1674, 0x80259010
    int mUnk1680;                   // +0x1680, 0x80255AA8
    atn::Vector3 mUnk1684;          // +0x1684, 0x802594D0
    float mUnk1690;                 // +0x1690, 0x80255A28
    atn::Vector3 mUnk1694;          // +0x1694, 0x80258830
    EnemyTask* mUnk16A0;            // +0x16A0, 0x80256A90; a subclass: its +0x14F4 is used
    int mUnk16A4;                   // +0x16A4, 0x80255AAC
    int mUnk16A8;                   // +0x16A8, 0x80255AB0
    int mUnk16AC;                   // +0x16AC, 0x80255A38
    int mWaitFrame;                 // +0x16B0, debug label "WaitFrame"
    float mAttackChanceFrame;       // +0x16B4, debug label "AttackChanceFrame"
    atn::MindowsScopePtr mUnk16B8;  // +0x16B8, destroyed at 0x8025605C
    int mDebugDisp;                 // +0x16BC, debug label "DebugDisp"
    atn::Color mFireBarrier;        // +0x16C0, debug label "FireBarrier"
    atn::Color mIceBarrier;         // +0x16D0, debug label "IceBarrier"
    float mUnk16E0;                 // +0x16E0, 0x80255A64
    float mUnk16E4;                 // +0x16E4, 0x80255A68
    float mUnk16E8;                 // +0x16E8, 0x80255A6C
    float mUnk16EC;                 // +0x16EC, 0x80255A70
    atn::Color mForestBarrier;      // +0x16F0, debug label "ForestBarrier"
    atn::Color mHolyBarrier;        // +0x1700, debug label "HolyBarrier"
};

#endif  // EM101ELDERZESYA_H
