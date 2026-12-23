#pragma once
#ifndef EM302KRAKEN_H
#define EM302KRAKEN_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x16B8 (operator new before 0x805A5A84). Constructor 0x802D7480, destructor 0x802D7A3C, vtable 0x80786E20.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em302Kraken : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1554;
    struct Unk15BC;
    struct Unk1634;
    struct Unk163C;
    struct Unk1654;
    struct Unk168C;

    Em302Kraken(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em302Kraken();                               // slot 0  0x802D7A3C
    virtual bool Query();                                 // slot 1  0x802D7E80
    virtual void LoopExecute();                           // slot 2  0x802D8B7C
    virtual void Draw();                                  // slot 3  0x802D9234
    virtual void UpdateCollision();                       // slot 6  0x802D9834
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802D9248
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802D92CC
    virtual void InitDamageSphere();                      // slot 18 0x802D92E4
    virtual void UpdateDamageSphere();                    // slot 19 0x802D977C
    virtual float GetConditionEffScale() const;           // slot 34 0x802DDCF4
    virtual atn::Vector3 GetConditionEffOffset() const;   // slot 35 0x802DDCDC
    virtual bool GetWallSlashTarget(atn::Vector3& target) const;  // slot 42 0x802D9938
    virtual boost::function<void(), std::allocator<void> > GetSpecialWallSlashFunc(CharaTask* chara);  // slot 43 0x802D99D8
    virtual atn::Vector3 vfunc48();                       // slot 48 0x802DDC3C
    virtual void GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const;  // slot 49 0x802D9D5C
    virtual atn::Vector3 GetMeteorCameraTargetOffset(float a) const;  // slot 50 0x802DA01C
    virtual float GetMeteorCameraAddScale() const;        // slot 51 0x802DDC34
    virtual atn::Vector3 GetKagenuiTargetPosition(const CharaTask* a) const;  // slot 52 0x802DA0C8
    virtual float GetKagenuiCameraAddScale() const;       // slot 53 0x802DDC2C
    virtual void vfunc57();                               // slot 57 0x802DBE04

    int mUnk14B0;                      // +0x14B0, 0x802D74C8
    int mUnk14B4;                      // +0x14B4, 0x802D74CC
    int mUnk14B8;                      // +0x14B8, 0x802D74D0
    int mUnk14BC;                      // +0x14BC, 0x802D74D4
    int mUnk14C0;                      // +0x14C0, 0x802D74D8
    int mUnk14C4;                      // +0x14C4, 0x802D74DC
    int mUnk14C8;                      // +0x14C8, 0x802D74E0
    float mUnk14CC;                    // +0x14CC, 0x802D74E4
    int mUnk14D0;                      // +0x14D0, 0x802D74E8
    int mUnk14D4;                      // +0x14D4, 0x802D74EC
    int mUnk14D8;                      // +0x14D8, 0x802D74F0
    int mUnk14DC;                      // +0x14DC, 0x802D74F4
    atn::EfpFile mUnk14E0;             // +0x14E0, constructed at 0x802D74F8
    atn::EfpFile mUnk14EC;             // +0x14EC, constructed at 0x802D7500
    int mUnk14F8;                      // +0x14F8, 0x802D7508
    atn::Vector3 mUnk14FC;             // +0x14FC, 0x802DA7DC
    atn::EfpFile mUnk1508;             // +0x1508, constructed at 0x802D7510
    float mUnk1514;                    // +0x1514, 0x802D7520
    atn::Vector3 mUnk1518;             // +0x1518, 0x802DAAF0
    atn::EffFile mUnk1524;             // +0x1524, constructed at 0x802D7530
    atn::EfpFile mUnk1530;             // +0x1530, constructed at 0x802D7538
    atn::EfpFile mUnk153C;             // +0x153C, constructed at 0x802D7540
    atn::EfpFile mUnk1548;             // +0x1548, constructed at 0x802D7548
    std::vector<Unk1554> mUnk1554;     // +0x1554, destroyed at 0x802D7D74, element type unknown (stride 0x1C)
    int mUnk1560;                      // +0x1560, 0x802D755C
    atn::EfpFile mUnk1564;             // +0x1564, constructed at 0x802D7560
    atn::EfpFile mUnk1570;             // +0x1570, constructed at 0x802D7568
    int mUnk157C;                      // +0x157C, 0x802D7570
    int mUnk1580;                      // +0x1580, 0x802D7578
    int mUnk1584;                      // +0x1584, 0x802D757C
    atn::SoundHandle mUnk1588;         // +0x1588, constructed at 0x802D7580
    atn::EfpFile mUnk158C;             // +0x158C, constructed at 0x802D7588
    atn::EfpFile mUnk1598;             // +0x1598, constructed at 0x802D7590
    atn::EfpFile mUnk15A4;             // +0x15A4, constructed at 0x802D7598
    atn::EfpFile mUnk15B0;             // +0x15B0, constructed at 0x802D75A0
    std::vector<Unk15BC> mUnk15BC;     // +0x15BC, destroyed at 0x802D7C7C, element type unknown
    atn::Vector3 mUnk15C8;             // +0x15C8, 0x802DBF90
    int mUnk15D4;                      // +0x15D4, 0x802D75D0
    int mUnk15D8;                      // +0x15D8, 0x802D75D4
    atn::Vector3 mUnk15DC;             // +0x15DC, 0x802DB710
    atn::EfpFile mUnk15E8;             // +0x15E8, constructed at 0x802D75E4
    atn::EfpFile mUnk15F4;             // +0x15F4, constructed at 0x802D75EC
    int mUnk1600;                      // +0x1600, 0x802D75F4
    int mUnk1604;                      // +0x1604, 0x802D75FC
    int mUnk1608;                      // +0x1608, 0x802D7600
    atn::EfpFile mUnk160C;             // +0x160C, constructed at 0x802D7604
    atn::EfpFile mUnk1618;             // +0x1618, constructed at 0x802D760C
    atn::EfpFile mUnk1624;             // +0x1624, constructed at 0x802D7614
    CharaTask* mUnk1630;               // +0x1630, 0x802D761C
    Unk1634* mUnk1634;                 // +0x1634, 0x802D7624
    int mUnk1638;                      // +0x1638, 0x802D7628
    std::vector<Unk163C*> mUnk163C;    // +0x163C, destroyed at 0x802D7BB0
    std::vector<int> mUnk1648;         // +0x1648, destroyed at 0x802D7B80, 4-byte elements
    Unk1654* mUnk1654;                 // +0x1654, 0x802D7644
    int mUnk1658;                      // +0x1658, 0x802D7648
    int mUnk165C;                      // +0x165C, 0x802D764C
    std::vector<int> mUnk1660;         // +0x1660, destroyed at 0x802D7B50, 4-byte elements
    std::vector<int> mUnk166C;         // +0x166C, destroyed at 0x802D7B20, 4-byte elements
    std::vector<EnemyTask*> mUnk1678;  // +0x1678, destroyed at 0x802D7AF0
    atn::LH_Binary mUnk1684;           // +0x1684, constructed at 0x802D7674
    std::vector<Unk168C> mUnk168C;     // +0x168C, destroyed at 0x802D7AB0, element type unknown
    int mUnk1698;                      // +0x1698, 0x802D79E0
    int mUnk169C;                      // +0x169C, 0x802D76B8
    float mUnk16A0;                    // +0x16A0, 0x802D9108
    atn::MindowsScopePtr mUnk16A4;     // +0x16A4, destroyed at 0x802D7A84
    int mDebugDisp;                    // +0x16A8, debug label "DebugDisp"
    unsigned char mUnk16AC[0x4];       // +0x16AC, unknown
    int mUnk16B0;                      // +0x16B0, 0x802D8438
    // +0x16B4: tail padding or an unused member
};

#endif  // EM302KRAKEN_H
