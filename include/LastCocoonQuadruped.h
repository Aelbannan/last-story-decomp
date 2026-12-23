#pragma once
#ifndef LASTCOCOONQUADRUPED_H
#define LASTCOCOONQUADRUPED_H

#include "EnemyTask.h"
#include "atn/ColliCapsule.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// Four-legged form of the last cocoon. sizeof 0x18F8 (operator new in 0x805A5378), constructor 0x8045FAB0, primary vtable
// 0x8078F980. Numbers behind the offsets are the values set by the constructor.
class LastCocoonQuadruped : public EnemyTask {
public:
    LastCocoonQuadruped(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~LastCocoonQuadruped();                       // slot 0, 0x80468D48
    virtual bool Query();                                 // slot 1, 0x8045FE70
    virtual void LoopExecute();                           // slot 2, 0x80460458
    virtual void Draw();                                  // slot 3, 0x80460A90
    virtual void UpdateCollision();                       // slot 6, 0x80461520
    virtual void ControlMotion();                         // slot 7, 0x804628B4
    virtual void Damaged(AttackInfo& info, int a);        // slot 13, 0x80460A94
    virtual void DamagedSub(AttackInfo& info);            // slot 14, 0x80460B48
    virtual void InitDamageSphere();                      // slot 18, 0x80460F18
    virtual void UpdateDamageSphere();                    // slot 19, 0x80461398
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23, 0x80460EF0
    virtual float GetConditionEffScale() const;           // slot 34, 0x80468D40
    virtual bool vfunc55();                               // slot 55, 0x80468D18

private:
    atn::LH_Binary mParamFile;       // +0x14B0: a file of database/chara/special/
    int mUnk14B8;                    // +0x14B8: 0, state of the current action
    int mUnk14BC;                    // +0x14BC: 0, counter of the current action
    int mUnk14C0;                    // +0x14C0: 0
    int mUnk14C4;                    // +0x14C4: 0
    int mUnk14C8;                    // +0x14C8: 0
    int mUnk14CC;                    // +0x14CC: 0
    int mUnk14D0;                    // +0x14D0
    atn::Vector3 mUnk14D4;           // +0x14D4: 0
    atn::Vector3 mUnk14E0;           // +0x14E0: 0
    int mUnk14EC;                    // +0x14EC: 0
    int mUnk14F0;                    // +0x14F0
    int mUnk14F4;                    // +0x14F4
    atn::Vector3 mUnk14F8;           // +0x14F8
    int mUnk1504;                    // +0x1504: 0, start of one object with the constructor 0x8045FE2C
    float mUnk1508;                  // +0x1508: 0
    atn::Vector3 mUnk150C;           // +0x150C
    atn::Vector3 mUnk1518;           // +0x1518
    int mUnk1524[3];                 // +0x1524: vector of unknown elements, like the next three (0x80468D48)
    int mUnk1530[3];                 // +0x1530
    int mUnk153C[3];                 // +0x153C
    int mUnk1548[3];                 // +0x1548: end of the object
    int mUnk1554;                    // +0x1554: 0
    int mUnk1558;                    // +0x1558: 1
    atn::Vector3 mUnk155C;           // +0x155C
    atn::Vector3 mUnk1568;           // +0x1568
    int mUnk1574;                    // +0x1574: 0
    atn::Matrix3x4 mUnk1578;         // +0x1578
    int mUnk15A8;                    // +0x15A8: 0
    int mUnk15AC;                    // +0x15AC
    atn::Vector3 mUnk15B0;           // +0x15B0: 0
    atn::Vector3 mUnk15BC;           // +0x15BC: 0
    int mUnk15C8;                    // +0x15C8: 0
    atn::Vector3 mUnk15CC;           // +0x15CC: 0
    atn::ColliCapsule mCapsules[5];  // +0x15D8
    atn::EfpFile mUnk1790;           // +0x1790: ef_bs042a.efp
    atn::EfpFile mUnk179C;           // +0x179C: ef_bs043a.efp
    atn::ColliCapsule mUnk17A8;      // +0x17A8
    int mUnk1800;                    // +0x1800: 0
    atn::Vector3 mUnk1804;           // +0x1804
    atn::Vector3 mUnk1810;           // +0x1810
    int mUnk181C;                    // +0x181C
    int mUnk1820;                    // +0x1820
    atn::EffFile mUnk1824;           // +0x1824: ef_sk043c_01.eff
    atn::EfpFile mUnk1830;           // +0x1830: ef_sk043a.efp
    atn::EffFile mUnk183C;           // +0x183C: ef_sk043g_01.eff
    atn::EffFile mUnk1848;           // +0x1848: ef_sk043g_02.eff
    int mUnk1854;                    // +0x1854
    atn::Matrix3x4 mUnk1858[3];      // +0x1858
    int mUnk18E8;                    // +0x18E8
    int mUnk18EC;                    // +0x18EC: 0
    atn::MindowsScopePtr mMindows;   // +0x18F0
    int mDebugDisp;                  // +0x18F4: 0
};

#endif  // LASTCOCOONQUADRUPED_H
