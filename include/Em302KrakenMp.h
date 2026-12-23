#pragma once
#ifndef EM302KRAKENMP_H
#define EM302KRAKENMP_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1660 (operator new before 0x805A5AEC). Constructor 0x802DDDB8, destructor 0x802E1DF0, vtable 0x80786F9C.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em302KrakenMp : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1594;
    struct Unk15E0;
    struct Unk15E8;
    struct Unk160C;
    struct Unk1618;
    struct Unk1638;

    Em302KrakenMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em302KrakenMp();                             // slot 0  0x802E1DF0
    virtual bool Query();                                 // slot 1  0x802DE27C
    virtual void LoopExecute();                           // slot 2  0x802DEE28
    virtual void Draw();                                  // slot 3  0x802DF384
    virtual void UpdateCollision();                       // slot 6  0x802DFFF4
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802DF96C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802DFA78
    virtual void InitDamageSphere();                      // slot 18 0x802DFA9C
    virtual void UpdateDamageSphere();                    // slot 19 0x802DFF3C
    virtual float GetConditionEffScale() const;           // slot 34 0x802E1D48
    virtual atn::Vector3 GetConditionEffOffset() const;   // slot 35 0x802E1D30
    virtual atn::Vector3 vfunc41();                       // slot 41 0x802E1CA0
    virtual bool GetWallSlashTarget(atn::Vector3& target) const;  // slot 42 0x802E0100
    virtual boost::function<void(), std::allocator<void> > GetSpecialWallSlashFunc(CharaTask* chara);  // slot 43 0x802E01A0
    virtual atn::Vector3 vfunc48();                       // slot 48 0x802E1D50
    virtual void vfunc57();                               // slot 57 0x802E1054
    virtual void vfunc61();                               // slot 61 0x802DF398
    virtual void SetActionMode(int mode);                 // slot 62 0x802DF428
    virtual void vfunc63();                               // slot 63 0x802DF570
    virtual void vfunc64();                               // slot 64 0x802DF968
    virtual void GetSyncState(SyncState* state);          // slot 66 0x802E1A88
    virtual void SetSyncState(const SyncState* state);    // slot 67 0x802E1ACC

    int mUnk14D4;                      // +0x14D4, 0x802DDDF8
    unsigned char mUnk14D8[0x4];       // +0x14D8, unknown
    int mUnk14DC;                      // +0x14DC, 0x802DDDFC
    int mUnk14E0;                      // +0x14E0, 0x802DDE00
    int mUnk14E4;                      // +0x14E4, 0x802DDE04
    int mUnk14E8;                      // +0x14E8, 0x802DDE08
    int mUnk14EC;                      // +0x14EC, 0x802DDE0C
    float mUnk14F0;                    // +0x14F0, 0x802DDE10
    int mUnk14F4;                      // +0x14F4, 0x802DDE14
    int mUnk14F8;                      // +0x14F8, 0x802DDE18
    int mUnk14FC;                      // +0x14FC, 0x802DDE1C
    int mUnk1500;                      // +0x1500, 0x802DDE20
    atn::Vector3 mUnk1504;             // +0x1504, 0x802E0A10
    atn::EfpFile mUnk1510;             // +0x1510, constructed at 0x802DDE24
    int mUnk151C;                      // +0x151C, 0x802DDE28
    atn::EfpFile mUnk1520;             // +0x1520, constructed at 0x802DDE30
    atn::EfpFile mUnk152C;             // +0x152C, constructed at 0x802DDE38
    int mUnk1538;                      // +0x1538, 0x802DDE44
    int mUnk153C;                      // +0x153C, 0x802DDE4C
    int mUnk1540;                      // +0x1540, 0x802DDE50
    int mUnk1544;                      // +0x1544, 0x802DDE54
    int mUnk1548;                      // +0x1548, 0x802DDE58
    int mUnk154C;                      // +0x154C, 0x802DDE5C
    int mUnk1550;                      // +0x1550, 0x802DDE60
    int mUnk1554;                      // +0x1554, 0x802DDE64
    int mUnk1558;                      // +0x1558, 0x802DDE68
    int mUnk155C;                      // +0x155C, 0x802DDE6C
    atn::SoundHandle mUnk1560;         // +0x1560, constructed at 0x802DDE70
    atn::EfpFile mUnk1564;             // +0x1564, constructed at 0x802DDE78
    atn::EfpFile mUnk1570;             // +0x1570, constructed at 0x802DDE80
    atn::EfpFile mUnk157C;             // +0x157C, constructed at 0x802DDE88
    atn::EfpFile mUnk1588;             // +0x1588, constructed at 0x802DDE90
    std::vector<Unk1594> mUnk1594;     // +0x1594, destroyed at 0x802E1FD0, element type unknown
    atn::Vector3 mUnk15A0;             // +0x15A0, 0x802E11F8
    int mUnk15AC;                      // +0x15AC, 0x802DDEC4
    int mUnk15B0;                      // +0x15B0, 0x802DDEC8
    atn::Vector3 mUnk15B4;             // +0x15B4, 0x802E0E04
    atn::EfpFile mUnk15C0;             // +0x15C0, constructed at 0x802DDED8
    atn::EfpFile mUnk15CC;             // +0x15CC, constructed at 0x802DDEE0
    int mUnk15D8;                      // +0x15D8, 0x802DDEE8
    int mUnk15DC;                      // +0x15DC, 0x802DDEF0
    Unk15E0* mUnk15E0;                 // +0x15E0, 0x802DDEF4
    int mUnk15E4;                      // +0x15E4, 0x802DDEF8
    std::vector<Unk15E8*> mUnk15E8;    // +0x15E8, destroyed at 0x802E1F64
    std::vector<int> mUnk15F4;         // +0x15F4, destroyed at 0x802E1F34, 4-byte elements
    unsigned char mUnk1600[0x8];       // +0x1600, unknown
    int mUnk1608;                      // +0x1608, 0x802DDF14
    std::vector<Unk160C> mUnk160C;     // +0x160C, destroyed at 0x802E1F04, element type unknown
    std::vector<Unk1618> mUnk1618;     // +0x1618, destroyed at 0x802E1ED4, element type unknown
    std::vector<CharaTask*> mUnk1624;  // +0x1624, destroyed at 0x802E1EA4
    atn::LH_Binary mUnk1630;           // +0x1630, constructed at 0x802DDF3C
    std::vector<Unk1638> mUnk1638;     // +0x1638, destroyed at 0x802E1E64, element type unknown
    int mUnk1644;                      // +0x1644, 0x802DE220
    int mUnk1648;                      // +0x1648, 0x802DDF80
    int mUnk164C;                      // +0x164C, 0x802DDF84
    bool mUnk1650;                     // +0x1650, 0x802DDF88
    int mUnk1654;                      // +0x1654, 0x802E107C
    atn::MindowsScopePtr mUnk1658;     // +0x1658, destroyed at 0x802E1E38
    int mDebugDisp;                    // +0x165C, debug label "DebugDisp"
};

#endif  // EM302KRAKENMP_H
