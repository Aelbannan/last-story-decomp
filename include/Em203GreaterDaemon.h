#pragma once
#ifndef EM203GREATERDAEMON_H
#define EM203GREATERDAEMON_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/FadeCapture.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x19D0 (operator new before 0x805A59B4). Constructor 0x80287E7C, destructor 0x802883A4, vtable 0x807857E0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em203GreaterDaemon : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14E8;
    struct Unk14F4;
    struct Unk1500;
    struct Unk152C;
    struct Unk1530;
    struct Unk15EC;

    // sizeof 0x74.
    struct Unk1674 {
        atn::Vector3 mUnk00;    // +0x00
        atn::Matrix3x4 mUnk0C;  // +0x0C
        atn::Matrix3x4 mUnk3C;  // +0x3C
        int mUnk6C;             // +0x6C
        int mUnk70;             // +0x70
    };

    Em203GreaterDaemon(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em203GreaterDaemon();                        // slot 0  0x802883A4
    virtual bool Query();                                 // slot 1  0x802885EC
    virtual void LoopExecute();                           // slot 2  0x80288E38
    virtual void Draw();                                  // slot 3  0x80289974
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80289978
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80289C98
    virtual void InitDamageSphere();                      // slot 18 0x8028A024
    virtual void UpdateDamageSphere();                    // slot 19 0x8028A5D4
    virtual atn::Vector3 vfunc20();                       // slot 20 0x80291440
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x8028A97C
    virtual float GetConditionEffScale() const;           // slot 34 0x80293730
    virtual atn::Vector3 vfunc48();                       // slot 48 0x802936B4
    virtual void GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const;  // slot 49 0x80293368
    virtual atn::Vector3 GetMeteorCameraTargetOffset(float a) const;  // slot 50 0x8029350C
    virtual float GetMeteorCameraAddScale() const;        // slot 51 0x802936AC
    virtual atn::Vector3 GetKagenuiTargetPosition(const CharaTask* a) const;  // slot 52 0x8029358C
    virtual float GetKagenuiCameraAddScale() const;       // slot 53 0x802936A4
    virtual float GetKagenuiTargetRotate(const atn::Vector3& a) const;  // slot 54 0x80293694
    virtual bool vfunc55();                               // slot 55 0x80289F98

    CharaTask* mUnk14B0;               // +0x14B0, 0x80287EBC
    int mUnk14B4;                      // +0x14B4, 0x80287EC0
    int mUnk14B8;                      // +0x14B8, 0x80287EC4
    int mUnk14BC;                      // +0x14BC, 0x80287EC8
    int mUnk14C0;                      // +0x14C0, 0x80287ECC
    int mUnk14C4;                      // +0x14C4, 0x80287ED0
    int mUnk14C8;                      // +0x14C8, 0x80287ED4
    const db::Skill* mUnk14CC;         // +0x14CC, 0x80288C1C
    const db::Skill* mUnk14D0;         // +0x14D0, 0x80288C48
    const db::Skill* mUnk14D4;         // +0x14D4, 0x80288C74
    const db::Skill* mUnk14D8;         // +0x14D8, 0x80288CA0
    const db::Skill* mUnk14DC;         // +0x14DC, 0x80288CCC
    const db::Skill* mUnk14E0;         // +0x14E0, 0x80288CF8
    const db::Skill* mUnk14E4;         // +0x14E4, 0x80287ED8
    std::vector<Unk14E8*> mUnk14E8;    // +0x14E8, destroyed at 0x802885AC
    std::vector<Unk14F4*> mUnk14F4;    // +0x14F4, destroyed at 0x8028857C
    Unk1500* mUnk1500;                 // +0x1500, 0x80287EF4
    int mUnk1504;                      // +0x1504, 0x8028828C
    int mUnk1508;                      // +0x1508, 0x80288298
    unsigned int mUnk150C;             // +0x150C, 0x8028B0F4, bit flags
    float mUnk1510;                    // +0x1510, 0x80287EF8
    float mUnk1514;                    // +0x1514, 0x80287EFC
    float mUnk1518;                    // +0x1518, 0x80287F00
    atn::Vector3 mUnk151C;             // +0x151C, 0x80289124
    float mUnk1528;                    // +0x1528, 0x80289340
    Unk152C* mUnk152C;                 // +0x152C, 0x8028829C
    Unk1530* mUnk1530;                 // +0x1530, 0x802882A0
    float mUnk1534;                    // +0x1534, 0x8028FEAC
    float mUnk1538;                    // +0x1538, 0x8028E7A8
    int mUnk153C;                      // +0x153C, 0x80288F54
    int mUnk1540;                      // +0x1540, 0x8028E8E4
    int mUnk1544;                      // +0x1544, 0x80287F04
    int mUnk1548;                      // +0x1548, 0x80287F08
    int mUnk154C;                      // +0x154C, 0x80287F0C
    int mUnk1550;                      // +0x1550, 0x8028CC18
    int mUnk1554;                      // +0x1554, 0x8028CC24
    float mUnk1558;                    // +0x1558, 0x80287F10
    atn::EfpFile mUnk155C;             // +0x155C, constructed at 0x80287F14
    atn::EffFile mUnk1568;             // +0x1568, constructed at 0x80287F1C
    atn::EfpFile mUnk1574;             // +0x1574, constructed at 0x80287F24
    unsigned char mUnk1580[0x30];      // +0x1580, unknown; +0x1580: address passed to PlayEx__Q23atn13EffectManagerFPCQ23atn7E at 0x8028CD74
    EnemyTask* mUnk15B0;               // +0x15B0, 0x8028F3C4
    float mUnk15B4;                    // +0x15B4, 0x8028F3B8
    atn::EfpFile mUnk15B8;             // +0x15B8, constructed at 0x80287F2C
    atn::EfpFile mUnk15C4;             // +0x15C4, constructed at 0x80287F34
    CharaTask* mUnk15D0;               // +0x15D0, 0x8028FA38
    int mUnk15D4;                      // +0x15D4, 0x80287F38
    atn::EfpFile mUnk15D8;             // +0x15D8, constructed at 0x80287F40
    float mUnk15E4;                    // +0x15E4, 0x80287F50
    unsigned char mUnk15E8[0x4];       // +0x15E8, unknown
    std::vector<Unk15EC> mUnk15EC[5];  // +0x15EC, array built at 0x80287F68, element type unknown
    int mUnk1628;                      // +0x1628, 0x80287F6C
    int mUnk162C;                      // +0x162C, 0x80287F74
    CharaTask* mUnk1630;               // +0x1630, 0x802889C4
    atn::EfpFile mUnk1634;             // +0x1634, constructed at 0x80287F78
    int mUnk1640;                      // +0x1640, 0x80287F7C
    atn::FadeCaptureMember mUnk1644;   // +0x1644, constructed at 0x80287F84
    Unk1674 mUnk1674[6];               // +0x1674, indexed with stride 0x74, fills the space up to +0x192C
    atn::EffFile mUnk192C;             // +0x192C, constructed at 0x80287FD0
    atn::EffFile mUnk1938;             // +0x1938, constructed at 0x80287FD8
    atn::EffFile mUnk1944;             // +0x1944, constructed at 0x80287FE4
    atn::EffFile mUnk1950;             // +0x1950, constructed at 0x80287FEC
    atn::EffFile mUnk195C;             // +0x195C, constructed at 0x80287FF8
    atn::EffFile mUnk1968;             // +0x1968, constructed at 0x80288000
    int mUnk1974;                      // +0x1974, 0x8028800C
    atn::Vector3 mUnk1978;             // +0x1978, 0x8028FCD4
    atn::LH_Binary mUnk1984;           // +0x1984, constructed at 0x80288014
    atn::MindowsScopePtr mUnk198C;     // +0x198C, destroyed at 0x802883EC
    int mUnk1990;                      // +0x1990, 0x8028808C, possibly the folder returned by CreateFolder
    float mUnk1994;                    // +0x1994, 0x80288058
    float mUnk1998;                    // +0x1998, 0x802887AC
    float mUnk199C;                    // +0x199C, 0x80288060
    float mUnk19A0;                    // +0x19A0, 0x802887FC
    int mUnk19A4;                      // +0x19A4, 0x80288064
    int mUnk19A8;                      // +0x19A8, 0x80288068
    int mUnk19AC;                      // +0x19AC, 0x8028806C
    int mUnk19B0;                      // +0x19B0, 0x80288070
    int mUnk19B4;                      // +0x19B4, 0x802888C4
    int mUnk19B8;                      // +0x19B8, 0x802888EC
    int mUnk19BC;                      // +0x19BC, 0x80288074
    int mUnk19C0;                      // +0x19C0, 0x80288078
    int mUnk19C4;                      // +0x19C4, 0x8028807C
    int mUnk19C8;                      // +0x19C8, 0x80288080
    // +0x19CC: tail padding or an unused member
};

#endif  // EM203GREATERDAEMON_H
