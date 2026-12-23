#pragma once
#ifndef LASTCOCOONIMAGO_H
#define LASTCOCOONIMAGO_H

#include "EnemyTask.h"
#include "atn/ColliCapsule.h"
#include "atn/ColliSphere.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/LH_Xsca.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// Winged form of the last cocoon. sizeof 0x1990 (operator new in 0x805A5378), constructor 0x80458270, primary vtable
// 0x8078F7F0. Numbers behind the offsets are the values set by the constructor.
class LastCocoonImago : public EnemyTask {
public:
    LastCocoonImago(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~LastCocoonImago();                                 // slot 0, 0x8045F9A0
    virtual bool Query();                                       // slot 1, 0x80458590
    virtual void LoopExecute();                                 // slot 2, 0x8045883C
    virtual void UpdateCollision();                             // slot 6, 0x8045B594
    virtual void ControlMotion();                               // slot 7, 0x8045B40C
    virtual void SetEnableExtraColli(int enable);               // slot 12, 0x8045D1EC
    virtual void Damaged(AttackInfo& info, int a);              // slot 13, 0x80459358
    virtual void DamagedSub(AttackInfo& info);                  // slot 14, 0x804596E8
    virtual void InitDamageSphere();                            // slot 18, 0x80459FD0
    virtual void UpdateDamageSphere();                          // slot 19, 0x8045A8F0
    virtual atn::Vector3 GetTargetPosition(int a) const;        // slot 23, 0x80459EBC
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30, 0x8045C83C
    virtual float GetConditionEffScale() const;                 // slot 34, 0x8045F998
    virtual bool HasWeakPoint(wchar_t* name) const;             // slot 44, 0x80459F24
    virtual bool EnableCharaInfo(atn::ColliBase* colli) const;  // slot 45, 0x80459FB8
    virtual atn::Vector3 vfunc48();                             // slot 48, 0x8045F914
    // slot 49, 0x8045F6E0
    virtual void GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const;
    virtual float GetMeteorCameraAddScale() const;              // slot 51, 0x8045F990
    virtual atn::Vector3 GetKagenuiTargetPosition(const CharaTask* a) const;  // slot 52, 0x8045F884
    virtual float GetKagenuiCameraAddScale() const;             // slot 53, 0x8045F90C
    virtual bool vfunc55();                                     // slot 55, 0x8045F6A0
    virtual void vfunc57();                                     // slot 57, 0x8045D224

private:
    atn::LH_Binary mParamFile;        // +0x14B0: a file of database/chara/special/
    int mUnk14B8;                     // +0x14B8: 0, state of the current action
    int mUnk14BC;                     // +0x14BC: 0, counter of the current action
    int mUnk14C0;                     // +0x14C0: 0
    int mUnk14C4;                     // +0x14C4: 0
    int mUnk14C8;                     // +0x14C8
    int mUnk14CC;                     // +0x14CC
    int mUnk14D0;                     // +0x14D0: 5
    atn::Vector3 mUnk14D4;            // +0x14D4
    atn::Vector3 mUnk14E0;            // +0x14E0
    int mUnk14EC;                     // +0x14EC
    atn::EfpFile mUnk14F0;            // +0x14F0: ef_sk023a.efp
    int mUnk14FC;                     // +0x14FC
    atn::ColliCapsule mCapsules[11];  // +0x1500
    int mUnk18C8;                     // +0x18C8: 1, index of the damage sphere that is the target (0x80459EBC)
    int mUnk18CC;                     // +0x18CC: 1
    int mUnk18D0;                     // +0x18D0: 0
    int mUnk18D4;                     // +0x18D4
    int mUnk18D8;                     // +0x18D8
    int mUnk18DC;                     // +0x18DC
    int mUnk18E0;                     // +0x18E0
    int mUnk18E4;                     // +0x18E4
    int mUnk18E8;                     // +0x18E8
    int mUnk18EC;                     // +0x18EC: 0
    int mUnk18F0;                     // +0x18F0: 0
    int mUnk18F4;                     // +0x18F4
    int mUnk18F8;                     // +0x18F8: 0
    atn::ColliSphere mUnk18FC;        // +0x18FC: the only collision that EnableCharaInfo refuses
    atn::Vector3 mUnk1948;            // +0x1948: 0
    float mUnk1954;                   // +0x1954: 30
    int mUnk1958;                     // +0x1958: 0
    int mUnk195C;                     // +0x195C: 0
    int mUnk1960;                     // +0x1960: 0
    atn::LH_Xsca mCamera;             // +0x1964: camera/battle/cm000_em206_00.xsca
    atn::EfpFile mUnk196C;            // +0x196C: ef_uc030.efp
    int mUnk1978;                     // +0x1978: 0
    unsigned char mUnk197C;           // +0x197C: 0
    atn::MindowsScopePtr mMindows;    // +0x1980
    int mDebugDisp;                   // +0x1984: 0
    float mUnk1988;                   // +0x1988: 40
};

#endif  // LASTCOCOONIMAGO_H
