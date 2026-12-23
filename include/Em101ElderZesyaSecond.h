#pragma once
#ifndef EM101ELDERZESYASECOND_H
#define EM101ELDERZESYASECOND_H

#include "EnemyTask.h"
#include "atn/ColliSphere.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15E8 (operator new before 0x805A6000). Constructor 0x8025A060, destructor 0x8025A4A4, vtable 0x807847E0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em101ElderZesyaSecond : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14C0;
    struct Unk14CC;

    Em101ElderZesyaSecond(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em101ElderZesyaSecond();                     // slot 0  0x8025A4A4
    virtual bool Query();                                 // slot 1  0x8025A67C
    virtual void LoopExecute();                           // slot 2  0x8025ACA0
    virtual void Draw();                                  // slot 3  0x8025B5D4
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8025B5D8
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8025B7DC
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x8025C92C

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x8025A098
    int mUnk14B8;                   // +0x14B8, 0x8025A184
    float mUnk14BC;                 // +0x14BC, 0x8025A168
    std::vector<Unk14C0> mUnk14C0;  // +0x14C0, destroyed at 0x8025A62C, element type unknown (stride 0x4)
    Unk14CC* mUnk14CC;              // +0x14CC, 0x8025A0BC
    CharaTask* mUnk14D0;            // +0x14D0, 0x8025A0C0
    int mUnk14D4;                   // +0x14D4, 0x8025A0C4
    int mUnk14D8;                   // +0x14D8, 0x8025A0C8
    int mUnk14DC;                   // +0x14DC, 0x8025A0CC
    int mUnk14E0;                   // +0x14E0, 0x8025A0D0
    atn::Vector3 mUnk14E4;          // +0x14E4, 0x8025C088
    atn::Vector3 mUnk14F0;          // +0x14F0, 0x8025C33C
    int mUnk14FC;                   // +0x14FC, 0x8025A43C
    int mUnk1500;                   // +0x1500, 0x8025A444
    int mUnk1504;                   // +0x1504, 0x8025A0D4
    atn::Vector3 mUnk1508;          // +0x1508, 0x8025C540
    float mUnk1514;                 // +0x1514, 0x8025C594
    atn::EfpFile mUnk1518;          // +0x1518, constructed at 0x8025A0D8
    atn::EfpFile mUnk1524;          // +0x1524, constructed at 0x8025A0E0
    atn::EfpFile mUnk1530;          // +0x1530, constructed at 0x8025A0E8
    atn::EfpFile mUnk153C;          // +0x153C, constructed at 0x8025A0F0
    atn::EfpFile mUnk1548;          // +0x1548, constructed at 0x8025A0F8
    int mUnk1554;                   // +0x1554, 0x8025A0FC
    int mUnk1558;                   // +0x1558, 0x8025AFF0
    atn::EfpFile mUnk155C;          // +0x155C, constructed at 0x8025A104
    atn::EfpFile mUnk1568;          // +0x1568, constructed at 0x8025A10C
    atn::EfpFile mUnk1574;          // +0x1574, constructed at 0x8025A114
    atn::ColliSphere mUnk1580;      // +0x1580, constructed at 0x8025A124
    int mUnk15CC;                   // +0x15CC, 0x8025A158
    int mUnk15D0;                   // +0x15D0, 0x8025A160
    int mUnk15D4;                   // +0x15D4, 0x8025A170
    int mUnk15D8;                   // +0x15D8, 0x8025A174
    int mUnk15DC;                   // +0x15DC, 0x8025A178
    atn::MindowsScopePtr mUnk15E0;  // +0x15E0, destroyed at 0x8025A4EC
    int mUnk15E4;                   // +0x15E4, 0x8025A180, possibly the folder returned by CreateFolder
};

#endif  // EM101ELDERZESYASECOND_H
