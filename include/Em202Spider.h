#pragma once
#ifndef EM202SPIDER_H
#define EM202SPIDER_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/SoundHandle.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15B0 (operator new before 0x805A54A0). Constructor 0x8027C990, destructor 0x8027CD9C, vtable 0x80785500.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em202Spider : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14C0;
    struct Unk14CC;

    Em202Spider(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em202Spider();                         // slot 0  0x8027CD9C
    virtual bool Query();                           // slot 1  0x8027CF28
    virtual void LoopExecute();                     // slot 2  0x8027D838
    virtual void Draw();                            // slot 3  0x8027E19C
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x8027E410
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x8027E678
    virtual void UpdateDamageSphere();              // slot 19 0x8027E8EC
    virtual void StartGuarded(int a);               // slot 29 0x8027EA84
    virtual void vfunc57();                         // slot 57 0x80280EF8

    atn::LH_Binary mUnk14B0;         // +0x14B0, constructed at 0x8027C9C8
    int mUnk14B8;                    // +0x14B8, 0x8027CB08
    int mUnk14BC;                    // +0x14BC, 0x8027CB0C
    std::vector<Unk14C0*> mUnk14C0;  // +0x14C0, destroyed at 0x8027CED8
    std::vector<Unk14CC*> mUnk14CC;  // +0x14CC, destroyed at 0x8027CEA8
    int mUnk14D8;                    // +0x14D8, 0x8027CA08
    float mUnk14DC;                  // +0x14DC, 0x8027CA0C
    float mUnk14E0;                  // +0x14E0, 0x8027D7F0
    int mUnk14E4;                    // +0x14E4, 0x8027CA10
    int mUnk14E8;                    // +0x14E8, 0x8027CA14
    CharaTask* mUnk14EC;             // +0x14EC, 0x8027CA18
    int mUnk14F0;                    // +0x14F0, 0x8027CA1C
    int mUnk14F4;                    // +0x14F4, 0x8027CAFC
    int mUnk14F8;                    // +0x14F8, 0x8027CB00
    int mUnk14FC;                    // +0x14FC, 0x8027CA20
    int mUnk1500;                    // +0x1500, 0x8027CA24
    int mUnk1504;                    // +0x1504, 0x8027CA28
    const db::Skill* mUnk1508;       // +0x1508, 0x8027CA2C
    const db::Skill* mUnk150C;       // +0x150C, 0x8027CA30
    const db::Skill* mUnk1510;       // +0x1510, 0x8027CA34
    const db::Skill* mUnk1514;       // +0x1514, 0x8027CA38
    const db::Skill* mUnk1518;       // +0x1518, 0x8027CA3C
    int mUnk151C;                    // +0x151C, 0x8027CA40
    int mUnk1520;                    // +0x1520, 0x8027CA44
    int mUnk1524;                    // +0x1524, 0x8027CA48
    int mUnk1528;                    // +0x1528, 0x8027CA4C
    int mUnk152C;                    // +0x152C, 0x8027CA50
    int mUnk1530;                    // +0x1530, 0x8027FAEC
    int mUnk1534;                    // +0x1534, 0x8027CA54
    int mUnk1538;                    // +0x1538, 0x8027CA58
    float mUnk153C;                  // +0x153C, 0x8027CA5C
    CharaTask* mUnk1540;             // +0x1540, 0x80282948
    int mUnk1544;                    // +0x1544, 0x8027CA60
    int mUnk1548;                    // +0x1548, 0x8027CA64
    int mUnk154C;                    // +0x154C, 0x8027CA68
    atn::EfpFile mUnk1550;           // +0x1550, constructed at 0x8027CA6C
    atn::EffFile mUnk155C;           // +0x155C, constructed at 0x8027CA74
    atn::EfpFile mUnk1568;           // +0x1568, constructed at 0x8027CA7C
    atn::EfpFile mUnk1574;           // +0x1574, constructed at 0x8027CA84
    atn::EfpFile mUnk1580;           // +0x1580, constructed at 0x8027CA8C
    atn::EfpFile mUnk158C;           // +0x158C, constructed at 0x8027CA94
    float mUnk1598;                  // +0x1598, 0x8027CAA0
    float mUnk159C;                  // +0x159C, 0x8027CAA4
    float mUnk15A0;                  // +0x15A0, 0x8027CAA8
    float mUnk15A4;                  // +0x15A4, 0x8027CAAC
    atn::SoundHandle mUnk15A8;       // +0x15A8, constructed at 0x8027CAB0
    // +0x15AC: tail padding or an unused member
};

#endif  // EM202SPIDER_H
