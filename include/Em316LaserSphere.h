#pragma once
#ifndef EM316LASERSPHERE_H
#define EM316LASERSPHERE_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/ModelBase.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1CA0 (operator new before 0x805A5CC0). Constructor 0x803161F8, destructor 0x8031AF88, vtable 0x80788760.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em316LaserSphere : public EnemyTask {
public:
    Em316LaserSphere(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em316LaserSphere();                          // slot 0  0x8031AF88
    virtual bool Query();                                 // slot 1  0x803165EC
    virtual void LoopExecute();                           // slot 2  0x80316A68
    virtual void Draw();                                  // slot 3  0x80317040
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80317110
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80317188
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x80317360
    virtual bool vfunc55();                               // slot 55 0x8031ACAC
    virtual void vfunc57();                               // slot 57 0x80319090

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x80316234
    CharaTask* mUnk14B8;            // +0x14B8, 0x8031624C
    int mUnk14BC;                   // +0x14BC, 0x80316258
    CharaTask* mUnk14C0;            // +0x14C0, 0x8031625C
    int mUnk14C4;                   // +0x14C4, 0x80316260
    int mUnk14C8;                   // +0x14C8, 0x80316264
    int mUnk14CC;                   // +0x14CC, 0x80316268
    int mUnk14D0;                   // +0x14D0, 0x8031626C
    int mUnk14D4;                   // +0x14D4, 0x80316270
    atn::Vector3 mUnk14D8;          // +0x14D8, constructed at 0x80316274
    atn::Vector3 mUnk14E4;          // +0x14E4, constructed at 0x80316288
    float mAppearMoveRate;          // +0x14F0, debug label "AppearMoveRate"
    atn::Vector3 mUnk14F4;          // +0x14F4, constructed at 0x803162A4
    float mUnk1500;                 // +0x1500, 0x803162B0
    atn::Vector3 mUnk1504;          // +0x1504, constructed at 0x803162B4
    atn::Vector3 mUnk1510;          // +0x1510, constructed at 0x803162BC
    float mUnk151C;                 // +0x151C, 0x803172E8
    int mUnk1520;                   // +0x1520, 0x803162C0
    int mUnk1524;                   // +0x1524, 0x803162C8
    atn::Vector3 mUnk1528;          // +0x1528, constructed at 0x803162CC
    float mUnk1534;                 // +0x1534, 0x80319AC8
    float mUnk1538;                 // +0x1538, 0x8031AB38
    int mUnk153C;                   // +0x153C, 0x803162D8
    atn::Vector3 mUnk1540;          // +0x1540, constructed at 0x803162E4
    float mUnk154C;                 // +0x154C, 0x8031A61C
    atn::EfpFile mUnk1550;          // +0x1550, constructed at 0x803162EC
    atn::Vector3 mUnk155C;          // +0x155C, constructed at 0x80316300
    atn::Vector3 mUnk1568;          // +0x1568, constructed at 0x80316314
    int mUnk1574;                   // +0x1574, 0x8031631C
    int mUnk1578;                   // +0x1578, 0x80316324
    const db::Skill* mUnk157C;      // +0x157C, 0x803168B0
    const db::Skill* mUnk1580;      // +0x1580, 0x803168DC
    atn::EffFile mUnk1584;          // +0x1584, constructed at 0x80316328
    atn::EfpFile mUnk1590;          // +0x1590, constructed at 0x80316330
    atn::EffFile mUnk159C;          // +0x159C, constructed at 0x80316338
    atn::EffFile mUnk15A8;          // +0x15A8, constructed at 0x80316340
    CharaTask* mUnk15B4;            // +0x15B4, 0x80316344
    atn::Matrix3x4 mUnk15B8;        // +0x15B8, constructed at 0x8031634C
    atn::Matrix3x4 mUnk15E8;        // +0x15E8, constructed at 0x80316354
    atn::Matrix3x4 mUnk1618;        // +0x1618, constructed at 0x8031635C
    atn::ModelBase mUnk1648[3];     // +0x1648, constructed at 0x8031637C with 9 as the attributes (0x803165E4)
    int mLaserWait;                 // +0x1C84, debug label "LaserWait"
    int mMoveWait;                  // +0x1C88, debug label "MoveWait"
    atn::MindowsScopePtr mUnk1C8C;  // +0x1C8C, constructed at 0x80316390
    int mDebugDisp;                 // +0x1C90, debug label "DebugDisp"
    int mDebugLog;                  // +0x1C94, debug label "DebugLog"
    int mUnk1C98;                   // +0x1C98, 0x803163B0
    int mUnk1C9C;                   // +0x1C9C, 0x803163B4
};

#endif  // EM316LASERSPHERE_H
