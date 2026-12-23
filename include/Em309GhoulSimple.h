#pragma once
#ifndef EM309GHOULSIMPLE_H
#define EM309GHOULSIMPLE_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1658 (operator new before 0x805A5744). Constructor 0x80305C74, destructor 0x8030A07C, vtable 0x80787DF0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em309GhoulSimple : public SpecialEnemyBase {
public:
    // sizeof 0x08.
    struct Unk1578 {
        Unk1578() : mUnk00(0), mUnk04(0) {}

        int mUnk00;  // +0x00, argument of CharaManager<EnemyTask>::FindByField58
        int mUnk04;  // +0x04
    };

    Em309GhoulSimple(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em309GhoulSimple();                          // slot 0  0x8030A07C
    virtual bool Query();                                 // slot 1  0x80305EDC
    virtual void LoopExecute();                           // slot 2  0x8030646C
    virtual void Draw();                                  // slot 3  0x803066F0
    virtual void UpdateCollision();                       // slot 6  0x80308D14
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x80309E6C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x803067E0
    virtual void InitDamageSphere();                      // slot 18 0x80308E6C
    virtual void UpdateDamageSphere();                    // slot 19 0x80309698
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x80309704
    virtual float GetConditionEffScale() const;           // slot 34 0x8030A074
    virtual bool GetWallSlashTarget(atn::Vector3& target) const;  // slot 42 0x803097AC
    virtual boost::function<void(), std::allocator<void> > GetSpecialWallSlashFunc(CharaTask* chara);  // slot 43 0x803098D0
    virtual void vfunc61();                               // slot 61 0x80306AF8
    virtual void SetActionMode(int mode);                 // slot 62 0x80306B40
    virtual void vfunc63();                               // slot 63 0x80306EB0
    virtual void vfunc64();                               // slot 64 0x803073C4
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x803066F4

    CharaTask* mUnk14D4;                      // +0x14D4, 0x80306BD0
    atn::Vector3 mUnk14D8;                    // +0x14D8, 0x80306C88
    float mAttackDistance;                    // +0x14E4, debug label "AttackDistance"
    int mSkillID;                             // +0x14E8, debug label "SkillID"
    int mChargeTime;                          // +0x14EC, debug label "ChargeTime"
    int mCoolTime;                            // +0x14F0, debug label "CoolTime"
    int mUnk14F4;                             // +0x14F4, 0x80305CD4
    int mUnk14F8;                             // +0x14F8, 0x80305CD8
    int mUnk14FC;                             // +0x14FC, 0x80305CDC
    int mUnk1500;                             // +0x1500, 0x80305CE0
    int mUnk1504;                             // +0x1504, 0x80305CE4
    int mUnk1508;                             // +0x1508, 0x80305CE8
    int mUnk150C;                             // +0x150C, 0x80305CEC
    int mUnk1510;                             // +0x1510, 0x80305CF0
    int mUnk1514;                             // +0x1514, 0x80305CF4
    int mUnk1518;                             // +0x1518, 0x80305CF8
    int mUnk151C;                             // +0x151C, 0x80305CFC
    int mUnk1520;                             // +0x1520, 0x80305D00
    int mUnk1524;                             // +0x1524, 0x80305D04
    int mWaitFrame;                           // +0x1528, debug label "WaitFrame"
    atn::EfpFile mUnk152C;                    // +0x152C, constructed at 0x80305D0C
    int mSometimeAttackLong;                  // +0x1538, debug label "SometimeAttackLong"
    float mUnk153C;                           // +0x153C, 0x80305D30
    atn::Vector3 mUnk1540;                    // +0x1540, 0x80306DD4
    float mUnk154C;                           // +0x154C, 0x80305D40
    float mUnk1550;                           // +0x1550, 0x80305D44
    float mUnk1554;                           // +0x1554, 0x80305D48
    int mUnk1558;                             // +0x1558, 0x80305D4C
    int mUnk155C;                             // +0x155C, 0x80305D50
    int mUnk1560;                             // +0x1560, 0x80305D54
    int mUnk1564;                             // +0x1564, 0x80305D58
    int mUnk1568;                             // +0x1568, 0x80305D5C
    int mUnk156C;                             // +0x156C, 0x80305D60
    int mUnk1570;                             // +0x1570, 0x80305D64
    atn::static_vector<Unk1578, 8> mUnk1574;  // +0x1574, count and items, 0x80305D68
    float mUnk15B8;                           // +0x15B8, 0x80305DA4
    char mUnk15BC[128];                       // +0x15BC, text buffer for effect names, up to the next known member
    atn::EfpFile mUnk163C;                    // +0x163C, constructed at 0x80305DB0
    int mUnk1648;                             // +0x1648, 0x80305DB4
    int mUnk164C;                             // +0x164C, 0x80305DC4
    atn::MindowsScopePtr mUnk1650;            // +0x1650, destroyed at 0x8030A0C4
    int mUnk1654;                             // +0x1654, 0x80305DCC, possibly the folder returned by CreateFolder
};

#endif  // EM309GHOULSIMPLE_H
