#pragma once
#ifndef ENEMYQUARKSECOND_H
#define ENEMYQUARKSECOND_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1788 (operator new before 0x805A5F98). Constructor 0x803388A4, destructor 0x8034515C, vtable 0x80789388.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyQuarkSecond : public EnemyTask {
public:
    EnemyQuarkSecond(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyQuarkSecond();                          // slot 0  0x8034515C
    virtual bool Query();                                 // slot 1  0x80338FD0
    virtual void LoopExecute();                           // slot 2  0x80339760
    virtual void ControlMotion();                         // slot 7  0x8033C364
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80339F8C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8033A154
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x80344BD8
    virtual void InitDamageSphere();                      // slot 18 0x8033ACB0
    virtual void UpdateDamageSphere();                    // slot 19 0x8033BD74
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x8033BFE8
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x80344BF4
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x80344C1C
    virtual bool IsAttackingFrame() const;                // slot 28 0x80344AB8
    virtual atn::Vector3 GetKagenuiTargetPosition(const CharaTask* a) const;  // slot 52 0x80344E88
    virtual float GetKagenuiCameraAddScale() const;       // slot 53 0x80345154

    CharaTask* mUnk14B0;                   // +0x14B0, 0x803388E8
    CharaTask* mUnk14B4;                   // +0x14B4, 0x803388F8
    CharaTask* mUnk14B8;                   // +0x14B8, 0x803388FC
    int mUnk14BC;                          // +0x14BC, 0x80338900
    int mUnk14C0;                          // +0x14C0, 0x80338904
    int mUnk14C4;                          // +0x14C4, 0x80338908
    bool mUnk14C8;                         // +0x14C8, 0x8033890C
    const db::Skill* mUnk14CC;             // +0x14CC, 0x803395F8
    const db::Skill* mUnk14D0;             // +0x14D0, 0x8033951C
    const db::Skill* mUnk14D4;             // +0x14D4, 0x80339548
    const db::Skill* mUnk14D8;             // +0x14D8, 0x80338910
    const db::Skill* mUnk14DC;             // +0x14DC, 0x803395A0
    const db::Skill* mUnk14E0;             // +0x14E0, 0x803395CC
    const db::Skill* mUnk14E4[2];          // +0x14E4, indexed at 0x80339668; length up to the next known member
    std::vector<int> mUnk14EC[3][3];       // +0x14EC, constructed at 0x80338914; indexed with stride 0x24, 4-byte elements
    int mUnk1558;                          // +0x1558, 0x80338918
    int mUnk155C;                          // +0x155C, 0x80338920
    int mUnk1560;                          // +0x1560, 0x80338924
    int mUnk1564;                          // +0x1564, 0x80338928
    atn::Vector3 mUnk1568;                 // +0x1568, 0x8033E5DC
    atn::Vector3 mUnk1574;                 // +0x1574, 0x8033E7C8
    atn::Vector3 mUnk1580;                 // +0x1580, 0x8033E7D0
    atn::Vector3 mUnk158C;                 // +0x158C, 0x8033E800
    atn::Vector3 mUnk1598;                 // +0x1598, constructed at 0x80338934
    atn::EfpFile mUnk15A4;                 // +0x15A4, constructed at 0x8033893C
    atn::EfpFile mUnk15B0;                 // +0x15B0, constructed at 0x80338944
    atn::EfpFile mUnk15BC;                 // +0x15BC, constructed at 0x8033894C
    atn::EffFile mUnk15C8;                 // +0x15C8, constructed at 0x80338954
    atn::Vector3 mUnk15D4;                 // +0x15D4, constructed at 0x8033895C
    atn::Matrix3x4 mUnk15E0;               // +0x15E0, constructed at 0x80338964
    atn::EfpFile mUnk1610;                 // +0x1610, constructed at 0x8033896C
    atn::EfpFile mUnk161C;                 // +0x161C, constructed at 0x80338974
    bool mUnk1628;                         // +0x1628, 0x80338978
    atn::EfpFile mUnk162C;                 // +0x162C, constructed at 0x80338980
    atn::EfpFile mUnk1638;                 // +0x1638, constructed at 0x80338988
    bool mUnk1644;                         // +0x1644, 0x80338994
    float mUnk1648;                        // +0x1648, 0x80338998
    atn::Vector3 mUnk164C;                 // +0x164C, constructed at 0x8033899C
    int mUnk1658;                          // +0x1658, 0x8033D524
    int mUnk165C;                          // +0x165C, 0x803389A0
    int mUnk1660;                          // +0x1660, 0x803389A8
    int mUnk1664;                          // +0x1664, 0x803389AC
    atn::EffFile mUnk1668;                 // +0x1668, constructed at 0x803389B0
    atn::EfpFile mUnk1674;                 // +0x1674, constructed at 0x803389B8
    atn::EfpFile mUnk1680;                 // +0x1680, constructed at 0x803389C0
    atn::EfpFile mUnk168C;                 // +0x168C, constructed at 0x803389C8
    atn::EfpFile mUnk1698;                 // +0x1698, constructed at 0x803389D0
    int mDownCount;                        // +0x16A4, debug label "DownCount"
    int mStundUpDamageCount;               // +0x16A8, debug label "StundUpDamageCount"
    int mUnk16AC;                          // +0x16AC, 0x803389EC
    bool mUnk16B0;                         // +0x16B0, 0x803389F0
    bool mUnk16B1;                         // +0x16B1, 0x803389F4
    bool mUnk16B2;                         // +0x16B2, 0x803389F8
    bool mUnk16B3;                         // +0x16B3, 0x803389FC
    bool mUnk16B4;                         // +0x16B4, 0x80338A00
    atn::LH_Binary mUnk16B8;               // +0x16B8, constructed at 0x80338A04
    int mUnk16C0;                          // +0x16C0, 0x80339688
    int mUnk16C4;                          // +0x16C4, 0x80339164
    int mUnk16C8;                          // +0x16C8, 0x80338A10
    int mGatheringBurstCount;              // +0x16CC, debug label "GatheringBurstCount"
    int mUnk16D0;                          // +0x16D0, 0x80338A1C
    atn::static_vector<int, 32> mUnk16D4;  // +0x16D4, count and items, 0x803403AC
    CharaTask* mUnk1758;                   // +0x1758, 0x80338A24
    atn::MindowsScopePtr mUnk175C;         // +0x175C, constructed at 0x80338A2C
    int mDebugDisp;                        // +0x1760, debug label "DebugDisp"
    float mShockExpandSonicWave;           // +0x1764, debug label "ShockExpandSonicWave"
    float mUnk1768;                        // +0x1768, 0x80338A5C
    int mAttackWaitTime;                   // +0x176C, debug label "AttackWaitTime"
    int mAttakedInStick;                   // +0x1770, debug label "AttakedInStick"
    float mSwordDirectionLine;             // +0x1774, debug label "SwordDirectionLine"
    int mSwordThrowTime;                   // +0x1778, debug label "SwordThrowTime"
    float mShortRange;                     // +0x177C, debug label "ShortRange"
    float mMiddleRange;                    // +0x1780, debug label "MiddleRange"
    float mLongRange;                      // +0x1784, debug label "LongRange"
};

#endif  // ENEMYQUARKSECOND_H
