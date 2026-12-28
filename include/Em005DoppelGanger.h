#pragma once
#ifndef EM005DOPPELGANGER_H
#define EM005DOPPELGANGER_H

#include "EnemyTask.h"
#include "GameScene.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

class CopyRobotTask;

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1558 (operator new before 0x805A5A50). Constructor 0x80250A24, destructor 0x80250D90, vtable 0x807843B8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em005DoppelGanger : public EnemyTask {
public:
    Em005DoppelGanger(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em005DoppelGanger();                   // slot 0  0x80250D90
    virtual bool Query();                           // slot 1  0x80250ECC
    virtual void LoopExecute();                     // slot 2  0x80251344
    virtual void Draw();                            // slot 3  0x80252A84
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x80252A90
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x80252C40
    virtual void SetDead();                         // slot 15 0x80252E48
    virtual void UpdateDamageSphere();              // slot 19 0x802529CC
    virtual void vfunc58();                         // slot 58 0x80253684

    // These four are inlined in LoopExecute, the names are descriptive.
    void ControlAttackSetup();
    void ControlThrow();
    void PlayTargetOutEfp();
    void UpdateHate();
    void fn_80252E6C();
    void fn_802531F4();
    int GetUnk14BC() const { return mUnk14BC; }  // inlined in 0x80251344: two compares that are not joined
    void fn_80253884();
    void fn_80253C9C();
    void SetMindows();  // removed by the linker, see the source

    // Inlined at every use; the names are descriptive.
    void ResetAction(int action);
    void ChangeAction(int action);
    void StartMotion(int motionNo, int a, float speed);
    void ChangeState(int state);
    void PlayTargetEfp();  // inlined in 0x80252E6C
    void ControlMove();

    int mUnk14B0;                   // +0x14B0, 0x80250A5C
    int mUnk14B4;                   // +0x14B4, 0x80250A60
    int mUnk14B8;                   // +0x14B8, 0x80250A64
    int mUnk14BC;                   // +0x14BC, 0 in the mirror, 1 it comes out, 2 outside, 3 dead (0x80251B30)
    int mUnk14C0;                   // +0x14C0, frames until the next action (0x80252E98)
    int mUnk14C4;                   // +0x14C4, 0x80250A70
    atn::EfpFile mUnk14C8;          // +0x14C8, constructed at 0x80250A74
    atn::EfpFile mUnk14D4;          // +0x14D4, constructed at 0x80250A7C
    atn::EfpFile mUnk14E0;          // +0x14E0, constructed at 0x80250A84
    atn::EfpFile mUnk14EC;          // +0x14EC, constructed at 0x80250A8C
    int mDstCopyRobotId;            // +0x14F8, "DstCopyRobotId" (0x80251194)
    CopyRobotTask* mUnk14FC;        // +0x14FC, 0x802511A8
    int mSrcCopyCharaId;            // +0x1500, "SrcCopyCharaId" (0x8025114C)
    CharaTask* mUnk1504;            // +0x1504, 0x80250AA4
    atn::LH_Binary mUnk1508;        // +0x1508, constructed at 0x80250AA8
    int mUnk1510;                   // +0x1510, 0x80250AF0
    int mUnk1514;                   // +0x1514, 0x80250AF4
    int mUnk1518;                   // +0x1518, 0x80250AF8
    int mUnk151C;                   // +0x151C, 0x80250ADC
    int mUnk1520;                   // +0x1520, 0x80250AFC
    int mUnk1524;                   // +0x1524, 0x80250AE4
    const gs::WarpPoint* mJumpPoint;  // +0x1528, "JumpPoint" (0x802510AC)
    const gs::WarpPoint* mWarpPoint;  // +0x152C, "WarpPoint" (0x80251120)
    atn::Vector3 mUnk1530;          // +0x1530, center of the area on the mirror, also the key of its effect
    float mUnk153C;                 // +0x153C, radius of that area
    int mUnk1540;                   // +0x1540, frames that the area stays (0x80251868)
    int mUnk1544;                   // +0x1544, frames that the copy robot was in the area (0x8025156C)
    int mUnk1548;                   // +0x1548, 0x80250B10
    int mUnk154C;                   // +0x154C, 0x80250B14
    atn::MindowsScopePtr mUnk1550;  // +0x1550, destroyed at 0x80250DFC
    int mDebugDisp;                 // +0x1554, debug label "DebugDisp", only cleared (0x80250B1C)
};

#endif  // EM005DOPPELGANGER_H
