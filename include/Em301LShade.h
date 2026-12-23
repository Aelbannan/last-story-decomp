#pragma once
#ifndef EM301LSHADE_H
#define EM301LSHADE_H

#include "SpecialEnemyBase.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x16B0 (operator new before 0x805A5508). Constructor 0x802D0038, destructor 0x802D710C, vtable 0x80786C44.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em301LShade : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk15AC;
    struct Unk162C;

    Em301LShade(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em301LShade();                               // slot 0  0x802D710C
    virtual bool Query();                                 // slot 1  0x802D0594
    virtual void LoopExecute();                           // slot 2  0x802D0B84
    virtual void Draw();                                  // slot 3  0x802D228C
    virtual void UpdateCollision();                       // slot 6  0x802D320C
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802D22A0
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802D2820
    virtual void InitDamageSphere();                      // slot 18 0x802D2844
    virtual void UpdateDamageSphere();                    // slot 19 0x802D30DC
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802D32C8
    virtual void vfunc57();                               // slot 57 0x802D52A0
    virtual void vfunc61();                               // slot 61 0x802D7108
    virtual void SetActionMode(int mode);                 // slot 62 0x802D7104
    virtual void vfunc63();                               // slot 63 0x802D7100
    virtual void vfunc64();                               // slot 64 0x802D70FC

    int mUnk14D4;                      // +0x14D4, 0x802D0078
    int mUnk14D8;                      // +0x14D8, 0x802D007C
    int mUnk14DC;                      // +0x14DC, 0x802D0080
    int mUnk14E0;                      // +0x14E0, 0x802D0084
    int mUnk14E4;                      // +0x14E4, 0x802D0088
    int mUnk14E8;                      // +0x14E8, 0x802D008C
    int mUnk14EC;                      // +0x14EC, 0x802D0090
    int mUnk14F0;                      // +0x14F0, 0x802D0094
    int mUnk14F4;                      // +0x14F4, 0x802D0098
    int mUnk14F8;                      // +0x14F8, 0x802D009C
    int mUnk14FC;                      // +0x14FC, 0x802D00A0
    int mUnk1500;                      // +0x1500, 0x802D00A4
    int mUnk1504;                      // +0x1504, 0x802D00A8
    int mUnk1508;                      // +0x1508, 0x802D00AC
    int mUnk150C;                      // +0x150C, 0x802D00B0
    int mUnk1510;                      // +0x1510, 0x802D3504
    atn::EfpFile mUnk1514;             // +0x1514, constructed at 0x802D00B4
    atn::EfpFile mUnk1520;             // +0x1520, constructed at 0x802D00BC
    int mUnk152C;                      // +0x152C, 0x802D00C8
    int mUnk1530;                      // +0x1530, 0x802D00D0
    int mUnk1534;                      // +0x1534, 0x802D00D4
    int mUnk1538;                      // +0x1538, 0x802D00D8
    atn::Vector3 mUnk153C;             // +0x153C, 0x802D4424
    atn::EfpFile mUnk1548;             // +0x1548, constructed at 0x802D00DC
    atn::EfpFile mUnk1554;             // +0x1554, constructed at 0x802D00E4
    int mUnk1560;                      // +0x1560, 0x802D00FC
    float mUnk1564;                    // +0x1564, 0x802D0100
    float mUnk1568;                    // +0x1568, 0x802D0104
    float mUnk156C;                    // +0x156C, 0x802D0108
    atn::Vector3 mUnk1570;             // +0x1570, 0x802D46E0
    atn::EffFile mUnk157C;             // +0x157C, constructed at 0x802D0118
    atn::EfpFile mUnk1588;             // +0x1588, constructed at 0x802D0120
    atn::EfpFile mUnk1594;             // +0x1594, constructed at 0x802D0128
    atn::EfpFile mUnk15A0;             // +0x15A0, constructed at 0x802D0130
    std::vector<Unk15AC> mUnk15AC;     // +0x15AC, destroyed at 0x802D72B8, element type unknown (stride 0x1C)
    int mUnk15B8;                      // +0x15B8, 0x802D0150
    atn::Vector3 mUnk15BC;             // +0x15BC, 0x802D52E4
    int mUnk15C8;                      // +0x15C8, 0x802D0160
    atn::EfpFile mUnk15CC;             // +0x15CC, constructed at 0x802D0164
    atn::EfpFile mUnk15D8;             // +0x15D8, constructed at 0x802D016C
    int mUnk15E4;                      // +0x15E4, 0x802D2360
    int mUnk15E8;                      // +0x15E8, 0x802D0178
    int mUnk15EC;                      // +0x15EC, 0x802D0188
    atn::EfpFile mUnk15F0[2];          // +0x15F0, array built at 0x802D0194
    atn::EfpFile mUnk1608;             // +0x1608, constructed at 0x802D019C
    atn::EfpFile mUnk1614;             // +0x1614, constructed at 0x802D01A4
    CharaTask* mUnk1620;               // +0x1620, 0x802D01AC
    int mUnk1624;                      // +0x1624, 0x802D01B4
    int mUnk1628;                      // +0x1628, 0x802D01B8
    std::vector<Unk162C*> mUnk162C;    // +0x162C, destroyed at 0x802D71F4
    std::vector<int> mUnk1638;         // +0x1638, destroyed at 0x802D71C4, 4-byte elements
    std::vector<CharaTask*> mUnk1644;  // +0x1644, destroyed at 0x802D7194
    atn::LH_Binary mUnk1650;           // +0x1650, constructed at 0x802D01E0
    int mUnk1658;                      // +0x1658, 0x802D024C
    float mUnk165C;                    // +0x165C, 0x802D0210
    float mUnk1660;                    // +0x1660, 0x802D021C
    float mUnk1664;                    // +0x1664, 0x802D0220
    float mUnk1668;                    // +0x1668, 0x802D0224
    int mUnk166C;                      // +0x166C, 0x802D0228
    int mUnk1670;                      // +0x1670, 0x802D0250
    bool mUnk1674;                     // +0x1674, 0x802D0254
    int mUnk1678;                      // +0x1678, 0x802D022C
    int mUnk167C;                      // +0x167C, 0x802D0258
    int mUnk1680;                      // +0x1680, 0x802D0230
    int mUnk1684;                      // +0x1684, 0x802D025C
    int mUnk1688;                      // +0x1688, 0x802D0234
    int mUnk168C;                      // +0x168C, 0x802D0260
    int mUnk1690;                      // +0x1690, 0x802D0238
    int mUnk1694;                      // +0x1694, 0x802D0264
    int mUnk1698;                      // +0x1698, 0x802D023C
    int mUnk169C;                      // +0x169C, 0x802D0268
    int mUnk16A0;                      // +0x16A0, 0x802D0240
    int mUnk16A4;                      // +0x16A4, 0x802D026C
    atn::MindowsScopePtr mUnk16A8;     // +0x16A8, destroyed at 0x802D7154
    int mUnk16AC;                      // +0x16AC, 0x802D0274, possibly the folder returned by CreateFolder
};

#endif  // EM301LSHADE_H
