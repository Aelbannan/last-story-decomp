#pragma once
#ifndef EM101ELDERZESYASECOND_H
#define EM101ELDERZESYASECOND_H

#include "EnemyTask.h"
#include "GameScene.h"
#include "atn/ColliSphere.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15E8 (operator new before 0x805A6000). Constructor 0x8025A060, destructor 0x8025A4A4, vtable 0x807847E0.
class Em101ElderZesyaSecond : public EnemyTask {
public:
    Em101ElderZesyaSecond(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em101ElderZesyaSecond();                     // slot 0  0x8025A4A4
    virtual bool Query();                                 // slot 1  0x8025A67C
    virtual void LoopExecute();                           // slot 2  0x8025ACA0
    virtual void Draw();                                  // slot 3  0x8025B5D4
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8025B5D8
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8025B7DC
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x8025C92C

    // Methods, by address. Real names are not known.
    void fn_8025B9EC();           // moves the character
    // The four are inlined in LoopExecute (0x8025ACA0): the order of the stack slots shows them. The names are descriptive.
    atn::Color GetBarrierColor() const;
    void PlayBarrierEfp();
    void ControlBarrier();        // action mode 9
    void UpdateMagicFlag();       // local flag 236: the magic began
    void fn_8025BD1C();           // action mode 7: charges a skill
    void fn_8025BF58();           // action mode 8: explosion at the target
    void fn_8025C29C(int index);  // starts action mode 7
    void fn_8025C460();           // appears at another point
    void fn_8025C624();           // the barrier breaks
    int fn_8025C7A8(atn::Vector3& position, float& angle);  // one of the three points farthest away

    atn::LH_Binary mUnk14B0;                         // +0x14B0, constructed at 0x8025A098
    int mUnk14B8;                                    // +0x14B8, "warp_count"
    float mUnk14BC;                                  // +0x14BC, "warp_count_dist"
    std::vector<const gs::WarpPoint*> mUnk14C0;   // +0x14C0, "warp_point"
    const gs::WarpPoint* mUnk14CC;                // +0x14CC, "center_warp_point"
    CharaTask* mUnk14D0;                             // +0x14D0, target
    int mUnk14D4;                                    // +0x14D4, step of the action
    int mUnk14D8;                                    // +0x14D8, frames since the start of the action
    int mUnk14DC;                                    // +0x14DC, 1 when the barrier may start
    int mUnk14E0;                                    // +0x14E0, index in mSkillIds
    atn::Vector3 mUnk14E4;                           // +0x14E4, position of the explosion
    atn::Vector3 mUnk14F0;                           // +0x14F0, position at the start of action mode 7
    int mSkillIds[2];                                // +0x14FC, 1510 and 1514; the name is descriptive
    int mUnk1504;                                    // +0x1504, warps at mUnk14B8
    atn::Vector3 mUnk1508;                           // +0x1508, position to appear at
    float mUnk1514;                                  // +0x1514, rotation to appear with
    atn::EfpFile mUnk1518;                           // +0x1518, cm002_00
    atn::EfpFile mUnk1524;                           // +0x1524, ef_sk026a
    atn::EfpFile mUnk1530;                           // +0x1530, ef_bs007a
    atn::EfpFile mUnk153C;                           // +0x153C, ef_bs066e
    atn::EfpFile mUnk1548;                           // +0x1548, never loaded
    int mUnk1554;                                    // +0x1554, 1 while the barrier is active
    int mUnk1558;                                    // +0x1558, 0x8025AFF0
    atn::EfpFile mUnk155C;                           // +0x155C, ef_bs067a
    atn::EfpFile mUnk1568;                           // +0x1568, ef_bs067b
    atn::EfpFile mUnk1574;                           // +0x1574, ef_ui002b
    atn::ColliSphere mUnk1580;                       // +0x1580, around the barrier
    int mUnk15CC;                                    // +0x15CC, 1 until the barrier stops an attack
    int mUnk15D0;                                    // +0x15D0, 1 until the barrier breaks
    int mUnk15D4;                                    // +0x15D4, color of the barrier
    int mUnk15D8;                                    // +0x15D8, hits taken
    int mUnk15DC;                                    // +0x15DC, how often the barrier broke
    atn::MindowsScopePtr mUnk15E0;                   // +0x15E0, destroyed at 0x8025A4EC
    int mUnk15E4;                                    // +0x15E4, 0x8025A180

private:
    // Inlined at every use; the names are descriptive.
    void ResetAction();
    int CountNearPlayers(const atn::Vector3& position, float range) const;
    bool IsBarrierBroken(const db::Skill* skill) const;
};

#endif  // EM101ELDERZESYASECOND_H
