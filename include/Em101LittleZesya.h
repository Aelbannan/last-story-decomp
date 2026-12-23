#pragma once
#ifndef EM101LITTLEZESYA_H
#define EM101LITTLEZESYA_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15D0 (operator new before 0x805A5DF8). Constructor 0x8025C998, destructor 0x8025CDE0, vtable 0x80784958.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em101LittleZesya : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14BC;
    struct Unk14C0;

    Em101LittleZesya(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em101LittleZesya();                    // slot 0  0x8025CDE0
    virtual bool Query();                           // slot 1  0x8025CEF8
    virtual void LoopExecute();                     // slot 2  0x8025D648
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x8025F7D0
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x8025F8C8

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x8025C9D0
    CharaTask* mUnk14B8;            // +0x14B8, 0x8025C9F8
    Unk14BC* mUnk14BC;              // +0x14BC, 0x8025C9FC
    Unk14C0* mUnk14C0;              // +0x14C0, 0x8025D1EC
    int mUnk14C4;                   // +0x14C4, 0x8025CA00
    int mUnk14C8;                   // +0x14C8, 0x8025CA04
    int mUnk14CC;                   // +0x14CC, 0x8025CA08
    int mUnk14D0;                   // +0x14D0, 0x8025CA0C
    unsigned char mUnk14D4[0x18];   // +0x14D4, unknown
    int mUnk14EC;                   // +0x14EC, 0x8025CA10
    int mUnk14F0;                   // +0x14F0, 0x8025CA14
    int mUnk14F4;                   // +0x14F4, 0x8025CA18
    int mUnk14F8;                   // +0x14F8, 0x8025CA1C
    atn::Vector3 mUnk14FC;          // +0x14FC, 0x8025D6E0
    atn::Vector3 mUnk1508;          // +0x1508, 0x8025D6F8
    int mUnk1514;                   // +0x1514, 0x8025CA20
    float mUnk1518;                 // +0x1518, 0x8025CFB4
    const db::Skill* mUnk151C;      // +0x151C, 0x8025CA24
    const db::Skill* mUnk1520;      // +0x1520, 0x8025CA28
    const db::Skill* mUnk1524;      // +0x1524, 0x8025D5C8
    const db::Skill* mUnk1528;      // +0x1528, 0x8025CA2C
    int mUnk152C;                   // +0x152C, 0x8025CA30
    EnemyTask* mUnk1530;            // +0x1530, 0x8025CA34; a subclass: its +0x16AC is used
    int mUnk1534;                   // +0x1534, 0x8025CA38
    int mUnk1538;                   // +0x1538, 0x8025CA3C
    int mUnk153C;                   // +0x153C, 0x8025DA04
    float mUnk1540;                 // +0x1540, 0x8025CA40
    unsigned char mUnk1544[0x4];    // +0x1544, unknown
    int mUnk1548;                   // +0x1548, 0x8025CA44
    atn::Vector3 mUnk154C;          // +0x154C, 0x8025E204
    float mUnk1558;                 // +0x1558, 0x8025CA54
    float mUnk155C;                 // +0x155C, 0x8025CA58
    float mUnk1560;                 // +0x1560, 0x8025CA5C
    float mUnk1564;                 // +0x1564, 0x8025CA60
    float mUnk1568;                 // +0x1568, 0x8025CA64
    atn::EfpFile mUnk156C;          // +0x156C, constructed at 0x8025CA68
    atn::EfpFile mUnk1578;          // +0x1578, constructed at 0x8025CA70
    atn::EfpFile mUnk1584;          // +0x1584, constructed at 0x8025CA78
    atn::Vector3 mUnk1590;          // +0x1590, 0x8025F5A0
    unsigned char mUnk159C[0xC];    // +0x159C, unknown
    int mUnk15A8;                   // +0x15A8, 0x8025FD58
    int mUnk15AC;                   // +0x15AC, 0x8025D7F8
    atn::Vector3 mUnk15B0;          // +0x15B0, 0x8025FD70
    int mUnk15BC;                   // +0x15BC, 0x8025D850
    int mWaitFrame;                 // +0x15C0, debug label "WaitFrame"
    float mAttackChanceFrame;       // +0x15C4, debug label "AttackChanceFrame"
    atn::MindowsScopePtr mUnk15C8;  // +0x15C8, destroyed at 0x8025CE28
    int mDebugDisp;                 // +0x15CC, debug label "DebugDisp"
};

#endif  // EM101LITTLEZESYA_H
