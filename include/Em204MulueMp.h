#pragma once
#ifndef EM204MULUEMP_H
#define EM204MULUEMP_H

#include "SpecialEnemyBase.h"
#include "atn/ColliCapsule.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1860 (operator new before 0x805A55A4). Constructor 0x802B23E8, destructor 0x802B73FC, vtable 0x80786204.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em204MulueMp : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1550;
    struct Unk1594;

    Em204MulueMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em204MulueMp();                              // slot 0  0x802B73FC
    virtual bool Query();                                 // slot 1  0x802B28BC
    virtual void LoopExecute();                           // slot 2  0x802B2F64
    virtual void Draw();                                  // slot 3  0x802B3248
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802B3498
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802B3534
    virtual void UpdateDamageSphere();                    // slot 19 0x802B5134
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802B5214
    virtual void vfunc57();                               // slot 57 0x802B6758
    virtual void vfunc61();                               // slot 61 0x802B3684
    virtual void SetActionMode(int mode);                 // slot 62 0x802B43C0
    virtual void vfunc63();                               // slot 63 0x802B3764
    virtual void vfunc64();                               // slot 64 0x802B43C4
    virtual void GetSyncState(SyncState* state);          // slot 66 0x802B7230
    virtual void SetSyncState(const SyncState* state);    // slot 67 0x802B725C

    CharaTask* mUnk14D4;                        // +0x14D4, 0x802B37C4
    unsigned char mUnk14D8[0x4];                // +0x14D8, unknown
    int mUnk14DC;                               // +0x14DC, 0x802B2428
    int mUnk14E0;                               // +0x14E0, 0x802B242C
    int mUnk14E4;                               // +0x14E4, 0x802B2430
    int mUnk14E8;                               // +0x14E8, 0x802B2434
    int mUnk14EC;                               // +0x14EC, 0x802B2438
    int mUnk14F0;                               // +0x14F0, 0x802B243C
    int mUnk14F4;                               // +0x14F4, 0x802B2440
    float mUnk14F8;                             // +0x14F8, 0x802B2444
    int mUnk14FC;                               // +0x14FC, 0x802B2448
    int mUnk1500;                               // +0x1500, 0x802B244C
    int mUnk1504;                               // +0x1504, 0x802B2450
    int mUnk1508;                               // +0x1508, 0x802B2454
    int mUnk150C;                               // +0x150C, 0x802B2458
    int mUnk1510;                               // +0x1510, 0x802B245C
    int mUnk1514;                               // +0x1514, 0x802B6ADC
    int mUnk1518;                               // +0x1518, 0x802B2460
    int mUnk151C;                               // +0x151C, 0x802B3668
    int mUnk1520;                               // +0x1520, 0x802B2464
    atn::EffFile mUnk1524;                      // +0x1524, constructed at 0x802B2468
    atn::EfpFile mUnk1530;                      // +0x1530, constructed at 0x802B2470
    atn::EfpFile mUnk153C;                      // +0x153C, constructed at 0x802B2478
    atn::SoundHandle mUnk1548;                  // +0x1548, constructed at 0x802B2480
    atn::static_vector<Unk1550*, 16> mUnk154C;  // +0x154C, count and items, 0x802B2494; capacity up to the next known member
    atn::static_vector<Unk1594*, 16> mUnk1590;  // +0x1590, count and items, 0x802B24A0; capacity up to the next known member
    atn::Vector3 mUnk15D4;                      // +0x15D4, 0x802B2EBC
    float mUnk15E0;                             // +0x15E0, 0x802B24A4
    atn::Vector3 mUnk15E4;                      // +0x15E4, 0x802B3B24
    int mUnk15F0;                               // +0x15F0, 0x802B6C3C
    int mUnk15F4;                               // +0x15F4, 0x802B6C38
    int mUnk15F8;                               // +0x15F8, 0x802B24A8
    float mUnk15FC;                             // +0x15FC, 0x802B24AC
    int mUnk1600;                               // +0x1600, 0x802B24B0
    int mUnk1604;                               // +0x1604, 0x802B24B4
    int mUnk1608;                               // +0x1608, 0x802B24B8
    float mUnk160C[6][4];                       // +0x160C, written by the constructor from 0x802B259C, read with stride 0x10
    const db::Skill* mUnk166C;                  // +0x166C, 0x802B2814
    const db::Skill* mUnk1670;                  // +0x1670, 0x802B281C
    const db::Skill* mUnk1674;                  // +0x1674, 0x802B2820
    const db::Skill* mUnk1678;                  // +0x1678, 0x802B2824
    const db::Skill* mUnk167C;                  // +0x167C, 0x802B2828
    const db::Skill* mUnk1680;                  // +0x1680, 0x802B282C
    const db::Skill* mUnk1684;                  // +0x1684, 0x802B24BC
    const db::Skill* mUnk1688;                  // +0x1688, 0x802B2834
    const db::Skill* mUnk168C;                  // +0x168C, 0x802B2838
    const db::Skill* mUnk1690;                  // +0x1690, 0x802B2D90
    const db::Skill* mUnk1694;                  // +0x1694, 0x802B2DBC
    atn::ColliCapsule mUnk1698;                 // +0x1698, constructed at 0x802B24C0
    atn::ColliCapsule mUnk16F0;                 // +0x16F0, constructed at 0x802B24DC
    atn::ColliCapsule mUnk1748;                 // +0x1748, constructed at 0x802B24F0
    atn::ColliCapsule mUnk17A0;                 // +0x17A0, constructed at 0x802B2504
    atn::ColliCapsule mUnk17F8;                 // +0x17F8, constructed at 0x802B2518
    atn::LH_Binary mUnk1850;                    // +0x1850, constructed at 0x802B2528
    atn::MindowsScopePtr mUnk1858;              // +0x1858, destroyed at 0x802B7444
    int mDebugDisp;                             // +0x185C, debug label "DebugDisp"
};

#endif  // EM204MULUEMP_H
