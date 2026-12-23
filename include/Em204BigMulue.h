#pragma once
#ifndef EM204BIGMULUE_H
#define EM204BIGMULUE_H

#include "SpecialEnemyBase.h"
#include "atn/ColliCapsule.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1AD0 (operator new before 0x805A5570). Constructor 0x802AC364, destructor 0x802B21FC, vtable 0x80785F0C.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em204BigMulue : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1558;
    struct Unk1A34;

    Em204BigMulue(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em204BigMulue();                             // slot 0  0x802B21FC
    virtual bool Query();                                 // slot 1  0x802AC590
    virtual void LoopExecute();                           // slot 2  0x802AD930
    virtual void Draw();                                  // slot 3  0x802ADE54
    virtual void UpdateCollision();                       // slot 6  0x802AE674
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x802B1F2C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802ADF34
    virtual void InitDamageSphere();                      // slot 18 0x802AE0B8
    virtual void UpdateDamageSphere();                    // slot 19 0x802AE558
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802AEAC4
    virtual float GetConditionEffScale() const;           // slot 34 0x802B21F4
    virtual bool GetWallSlashTarget(atn::Vector3& target) const;  // slot 42 0x802B12C4
    virtual boost::function<void(), std::allocator<void> > GetSpecialWallSlashFunc(CharaTask* chara);  // slot 43 0x802B12CC
    virtual void vfunc61();                               // slot 61 0x802AE070
    virtual void SetActionMode(int mode);                 // slot 62 0x802AEB08
    virtual void vfunc63();                               // slot 63 0x802AF264
    virtual void vfunc64();                               // slot 64 0x802AF7D8
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x802ADE58

    int mUnk14D4;                    // +0x14D4, 0x802AC3D0
    int mUnk14D8;                    // +0x14D8, 0x802AEB74
    int mUnk14DC;                    // +0x14DC, 0x802AC3DC
    int mUnk14E0;                    // +0x14E0, 0x802AC3E0
    int mUnk14E4;                    // +0x14E4, 0x802AC3E4
    bool mUnk14E8;                   // +0x14E8, 0x802AC3E8
    unsigned char mUnk14E9[0x13];    // +0x14E9, unknown
    float mAttackDistance;           // +0x14FC, debug label "AttackDistance"
    float mUnk1500;                  // +0x1500, 0x802AEB84
    float mUnk1504;                  // +0x1504, 0x802B0850
    float mUnk1508;                  // +0x1508, 0x802AEB8C
    int mUnk150C;                    // +0x150C, 0x802AC3F0
    int mWaitFrame;                  // +0x1510, debug label "WaitFrame"
    int mAttackChanceFrame;          // +0x1514, debug label "AttackChanceFrame"
    int mTumbleFrame;                // +0x1518, debug label "TumbleFrame"
    int mStaggerFrame;               // +0x151C, debug label "StaggerFrame"
    int mUnk1520;                    // +0x1520, 0x802AC404
    float mBaseMotionSpeed;          // +0x1524, debug label "BaseMotionSpeed"
    float mBaseMotionBlendSpeed;     // +0x1528, debug label "BaseMotionBlendSpeed"
    const db::Skill* mUnk152C;       // +0x152C, 0x802AC940
    const db::Skill* mUnk1530;       // +0x1530, 0x802AC96C
    const db::Skill* mUnk1534;       // +0x1534, 0x802AC998
    const db::Skill* mUnk1538;       // +0x1538, 0x802AC9C4
    const db::Skill* mUnk153C;       // +0x153C, 0x802AC9F0
    const db::Skill* mUnk1540;       // +0x1540, 0x802ACA1C
    const db::Skill* mUnk1544;       // +0x1544, 0x802ACA48
    int mUnk1548;                    // +0x1548, 0x802AC410
    float mUnk154C;                  // +0x154C, 0x802AC414
    float mUnk1550;                  // +0x1550, 0x802AC418
    int mUnk1554;                    // +0x1554, 0x802AC41C
    std::vector<Unk1558> mUnk1558;   // +0x1558, destroyed at 0x802B23B0, element type unknown (stride 0x1C)
    atn::ColliCapsule mUnk1564[14];  // +0x1564, array built at 0x802AC42C
    std::vector<Unk1A34> mUnk1A34;   // +0x1A34, destroyed at 0x802B2310, element type unknown (stride 0x20)
    bool mUnk1A40;                   // +0x1A40, 0x802AC444
    int mCollisionOnOff;             // +0x1A44, debug label "CollisionOnOff"
    atn::Vector3 mUnk1A48;           // +0x1A48, 0x802ADDA8
    atn::EfpFile mUnk1A54;           // +0x1A54, constructed at 0x802AC44C
    atn::EfpFile mUnk1A60;           // +0x1A60, constructed at 0x802AC454
    atn::EffFile mUnk1A6C;           // +0x1A6C, constructed at 0x802AC45C
    atn::EfpFile mUnk1A78;           // +0x1A78, constructed at 0x802AC464
    int mUnk1A84;                    // +0x1A84, 0x802AC47C
    int mUnk1A88;                    // +0x1A88, 0x802AC488
    int mUnk1A8C;                    // +0x1A8C, 0x802AC48C
    int mUnk1A90;                    // +0x1A90, 0x802AC490
    float mBodyPressOffset;          // +0x1A94, debug label "BodyPressOffset"
    atn::MindowsScopePtr mUnk1A98;   // +0x1A98, destroyed at 0x802B223C
    atn::MindowsFolder* mUnk1A9C;    // +0x1A9C, 0x802AC49C, debug folder
    int mDebugDisp;                  // +0x1AA0, debug label "DebugDisp"
    int mDebugLog;                   // +0x1AA4, debug label "DebugLog"
    atn::Vector3 mUnk1AA8;           // +0x1AA8, 0x802B07CC
    atn::Vector3 mWallSlashPos;      // +0x1AB4, debug label "WallSlashPos"
    unsigned char mUnk1AC0[0x4];     // +0x1AC0, unknown
    atn::Vector3 mCenterPos;         // +0x1AC4, debug label "CenterPos"
};

#endif  // EM204BIGMULUE_H
