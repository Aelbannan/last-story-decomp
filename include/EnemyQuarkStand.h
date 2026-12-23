#pragma once
#ifndef ENEMYQUARKSTAND_H
#define ENEMYQUARKSTAND_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/LH_Xsca.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x1CF0 (operator new before 0x805A5F30). Constructor 0x80345384, destructor 0x80354398, vtable 0x80789550.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyQuarkStand : public EnemyTask {
public:
    // sizeof 0x60, constructor 0x8034585C.
    struct Unk14C8 {
        Unk14C8();

        int mUnk00;                 // +0x00
        int mUnk04;                 // +0x04
        int mUnk08;                 // +0x08, not initialised
        int mUnk0C[8];              // +0x0C
        int mUnk2C;                 // +0x2C, not initialised
        int mUnk30;                 // +0x30
        int mUnk34;                 // +0x34
        int mUnk38;                 // +0x38
        float mUnk3C;               // +0x3C
        int mUnk40;                 // +0x40
        float mUnk44;               // +0x44
        int mUnk48[6];              // +0x48
    };

    // sizeof 0x10.
    struct Unk1820 {
        float mUnk00;               // +0x00
        atn::Vector3 mUnk04;        // +0x04, passed to BattleTask::Explode at 0x80352588
    };

    // sizeof 0x14.
    struct Unk1A2C {
        atn::Vector3 mUnk00;  // +0x00
        float mUnk0C;         // +0x0C
        unsigned char mUnk10;  // +0x10
        unsigned char mUnk11;  // +0x11
    };

    EnemyQuarkStand(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyQuarkStand();                           // slot 0  0x80354398
    virtual bool Query();                                 // slot 1  0x80345BA8
    virtual void LoopExecute();                           // slot 2  0x80346384
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80346990
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80346A34
    virtual void InitDamageSphere();                      // slot 18 0x80347218
    virtual void UpdateDamageSphere();                    // slot 19 0x803482DC
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x80348550
    virtual bool IsAttackingFrame() const;                // slot 28 0x80353DE8
    virtual void PlayModelEfp();                          // slot 36 0x80353F50
    virtual void StopModelEfp(unsigned int a);            // slot 37 0x803540BC
    virtual bool GetWallSlashTarget(atn::Vector3& target) const;  // slot 42 0x80352EC8
    virtual boost::function<void(), std::allocator<void> > GetSpecialWallSlashFunc(CharaTask* chara);  // slot 43 0x80352F88
    virtual atn::Vector3 GetMeteorCameraTargetOffset(float a) const;  // slot 50 0x80354194
    virtual float GetMeteorCameraAddScale() const;        // slot 51 0x80354390
    virtual atn::Vector3 GetKagenuiTargetPosition(const CharaTask* a) const;  // slot 52 0x80354270
    virtual float GetKagenuiCameraAddScale() const;       // slot 53 0x80354388
    virtual float GetKagenuiTargetRotate(const atn::Vector3& a) const;  // slot 54 0x80354378

    CharaTask* mUnk14B0;                       // +0x14B0, 0x803453BC
    int mUnk14B4;                              // +0x14B4, 0x803453C0
    int mUnk14B8;                              // +0x14B8, 0x803453C4
    int mUnk14BC;                              // +0x14BC, 0x803453C8
    int mUnk14C0;                              // +0x14C0, 0x803453CC
    CharaTask* mUnk14C4;                       // +0x14C4, 0x803453D0
    Unk14C8 mUnk14C8;                          // +0x14C8, constructed at 0x803453D4
    const db::Skill* mUnk1528;                 // +0x1528, 0x803462B4
    const db::Skill* mUnk152C;                 // +0x152C, 0x8034612C
    const db::Skill* mUnk1530;                 // +0x1530, 0x80346158
    const db::Skill* mUnk1534;                 // +0x1534, 0x80346184
    const db::Skill* mUnk1538;                 // +0x1538, 0x80346198
    const db::Skill* mUnk153C;                 // +0x153C, 0x803453E0
    const db::Skill* mUnk1540;                 // +0x1540, 0x803461F0
    const db::Skill* mUnk1544;                 // +0x1544, 0x8034621C
    const db::Skill* mUnk1548;                 // +0x1548, 0x80346230
    const db::Skill* mUnk154C;                 // +0x154C, 0x8034625C
    const db::Skill* mUnk1550;                 // +0x1550, 0x803453F0
    const db::Skill* mUnk1554[2];              // +0x1554, indexed at 0x80346318; length up to the next known member
    const db::Skill* mUnk155C;                 // +0x155C, 0x803462E0
    std::vector<int> mUnk1560[9];              // +0x1560, array built at 0x803453FC, 4-byte elements
    int mUnk15CC;                              // +0x15CC, 0x80345400
    int mUnk15D0;                              // +0x15D0, 0x80345408
    int mUnk15D4;                              // +0x15D4, 0x8034540C
    int mUnk15D8;                              // +0x15D8, 0x80345410
    atn::Vector3 mUnk15DC;                     // +0x15DC, 0x8034B1B0
    atn::Vector3 mUnk15E8;                     // +0x15E8, 0x8034B39C
    atn::Vector3 mUnk15F4;                     // +0x15F4, 0x8034B3A4
    atn::Vector3 mUnk1600;                     // +0x1600, 0x8034B3D4
    atn::Vector3 mUnk160C;                     // +0x160C, constructed at 0x8034541C
    atn::EfpFile mUnk1618;                     // +0x1618, constructed at 0x80345424
    atn::EfpFile mUnk1624;                     // +0x1624, constructed at 0x8034542C
    atn::EfpFile mUnk1630;                     // +0x1630, constructed at 0x80345434
    atn::EfpFile mUnk163C;                     // +0x163C, constructed at 0x8034543C
    atn::EffFile mUnk1648;                     // +0x1648, constructed at 0x80345444
    atn::Vector3 mUnk1654;                     // +0x1654, constructed at 0x8034544C
    atn::Matrix3x4 mUnk1660;                   // +0x1660, constructed at 0x80345454
    atn::EfpFile mUnk1690;                     // +0x1690, constructed at 0x8034545C
    atn::EfpFile mUnk169C;                     // +0x169C, constructed at 0x80345464
    atn::EfpFile mUnk16A8;                     // +0x16A8, constructed at 0x8034546C
    atn::EfpFile mUnk16B4;                     // +0x16B4, constructed at 0x80345474
    atn::EfpFile mUnk16C0;                     // +0x16C0, constructed at 0x8034547C
    atn::EfpFile mUnk16CC;                     // +0x16CC, constructed at 0x80345484
    bool mUnk16D8;                             // +0x16D8, 0x80345490
    float mUnk16DC;                            // +0x16DC, 0x80345494
    atn::Vector3 mUnk16E0;                     // +0x16E0, constructed at 0x80345498
    int mUnk16EC;                              // +0x16EC, 0x80349974
    CharaTask* mUnk16F0;                       // +0x16F0, 0x80351AF8
    int mUnk16F4;                              // +0x16F4, 0x80351AFC
    atn::Vector3 mUnk16F8;                     // +0x16F8, constructed at 0x803454A0
    atn::LH_Xsca mUnk1704;                     // +0x1704, constructed at 0x803454A8
    atn::LH_Xsca mUnk170C;                     // +0x170C, constructed at 0x803454B0
    bool mUnk1714;                             // +0x1714, 0x8034E6F0
    unsigned char mUnk1715[0xC3];              // +0x1715, unknown; +0x1718: address passed to fn_803458C0 at 0x803454C0
    atn::EffFile mUnk17D8;                     // +0x17D8, constructed at 0x803454D4
    CharaTask* mUnk17E4;                       // +0x17E4, 0x803454E4
    int mUnk17E8;                              // +0x17E8, 0x803454EC
    bool mUnk17EC;                             // +0x17EC, 0x80350CE8
    int mUnk17F0;                              // +0x17F0, 0x803454F0
    atn::D2A_Task* mUnk17F4;                   // +0x17F4, 0x8034577C
    atn::D2A_Task* mUnk17F8;                   // +0x17F8, 0x80345798
    int mDownCount;                            // +0x17FC, debug label "DownCount"
    int mStundUpDamageCount;                   // +0x1800, debug label "StundUpDamageCount"
    int mUnk1804;                              // +0x1804, 0x803454FC
    bool mUnk1808;                             // +0x1808, 0x80345500
    bool mUnk1809;                             // +0x1809, 0x80345504
    unsigned char mUnk180A;                    // +0x180A, 0x80345508
    bool mUnk180B;                             // +0x180B, 0x8034550C
    atn::LH_Binary mUnk180C;                   // +0x180C, constructed at 0x80345510
    int mUnk1814;                              // +0x1814, 0x80345518
    int mGatheringBurstCount;                  // +0x1818, debug label "GatheringBurstCount"
    atn::static_vector<Unk1820, 32> mUnk181C;  // +0x181C, count and items, constructed at 0x80345514
    int mUnk1A20;                              // +0x1A20, 0x80349190
    int mUnk1A24;                              // +0x1A24, 0x80349180
    atn::static_vector<Unk1A2C, 32> mUnk1A28;  // +0x1A28, count and items, 0x8034D634
    atn::EfpFile mUnk1CAC;                     // +0x1CAC, constructed at 0x80345534
    int mUnk1CB8;                              // +0x1CB8, 0x80345538
    int mUnk1CBC;                              // +0x1CBC, 0x80345540
    atn::MindowsScopePtr mUnk1CC0;             // +0x1CC0, constructed at 0x80345544
    int mDebugDisp;                            // +0x1CC4, debug label "DebugDisp"
    float mShockExpandSonicWave;               // +0x1CC8, debug label "ShockExpandSonicWave"
    float mUnk1CCC;                            // +0x1CCC, 0x80345574
    int mAttackWaitTime;                       // +0x1CD0, debug label "AttackWaitTime"
    int mAttakedInStick;                       // +0x1CD4, debug label "AttakedInStick"
    float mSwordDirectionLine;                 // +0x1CD8, debug label "SwordDirectionLine"
    int mSwordThrowTime;                       // +0x1CDC, debug label "SwordThrowTime"
    float mShortRange;                         // +0x1CE0, debug label "ShortRange"
    float mMiddleRange;                        // +0x1CE4, debug label "MiddleRange"
    float mLongRange;                          // +0x1CE8, debug label "LongRange"
    // +0x1CEC: tail padding or an unused member
};

#endif  // ENEMYQUARKSTAND_H
