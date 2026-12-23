#pragma once
#ifndef EM209SMALLGOLEM_H
#define EM209SMALLGOLEM_H

#include "EnemyTask.h"
#include "atn/Color.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1558 (operator new before 0x805A5EC8). Constructor 0x802CCFD8, destructor 0x802CD2E4, vtable 0x80786B18.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em209SmallGolem : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk154C;

    Em209SmallGolem(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em209SmallGolem();                           // slot 0  0x802CD2E4
    virtual bool Query();                                 // slot 1  0x802CD3BC
    virtual void LoopExecute();                           // slot 2  0x802CD73C
    virtual void Draw();                                  // slot 3  0x802CE42C
    virtual int CalcMatrixStackCallbackSub(atn::Matrix3x4* matrix,
                                           const atn::NodeChunk& node, const atn::ModelNodeCallbackContext& context);  // slot 5  0x802CFE78
    virtual void UpdateCollision();                       // slot 6  0x802CEF60
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802CE430
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802CE504
    virtual void InitDamageSphere();                      // slot 18 0x802CE8EC
    virtual void UpdateDamageSphere();                    // slot 19 0x802CED80
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x802CEDFC
    virtual void StartAppearEnd(int a, float b);          // slot 31 0x802CEF0C
    virtual void PlayModelEfp();                          // slot 36 0x802CE638
    virtual void StopModelEfp(unsigned int a);            // slot 37 0x802CE808
    virtual void vfunc57();                               // slot 57 0x802CF9AC

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x802CD014
    CharaTask* mUnk14B8;            // +0x14B8, 0x802CD01C
    int mUnk14BC;                   // +0x14BC, 0x802CD024
    int mUnk14C0;                   // +0x14C0, 0x802CD028
    int mUnk14C4;                   // +0x14C4, 0x802CD02C
    int mUnk14C8;                   // +0x14C8, 0x802CD030
    atn::Vector3 mUnk14CC;          // +0x14CC, constructed at 0x802CD034
    atn::Vector3 mUnk14D8;          // +0x14D8, constructed at 0x802CD03C
    atn::Vector3 mUnk14E4;          // +0x14E4, constructed at 0x802CD044
    atn::Vector3 mUnk14F0;          // +0x14F0, constructed at 0x802CD04C
    atn::Color mStoneColor;         // +0x14FC, debug label "StoneColor"
    int mUnk150C;                   // +0x150C, 0x802CD078
    int mUnk1510;                   // +0x1510, 0x802CD080
    int mUnk1514;                   // +0x1514, 0x802CD084
    float mUnk1518;                 // +0x1518, 0x802CD088
    float mUnk151C;                 // +0x151C, 0x802CD08C
    int mUnk1520;                   // +0x1520, 0x802CD090
    int mUnk1524;                   // +0x1524, 0x802CD094
    atn::EfpFile mUnk1528;          // +0x1528, constructed at 0x802CD098
    atn::EfpFile mUnk1534;          // +0x1534, constructed at 0x802CD0A0
    int mUnk1540;                   // +0x1540, 0x802CD0A4
    int mUnk1544;                   // +0x1544, 0x802CD0AC
    unsigned char mUnk1548;         // +0x1548, 0x802CD0B0
    bool mUnk1549;                  // +0x1549, 0x802CD0B4
    Unk154C* mUnk154C;              // +0x154C, 0x802CD0B8
    atn::MindowsScopePtr mUnk1550;  // +0x1550, constructed at 0x802CD0BC
    int mDebugDisp;                 // +0x1554, debug label "DebugDisp"
};

#endif  // EM209SMALLGOLEM_H
