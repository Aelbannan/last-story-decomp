#pragma once
#ifndef EM310GARGOYLE_H
#define EM310GARGOYLE_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1610 (operator new before 0x805A5778). Constructor 0x8030A144, destructor 0x8030A5D8, vtable 0x807880D0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em310Gargoyle : public EnemyTask {
public:
    // sizeof 0x08.
    struct Unk1538 {
        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
    };

    Em310Gargoyle(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em310Gargoyle();                       // slot 0  0x8030A5D8
    virtual bool Query();                           // slot 1  0x8030A6A0
    virtual void LoopExecute();                     // slot 2  0x8030A848
    virtual void Draw();                            // slot 3  0x8030AF10
    virtual void UpdateCollision();                 // slot 6  0x8030D348
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x8030B41C
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x8030B5B0
    virtual void InitDamageSphere();                // slot 18 0x8030D5C8
    virtual void UpdateDamageSphere();              // slot 19 0x8030D9F0

    int mUnk14B0;                   // +0x14B0, 0x8030A190
    int mUnk14B4;                   // +0x14B4, 0x8030A194
    int mUnk14B8;                   // +0x14B8, 0x8030A198
    unsigned char mUnk14BC[0x4];    // +0x14BC, unknown
    int mUnk14C0;                   // +0x14C0, 0x8030A244
    float mUnk14C4;                 // +0x14C4, 0x8030A19C
    int mUnk14C8;                   // +0x14C8, 0x8030A1A0
    float mUnk14CC;                 // +0x14CC, 0x8030A1A4
    int mUnk14D0;                   // +0x14D0, 0x8030A1A8
    int mUnk14D4;                   // +0x14D4, 0x8030A1AC
    unsigned char mUnk14D8[0x4];    // +0x14D8, unknown
    int mUnk14DC;                   // +0x14DC, 0x8030A1B0
    int mUnk14E0;                   // +0x14E0, 0x8030A1B4
    bool mUnk14E4;                  // +0x14E4, 0x8030A1B8
    int mUnk14E8;                   // +0x14E8, 0x8030C5C8
    int mUnk14EC;                   // +0x14EC, 0x8030A1BC
    bool mUnk14F0;                  // +0x14F0, 0x8030A1C0
    bool mUnk14F1;                  // +0x14F1, 0x8030A1C4
    int mUnk14F4;                   // +0x14F4, 0x8030A40C
    int mUnk14F8;                   // +0x14F8, 0x8030A414
    int mUnk14FC;                   // +0x14FC, 0x8030A41C
    CharaTask* mUnk1500;            // +0x1500, 0x8030A404
    CharaTask* mUnk1504;            // +0x1504, 0x8030A410
    CharaTask* mUnk1508;            // +0x1508, 0x8030A418
    bool mUnk150C;                  // +0x150C, 0x8030A598
    bool mUnk150D;                  // +0x150D, 0x8030A1C8
    int mUnk1510;                   // +0x1510, 0x8030A24C
    int mUnk1514;                   // +0x1514, 0x8030A254
    int mUnk1518;                   // +0x1518, 0x8030A25C
    int mUnk151C;                   // +0x151C, 0x8030A264
    int mUnk1520;                   // +0x1520, 0x8030A26C
    int mUnk1524;                   // +0x1524, 0x8030A274
    int mUnk1528;                   // +0x1528, 0x8030A27C
    int mUnk152C;                   // +0x152C, 0x8030A284
    int mUnk1530;                   // +0x1530, 0x8030A28C
    int mUnk1534;                   // +0x1534, 0x8030A294
    Unk1538 mUnk1538[4];            // +0x1538, indexed with stride 8, 0x8030A2A4
    atn::Vector3 mUnk1558;          // +0x1558, 0x8030A2E4
    atn::Vector3 mUnk1564;          // +0x1564, 0x8030A2F4
    atn::Vector3 mUnk1570;          // +0x1570, 0x8030A304
    atn::Vector3 mUnk157C;          // +0x157C, 0x8030A314
    int mUnk1588;                   // +0x1588, 0x8030A1CC
    int mUnk158C;                   // +0x158C, 0x8030A1D0
    float mUnk1590;                 // +0x1590, 0x8030AE40
    atn::Vector3 mUnk1594;          // +0x1594, 0x8030ACB0
    atn::Vector3 mUnk15A0;          // +0x15A0, 0x8030ACB8
    atn::Vector3 mUnk15AC;          // +0x15AC, 0x8030AD44
    atn::Vector3 mUnk15B8;          // +0x15B8, 0x8030ADC0
    atn::Vector3 mUnk15C4;          // +0x15C4, 0x8030AE2C
    float mUnk15D0;                 // +0x15D0, 0x8030A1D4
    atn::EfpFile mUnk15D4;          // +0x15D4, constructed at 0x8030A1D8
    int mDamageCalcMode;            // +0x15E0, debug label "DamageCalcMode"
    atn::Vector3 mUnk15E4;          // +0x15E4, 0x8030AE90
    bool mUnk15F0;                  // +0x15F0, 0x8030A1E8
    bool mUnk15F1;                  // +0x15F1, 0x8030A1EC
    atn::EfpFile mUnk15F4;          // +0x15F4, constructed at 0x8030A1F0
    atn::MindowsScopePtr mUnk1600;  // +0x1600, destroyed at 0x8030A620
    int mDebugDisp;                 // +0x1604, debug label "DebugDisp"
    float mBulletRotX;              // +0x1608, debug label "BulletRotX"
    float mBulletRotY;              // +0x160C, debug label "BulletRotY"
};

#endif  // EM310GARGOYLE_H
