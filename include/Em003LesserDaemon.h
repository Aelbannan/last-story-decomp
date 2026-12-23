#pragma once
#ifndef EM003LESSERDAEMON_H
#define EM003LESSERDAEMON_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x16F0 (operator new before 0x805A5980). Constructor 0x8024A650, destructor 0x8024AB20, vtable 0x80784210.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em003LesserDaemon : public EnemyTask {
public:
    Em003LesserDaemon(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em003LesserDaemon();                   // slot 0  0x8024AB20
    virtual bool Query();                           // slot 1  0x8024AD30
    virtual void LoopExecute();                     // slot 2  0x8024B4F0
    virtual void Draw();                            // slot 3  0x8024C468
    virtual void ControlMotion();                   // slot 7  0x8024CD24
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x8024C46C
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x8024CC78
    virtual void StartBombDead();                   // slot 32 0x8024BE90
    virtual void vfunc57();                         // slot 57 0x8024E690

    CharaTask* mUnk14B0;                           // +0x14B0, 0x8024A688
    int mUnk14B4;                                  // +0x14B4, 0x8024A68C
    int mUnk14B8;                                  // +0x14B8, 0x8024A690
    int mUnk14BC;                                  // +0x14BC, 0x8024A694
    int mUnk14C0;                                  // +0x14C0, 0x8024A698
    int mUnk14C4;                                  // +0x14C4, 0x8024A69C
    const db::Skill* mUnk14C8;                     // +0x14C8, 0x8024A6A0
    const db::Skill* mUnk14CC;                     // +0x14CC, 0x8024B024
    const db::Skill* mUnk14D0;                     // +0x14D0, 0x8024A6A4
    const db::Skill* mUnk14D4;                     // +0x14D4, 0x8024A6A8
    const db::Skill* mUnk14D8;                     // +0x14D8, 0x8024A6AC
    int mUnk14DC;                                  // +0x14DC, 0x8024A838
    int mUnk14E0;                                  // +0x14E0, 0x8024D1E8
    int mUnk14E4;                                  // +0x14E4, 0x8024A83C
    int mUnk14E8;                                  // +0x14E8, 0x8024C508
    atn::EfpFile mUnk14EC;                         // +0x14EC, constructed at 0x8024A6B0
    atn::EfpFile mUnk14F8;                         // +0x14F8, constructed at 0x8024A6B8
    atn::EfpFile mUnk1504;                         // +0x1504, constructed at 0x8024A6C0
    atn::EfpFile mUnk1510;                         // +0x1510, constructed at 0x8024A6C8
    atn::EfpFile mUnk151C;                         // +0x151C, constructed at 0x8024A6D0
    atn::EffFile mUnk1528;                         // +0x1528, constructed at 0x8024A6D8
    atn::EffFile mUnk1534;                         // +0x1534, constructed at 0x8024A6E0
    atn::EfpFile mUnk1540;                         // +0x1540, constructed at 0x8024A6E8
    atn::EfpFile mUnk154C;                         // +0x154C, constructed at 0x8024A6F0
    atn::EfpFile mUnk1558;                         // +0x1558, constructed at 0x8024A6F8
    atn::EfpFile mUnk1564;                         // +0x1564, constructed at 0x8024A700
    atn::EfpFile mUnk1570;                         // +0x1570, constructed at 0x8024A708
    atn::EfpFile mUnk157C;                         // +0x157C, constructed at 0x8024A710
    atn::LH_Binary mUnk1588;                       // +0x1588, constructed at 0x8024A71C
    atn::static_vector<atn::Vector3, 8> mUnk1590;  // +0x1590, count and items, 0x8024A80C; capacity up to the next known member
    atn::Vector3 mUnk15F4;                         // +0x15F4, 0x8024D3F8
    atn::Vector3 mUnk1600;                         // +0x1600, 0x802500FC
    float mUnk160C;                                // +0x160C, 0x8024BA7C
    atn::Vector3 mUnk1610;                         // +0x1610, 0x8024E414
    int mUnk161C;                                  // +0x161C, 0x8024A770
    int mUnk1620;                                  // +0x1620, 0x8024A774
    int mUnk1624;                                  // +0x1624, 0x8024A810
    int mUnk1628;                                  // +0x1628, 0x8024A7B8
    int mUnk162C;                                  // +0x162C, 0x8024A7C8
    int mUnk1630;                                  // +0x1630, 0x8024A7D8
    int mUnk1634;                                  // +0x1634, 0x8024A7E8
    int mUnk1638;                                  // +0x1638, 0x8024A7F8
    int mUnk163C;                                  // +0x163C, 0x8024A808
    int mUnk1640;                                  // +0x1640, 0x8024A814
    float mUnk1644;                                // +0x1644, 0x8024A778
    float mUnk1648;                                // +0x1648, 0x8024A77C
    int mUnk164C;                                  // +0x164C, 0x8024A818
    int mUnk1650;                                  // +0x1650, 0x8024D678
    int mUnk1654;                                  // +0x1654, 0x8024A780
    int mUnk1658;                                  // +0x1658, 0x8024A784
    unsigned char mUnk165C[0x4];                   // +0x165C, unknown
    float mUnk1660;                                // +0x1660, 0x8024A788
    float mUnk1664;                                // +0x1664, 0x8024A78C
    float mUnk1668;                                // +0x1668, 0x8024A790
    float mUnk166C;                                // +0x166C, 0x8024A794
    int mUnk1670;                                  // +0x1670, 0x8024A81C
    int mUnk1674;                                  // +0x1674, 0x8024A7B4
    int mUnk1678;                                  // +0x1678, 0x8024A7C4
    int mUnk167C;                                  // +0x167C, 0x8024A7D4
    int mUnk1680;                                  // +0x1680, 0x8024A7E4
    int mUnk1684;                                  // +0x1684, 0x8024A7F4
    int mUnk1688;                                  // +0x1688, 0x8024A804
    int mUnk168C;                                  // +0x168C, 0x8024A7AC
    int mUnk1690;                                  // +0x1690, 0x8024A7BC
    int mUnk1694;                                  // +0x1694, 0x8024A7CC
    int mUnk1698;                                  // +0x1698, 0x8024A7DC
    int mUnk169C;                                  // +0x169C, 0x8024A7EC
    int mUnk16A0;                                  // +0x16A0, 0x8024A7FC
    int mUnk16A4;                                  // +0x16A4, 0x8024A7B0
    int mUnk16A8;                                  // +0x16A8, 0x8024A7C0
    int mUnk16AC;                                  // +0x16AC, 0x8024A7D0
    int mUnk16B0;                                  // +0x16B0, 0x8024A7E0
    int mUnk16B4;                                  // +0x16B4, 0x8024A7F0
    int mUnk16B8;                                  // +0x16B8, 0x8024A800
    int mUnk16BC;                                  // +0x16BC, 0x8024A820
    float mUnk16C0;                                // +0x16C0, 0x8024A798
    int mUnk16C4;                                  // +0x16C4, 0x8024A824
    float mUnk16C8;                                // +0x16C8, 0x8024A79C
    int mUnk16CC;                                  // +0x16CC, 0x8024A7A0
    int mUnk16D0;                                  // +0x16D0, 0x8024A7A4
    int mUnk16D4;                                  // +0x16D4, 0x8024A7A8
    atn::static_vector<EnemyTask*, 2> mUnk16D8;    // +0x16D8, count and items, 0x8024A828; capacity up to the next known member
    int mUnk16E4;                                  // +0x16E4, 0x8024A82C
    atn::MindowsScopePtr mUnk16E8;                 // +0x16E8, destroyed at 0x8024AB68
    int mUnk16EC;                                  // +0x16EC, 0x8024A834, possibly the folder returned by CreateFolder
};

#endif  // EM003LESSERDAEMON_H
