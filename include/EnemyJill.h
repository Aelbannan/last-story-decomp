#pragma once
#ifndef ENEMYJILL_H
#define ENEMYJILL_H

#include "EnemyTask.h"
#include "Event/CommonData.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x17C8 (operator new before 0x805A5E2C). Constructor 0x8032DEA0, destructor 0x803334D0, vtable 0x80788E90.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyJill : public EnemyTask {
public:
    // sizeof 0x10, filled from a text file at 0x8032E6E0.
    struct Unk14F0 {
        int mUnk00;    // +0x00, local flag number
        int mUnk04;    // +0x04
        float mUnk08;  // +0x08
        int mUnk0C;    // +0x0C
    };

    // sizeof 0x50.
    struct Unk1660 {
        int mUnk00;              // +0x00
        atn::Vector4 mUnk04[4];  // +0x04
        int mUnk44;              // +0x44
        int mUnk48;              // +0x48
        float mUnk4C;            // +0x4C
    };

    EnemyJill(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyJill();                                 // slot 0  0x803334D0
    virtual bool Query();                                 // slot 1  0x8032E2D4
    virtual void LoopExecute();                           // slot 2  0x8032E938
    virtual void Draw();                                  // slot 3  0x8032ECB8
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8032EDC4
    virtual void SetDead();                               // slot 15 0x8032EF2C
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x8032ECBC

    atn::LH_Binary mUnk14B0;                  // +0x14B0, constructed at 0x8032DED8
    int mUnk14B8;                             // +0x14B8, 0x8032DF08
    int mUnk14BC;                             // +0x14BC, 0x8032DF0C
    atn::Vector3 mUnk14C0;                    // +0x14C0, 0x8032F580
    int mUnk14CC;                             // +0x14CC, 0x8032DF10
    const db::Skill* mUnk14D0;                // +0x14D0, 0x8032DF14
    const db::Skill* mUnk14D4;                // +0x14D4, 0x8032DF18
    const db::Skill* mUnk14D8;                // +0x14D8, 0x8032DF1C
    const db::Skill* mUnk14DC;                // +0x14DC, 0x8032DF20
    const db::Skill* mUnk14E0;                // +0x14E0, 0x8032E580
    const db::Skill* mUnk14E4;                // +0x14E4, 0x8032E5AC
    const db::Skill* mUnk14E8;                // +0x14E8, 0x8032DF24
    atn::static_vector<Unk14F0, 8> mUnk14EC;  // +0x14EC, count and items, 0x8032DF28
    int mEventPlayIndex;                      // +0x1570, debug label "EventPlayIndex"
    int mUnk1574;                             // +0x1574, 0x8032EA4C
    int mUnk1578;                             // +0x1578, 0x8032DF30
    int mWaitFrame;                           // +0x157C, debug label "WaitFrame"
    float mAttackChanceFrame;                 // +0x1580, debug label "AttackChanceFrame"
    float mAttackBonusRate;                   // +0x1584, debug label "AttackBonusRate"
    float mGuardBonusRate;                    // +0x1588, debug label "GuardBonusRate"
    atn::MindowsScopePtr mUnk158C;            // +0x158C, destroyed at 0x80333574
    int mUnk1590;                             // +0x1590, 0x8032DF48
    int mUnk1594;                             // +0x1594, 0x8032DF4C
    int mUnk1598;                             // +0x1598, 0x8032DF50
    int mUnk159C;                             // +0x159C, 0x8032DF54
    int mUnk15A0;                             // +0x15A0, 0x8032DF58
    int mUnk15A4;                             // +0x15A4, 0x8032DF5C
    int mUnk15A8;                             // +0x15A8, 0x8032DF60
    int mStopTalking;                         // +0x15AC, debug label "StopTalking"
    atn::SoundHandle mUnk15B0;                // +0x15B0, constructed at 0x8032DF68
    int mUnk15B4;                             // +0x15B4, 0x8032DF74
    int mUnk15B8[10];                         // +0x15B8, indexed at 0x8032F794; length up to the next known member
    int mUnk15E0;                             // +0x15E0, 0x8032DF84
    int mUnk15E4;                             // +0x15E4, 0x8032DF90
    int mUnk15E8[10];                         // +0x15E8, indexed at 0x8032FA40; length up to the next known member
    int mUnk1610;                             // +0x1610, 0x8032DF94
    int mUnk1614;                             // +0x1614, 0x8032DF98
    Event::String mUnk1618[5];                // +0x1618, array built at 0x8032DF9C
    int mDebugDisp;                           // +0x1654, debug label "DebugDisp"
    int mDebugLog;                            // +0x1658, debug label "DebugLog"
    int mAttackTest;                          // +0x165C, debug label "AttackTest"
    Unk1660 mUnk1660[4];                      // +0x1660, initialised with stride 0x50 at 0x8032DFF0
    int mUnk17A0;                             // +0x17A0, 0x8032E06C
    atn::EfpFile mUnk17A4;                    // +0x17A4, constructed at 0x8032E074
    atn::EffFile mUnk17B0;                    // +0x17B0, constructed at 0x8032E07C
    int mUnk17BC;                             // +0x17BC, 0x8032E08C
    int mUnk17C0;                             // +0x17C0, 0x8032E098
    int mUnk17C4;                             // +0x17C4, 0x8032E0A0
};

#endif  // ENEMYJILL_H
