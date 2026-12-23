#pragma once
#ifndef EM203GREATERDAEMONREDMP_H
#define EM203GREATERDAEMONREDMP_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x16D0 (operator new before 0x805A5A1C). Constructor 0x8029CB00, destructor 0x802A4A04, vtable 0x80785B38.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em203GreaterDaemonRedMp : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1508;
    struct Unk1570;
    struct Unk15A8;
    struct Unk15B4;
    struct Unk15EC;
    struct Unk1600;

    Em203GreaterDaemonRedMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em203GreaterDaemonRedMp();                   // slot 0  0x802A4A04
    virtual bool Query();                                 // slot 1  0x8029CF00
    virtual void LoopExecute();                           // slot 2  0x8029D7AC
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8029DEF8
    virtual void InitDamageSphere();                      // slot 18 0x8029E2AC
    virtual void UpdateDamageSphere();                    // slot 19 0x8029E480
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x8029E848
    virtual void vfunc61();                               // slot 61 0x802A4628
    virtual void SetActionMode(int mode);                 // slot 62 0x802A46E0
    virtual void vfunc63();                               // slot 63 0x802A46E4
    virtual void vfunc64();                               // slot 64 0x802A49C4
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x8029DECC
    virtual void GetSyncState(SyncState* state);          // slot 66 0x802A4454
    virtual void SetSyncState(const SyncState* state);    // slot 67 0x802A4478
    virtual void vfunc69();                               // slot 69 0x8029E0B4, new

    CharaTask* mUnk14D4;               // +0x14D4, 0x8029CB48
    int mUnk14D8;                      // +0x14D8, 0x8029CB54
    int mUnk14DC;                      // +0x14DC, 0x8029CB58
    int mUnk14E0;                      // +0x14E0, 0x8029CB5C
    int mUnk14E4;                      // +0x14E4, 0x8029CB60
    const db::Skill* mUnk14E8;         // +0x14E8, 0x8029CB64
    const db::Skill* mUnk14EC;         // +0x14EC, 0x8029CB68
    const db::Skill* mUnk14F0;         // +0x14F0, 0x8029CB6C
    const db::Skill* mUnk14F4;         // +0x14F4, 0x8029D5E8
    const db::Skill* mUnk14F8;         // +0x14F8, 0x8029D61C
    const db::Skill* mUnk14FC;         // +0x14FC, 0x8029CB70
    const db::Skill* mUnk1500;         // +0x1500, 0x8029CB74
    const db::Skill* mUnk1504;         // +0x1504, 0x8029CB78
    std::vector<Unk1508> mUnk1508[6];  // +0x1508, array built at 0x8029CB7C, element type unknown
    int mUnk1550;                      // +0x1550, 0x8029CB88
    int mUnk1554;                      // +0x1554, 0x8029CB90
    int mUnk1558;                      // +0x1558, 0x8029F618
    float mUnk155C;                    // +0x155C, 0x8029CB94
    atn::Vector3 mUnk1560;             // +0x1560, 0x8029E02C
    int mUnk156C;                      // +0x156C, 0x8029CB98
    Unk1570* mUnk1570;                 // +0x1570, 0x8029CB9C
    float mUnk1574;                    // +0x1574, 0x802A0F98
    float mUnk1578;                    // +0x1578, 0x802A0EB0
    atn::Vector3 mUnk157C;             // +0x157C, 0x8029E9F8
    atn::Vector3 mUnk1588;             // +0x1588, 0x8029EA14
    int mUnk1594;                      // +0x1594, 0x802A2F10
    int mUnk1598;                      // +0x1598, 0x802A2F14
    atn::Vector3 mUnk159C;             // +0x159C, 0x802A2474
    std::vector<Unk15A8*> mUnk15A8;    // +0x15A8, destroyed at 0x802A4B64
    std::vector<Unk15B4> mUnk15B4;     // +0x15B4, destroyed at 0x802A4B34, element type unknown
    int mUnk15C0;                      // +0x15C0, 0x8029CBB8
    int mUnk15C4;                      // +0x15C4, 0x8029CBBC
    int mUnk15C8;                      // +0x15C8, 0x8029CBC0
    int mUnk15CC;                      // +0x15CC, 0x802A1580
    atn::Vector3 mUnk15D0;             // +0x15D0, 0x802A164C
    atn::Vector3 mUnk15DC;             // +0x15DC, 0x802A166C
    unsigned char mUnk15E8[0x4];       // +0x15E8, unknown
    std::vector<Unk15EC> mUnk15EC;     // +0x15EC, destroyed at 0x802A4B04, element type unknown (stride 0x10)
    CharaTask* mUnk15F8;               // +0x15F8, 0x8029EC70
    int mUnk15FC;                      // +0x15FC, 0x8029CBD0
    std::vector<Unk1600> mUnk1600;     // +0x1600, destroyed at 0x802A4AD8, element type unknown (stride 0x10)
    int mUnk160C;                      // +0x160C, 0x8029CBE0
    int mUnk1610;                      // +0x1610, 0x8029CBE4
    int mUnk1614;                      // +0x1614, 0x8029CBE8
    int mUnk1618;                      // +0x1618, 0x8029CBEC
    int mUnk161C;                      // +0x161C, 0x8029CBF0
    int mUnk1620;                      // +0x1620, 0x8029CBF4
    std::vector<float> mUnk1624;       // +0x1624, destroyed at 0x802A4AAC
    int mUnk1630;                      // +0x1630, 0x8029CC04
    int mUnk1634;                      // +0x1634, 0x8029CC08
    atn::Vector3 mUnk1638;             // +0x1638, 0x8029F9AC
    int mUnk1644;                      // +0x1644, 0x8029CC0C
    CharaTask* mUnk1648;               // +0x1648, 0x8029CC10
    int mUnk164C;                      // +0x164C, 0x8029CC14
    int mUnk1650;                      // +0x1650, 0x8029CC18
    int mUnk1654;                      // +0x1654, 0x8029CC1C
    int mUnk1658;                      // +0x1658, 0x8029CC20
    int mUnk165C;                      // +0x165C, 0x8029CC24
    int mUnk1660;                      // +0x1660, 0x8029CC28
    int mUnk1664;                      // +0x1664, 0x8029CC2C
    atn::EfpFile mUnk1668;             // +0x1668, constructed at 0x8029CC30
    int mUnk1674;                      // +0x1674, 0x8029CC38
    int mUnk1678;                      // +0x1678, 0x8029CC40
    atn::LH_Binary mUnk167C;           // +0x167C, constructed at 0x8029CC44
    atn::MindowsScopePtr mUnk1684;     // +0x1684, destroyed at 0x802A4A4C
    int mUnk1688;                      // +0x1688, 0x8029CC90, possibly the folder returned by CreateFolder
    float mUnk168C;                    // +0x168C, 0x8029D014
    float mUnk1690;                    // +0x1690, 0x8029CC74
    float mUnk1694;                    // +0x1694, 0x8029D064
    int mUnk1698;                      // +0x1698, 0x8029D08C
    int mUnk169C;                      // +0x169C, 0x8029D0B4
    int mUnk16A0;                      // +0x16A0, 0x8029D0DC
    int mUnk16A4;                      // +0x16A4, 0x8029D104
    int mUnk16A8;                      // +0x16A8, 0x8029CC7C
    int mUnk16AC;                      // +0x16AC, 0x8029CC80
    int mUnk16B0;                      // +0x16B0, 0x8029CC84
    float mUnk16B4;                    // +0x16B4, 0x8029D1A4
    int mUnk16B8;                      // +0x16B8, 0x8029D1F4
    int mUnk16BC;                      // +0x16BC, 0x8029D1CC
    int mUnk16C0;                      // +0x16C0, 0x8029D21C
    int mUnk16C4;                      // +0x16C4, 0x8029D244
    int mUnk16C8;                      // +0x16C8, 0x8029D26C
    // +0x16CC: tail padding or an unused member
};

#endif  // EM203GREATERDAEMONREDMP_H
