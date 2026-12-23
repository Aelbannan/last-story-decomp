#pragma once
#ifndef EM203GREATERDAEMONRED_H
#define EM203GREATERDAEMONRED_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x16D0 (operator new before 0x805A59E8). Constructor 0x80293738, destructor 0x80293BC8, vtable 0x80785978.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em203GreaterDaemonRed : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1540;
    struct Unk1564;
    struct Unk1570;
    struct Unk15A8;
    struct Unk15D4;
    struct Unk1610;
    struct Unk161C;

    Em203GreaterDaemonRed(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em203GreaterDaemonRed();                     // slot 0  0x80293BC8
    virtual bool Query();                                 // slot 1  0x80293E30
    virtual void LoopExecute();                           // slot 2  0x802946BC
    virtual void Draw();                                  // slot 3  0x80294F88
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802956D8
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80295988
    virtual void InitDamageSphere();                      // slot 18 0x80295BE4
    virtual void UpdateDamageSphere();                    // slot 19 0x80295DB8
    virtual atn::Vector3 vfunc20();                       // slot 20 0x8029BDC8
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x80296160
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x8029A564
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x8029A580
    virtual float GetSpecialAttackLimit();                // slot 26 0x8029CA7C
    virtual float GetConditionEffScale() const;           // slot 34 0x8029CA74
    virtual atn::Vector3 vfunc48();                       // slot 48 0x8029CA84
    virtual void GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const;  // slot 49 0x8029C728
    virtual atn::Vector3 GetMeteorCameraTargetOffset(float a) const;  // slot 50 0x8029C8CC
    virtual float GetMeteorCameraAddScale() const;        // slot 51 0x8029CA6C
    virtual atn::Vector3 GetKagenuiTargetPosition(const CharaTask* a) const;  // slot 52 0x8029C94C
    virtual float GetKagenuiCameraAddScale() const;       // slot 53 0x8029CA64
    virtual float GetKagenuiTargetRotate(const atn::Vector3& a) const;  // slot 54 0x8029CA54
    virtual bool vfunc55();                               // slot 55 0x8029C69C
    virtual void vfunc57();                               // slot 57 0x80299EF8
    virtual void vfunc60();                               // slot 60 0x802959EC, new

    CharaTask* mUnk14B0;             // +0x14B0, 0x80293784
    int mUnk14B4;                    // +0x14B4, 0x80293790
    int mUnk14B8;                    // +0x14B8, 0x80293794
    int mUnk14BC;                    // +0x14BC, 0x80293798
    int mUnk14C0;                    // +0x14C0, 0x8029379C
    int mUnk14C4;                    // +0x14C4, 0x802937A0
    int mUnk14C8;                    // +0x14C8, 0x802937A4
    int mUnk14CC;                    // +0x14CC, 0x802937A8
    int mUnk14D0;                    // +0x14D0, 0x802937AC
    const db::Skill* mUnk14D4;       // +0x14D4, 0x80293B38
    const db::Skill* mUnk14D8;       // +0x14D8, 0x80293B54
    const db::Skill* mUnk14DC;       // +0x14DC, 0x80293B40
    const db::Skill* mUnk14E0;       // +0x14E0, 0x80293B58
    const db::Skill* mUnk14E4;       // +0x14E4, 0x80293B44
    const db::Skill* mUnk14E8;       // +0x14E8, 0x80293B5C
    const db::Skill* mUnk14EC;       // +0x14EC, 0x80293B48
    const db::Skill* mUnk14F0;       // +0x14F0, 0x80293B60
    const db::Skill* mUnk14F4;       // +0x14F4, 0x80293B4C
    const db::Skill* mUnk14F8;       // +0x14F8, 0x80293B64
    const db::Skill* mUnk14FC;       // +0x14FC, 0x80293B50
    const db::Skill* mUnk1500;       // +0x1500, 0x80293B68
    std::vector<int> mUnk1504[2];    // +0x1504, array built at 0x802937B0, 4-byte elements
    int mUnk151C;                    // +0x151C, 0x802937BC
    int mUnk1520;                    // +0x1520, 0x802937C0
    int mUnk1524;                    // +0x1524, 0x802937C4
    int mUnk1528;                    // +0x1528, 0x80296FE4
    float mUnk152C;                  // +0x152C, 0x802937C8
    atn::Vector3 mUnk1530;           // +0x1530, 0x80294D9C
    int mUnk153C;                    // +0x153C, 0x802937CC
    Unk1540* mUnk1540;               // +0x1540, 0x802937D0
    float mUnk1544;                  // +0x1544, 0x8029A9F8
    float mUnk1548;                  // +0x1548, 0x80298E40
    atn::Vector3 mUnk154C;           // +0x154C, 0x8029A768
    atn::Vector3 mUnk1558;           // +0x1558, 0x80294730
    std::vector<Unk1564*> mUnk1564;  // +0x1564, destroyed at 0x80293DD8
    std::vector<Unk1570> mUnk1570;   // +0x1570, destroyed at 0x80293DA8, element type unknown
    int mUnk157C;                    // +0x157C, 0x802937F8
    int mUnk1580;                    // +0x1580, 0x802937FC
    int mUnk1584;                    // +0x1584, 0x80293800
    int mUnk1588;                    // +0x1588, 0x80299020
    atn::Vector3 mUnk158C;           // +0x158C, 0x802990EC
    atn::Vector3 mUnk1598;           // +0x1598, 0x8029910C
    unsigned char mUnk15A4[0x4];     // +0x15A4, unknown
    std::vector<Unk15A8> mUnk15A8;   // +0x15A8, destroyed at 0x80293D78, element type unknown (stride 0x10)
    CharaTask* mUnk15B4;             // +0x15B4, 0x802965EC
    int mUnk15B8;                    // +0x15B8, 0x80293810
    atn::EfpFile mUnk15BC;           // +0x15BC, constructed at 0x80293814
    atn::EfpFile mUnk15C8;           // +0x15C8, constructed at 0x8029381C
    std::vector<Unk15D4> mUnk15D4;   // +0x15D4, destroyed at 0x80293D0C, element type unknown (stride 0x10)
    int mUnk15E0;                    // +0x15E0, 0x80293830
    atn::EfpFile mUnk15E4;           // +0x15E4, constructed at 0x80293834
    atn::EfpFile mUnk15F0;           // +0x15F0, constructed at 0x8029383C
    int mUnk15FC;                    // +0x15FC, 0x80293840
    int mUnk1600;                    // +0x1600, 0x80293848
    int mUnk1604;                    // +0x1604, 0x8029384C
    int mUnk1608;                    // +0x1608, 0x80293850
    int mUnk160C;                    // +0x160C, 0x80293854
    std::vector<Unk1610> mUnk1610;   // +0x1610, destroyed at 0x80293CA0, element type unknown
    std::vector<Unk161C> mUnk161C;   // +0x161C, destroyed at 0x80293C70, element type unknown
    unsigned char mUnk1628[0x4];     // +0x1628, unknown
    atn::EfpFile mUnk162C;           // +0x162C, constructed at 0x80293870
    CharaTask* mUnk1638;             // +0x1638, 0x8029387C
    atn::Vector3 mUnk163C;           // +0x163C, 0x8029B67C
    atn::Vector3 mUnk1648;           // +0x1648, 0x8029B688
    unsigned char mUnk1654[0xC];     // +0x1654, unknown; +0x1654: address passed to fn_8000D124 at 0x80294660
    atn::LH_Binary mUnk1660;         // +0x1660, constructed at 0x8029389C
    atn::MindowsScopePtr mUnk1668;   // +0x1668, destroyed at 0x80293C10
    int mUnk166C;                    // +0x166C, 0x80293918, possibly the folder returned by CreateFolder
    float mUnk1670;                  // +0x1670, 0x80293F64
    float mUnk1674;                  // +0x1674, 0x802938DC
    float mUnk1678;                  // +0x1678, 0x80293FB4
    int mUnk167C;                    // +0x167C, 0x80293FDC
    int mUnk1680;                    // +0x1680, 0x802938E4
    int mUnk1684;                    // +0x1684, 0x802938E8
    int mUnk1688;                    // +0x1688, 0x802938EC
    float mUnk168C;                  // +0x168C, 0x8029407C
    int mUnk1690;                    // +0x1690, 0x802940CC
    int mUnk1694;                    // +0x1694, 0x802940A4
    int mUnk1698;                    // +0x1698, 0x802940F4
    int mUnk169C;                    // +0x169C, 0x8029411C
    int mUnk16A0;                    // +0x16A0, 0x80294144
    int mUnk16A4;                    // +0x16A4, 0x802938F0
    int mUnk16A8;                    // +0x16A8, 0x802938F4
    int mUnk16AC;                    // +0x16AC, 0x802941BC
    float mUnk16B0;                  // +0x16B0, 0x802938F8
    float mUnk16B4;                  // +0x16B4, 0x802938FC
    float mUnk16B8;                  // +0x16B8, 0x80294234
    float mUnk16BC;                  // +0x16BC, 0x8029425C
    float mUnk16C0;                  // +0x16C0, 0x80293900
    float mUnk16C4;                  // +0x16C4, 0x80293904
    float mUnk16C8;                  // +0x16C8, 0x80293908
    float mUnk16CC;                  // +0x16CC, 0x8029390C
};

#endif  // EM203GREATERDAEMONRED_H
