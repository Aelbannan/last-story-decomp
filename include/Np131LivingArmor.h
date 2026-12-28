#pragma once
#ifndef NP131LIVINGARMOR_H
#define NP131LIVINGARMOR_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"

class GimmickCommon;

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1500 (operator new in 0x805A5378). Constructor 0x80546004, vtable 0x80794608.
class Np131LivingArmor : public EnemyTask {
public:
    Np131LivingArmor(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Np131LivingArmor();                    // slot 0  0x805460D0
    virtual bool Query();                           // slot 1  0x8054616C
    virtual void LoopExecute();                     // slot 2  0x8054622C
    virtual void Draw();                            // slot 3  0x805469D4
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x805473E0
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x80547468
    virtual void DrawCountDownUI(GameUI* ui);       // slot 46 0x80546A4C

    void PlayGimmickEffect(const GimmickCommon* gimmick);  // 0x8054770C, name descriptive: plays the effect of the gimmick; no caller seen in this file

private:
    void ControlGimmickAction();  // inlined, the name is descriptive
    void PlayStartEffect();  // inlined at 0x805468C0
    void UpdateFlyToGimmick();  // 0x80546B88, name descriptive: action mode 6, flies to the gimmick
    void UpdateNearGimmick();  // 0x8054746C, name descriptive: lets the player use the nearest gimmick

    int mUnk14B0;               // +0x14B0
    int mUnk14B4;               // +0x14B4
    atn::EffFile mUnk14B8;      // +0x14B8, "ef_uc069.eff"
    atn::EffFile mUnk14C4;      // +0x14C4, "gm005_009a_01.eff"
    atn::EfpFile mUnk14D0;      // +0x14D0, "ef_uc068.efp"
    GimmickCommon* mUnk14DC;    // +0x14DC, gimmick used by the action (0x80546F18)
    int mUnk14E0;               // +0x14E0
    int mUnk14E4;               // +0x14E4
    int mUnk14E8;               // +0x14E8
    float mUnk14EC;             // +0x14EC
    int mUnk14F0;               // +0x14F0
    unsigned char mUnk14F4[4];  // +0x14F4, unknown
    int mUnk14F8;               // +0x14F8
    int mUnk14FC;               // +0x14FC
};

#endif  // NP131LIVINGARMOR_H
