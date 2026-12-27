#pragma once
#ifndef EM302KRAKENMP_H
#define EM302KRAKENMP_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "std/vector.h"

class Em303KrakenFootMp;

namespace gs {
struct NpcSetPoint;
}

// Order from the kraken to one of its feet, sizeof 0x08. The name is descriptive. It is not the type of Em302Kraken:
// both files have their own push_back for it (0x802D8854 and 0x802DEB00).
struct KrakenFootMpOrder {
    int mActionMode;  // +0x00
    int mTime;        // +0x04, frames to wait if the mode is 10
};

// Em302Kraken for the online battles. sizeof 0x1660 (operator new before 0x805A5AEC). Constructor 0x802DDDB8,
// destructor 0x802E1DF0, vtable 0x80786F9C. Members with a real name have the name of the line in
// db_em302_00_00.csv that sets them (0x802DE27C). The names of the methods without a slot are descriptive or neutral.
class Em302KrakenMp : public SpecialEnemyBase {
public:
    // Written by slot 66 and read by slot 67, sizeof 0x10. The name is descriptive.
    struct KrakenSyncState : public SyncState {
        short mUnk08;        // +0x08, mUnk151C
        short mUnk0A;        // +0x0A, mUnk15E4
        signed char mUnk0C;  // +0x0C, mUnk14DC
        signed char mUnk0D;  // +0x0D, mUnk1540
        signed char mUnk0E;  // +0x0E, mUnk154C
        signed char mUnk0F;  // +0x0F, mUnk1554
    };

    // Only cleared and destroyed; the real type is unknown.
    struct Unk1594 {
        int mUnk00;
    };

    Em302KrakenMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em302KrakenMp() {}                           // slot 0  0x802E1DF0
    virtual bool Query();                                 // slot 1  0x802DE27C
    virtual void LoopExecute();                           // slot 2  0x802DEE28
    virtual void Draw();                                  // slot 3  0x802DF384
    virtual void UpdateCollision();                       // slot 6  0x802DFFF4
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802DF96C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802DFA78
    virtual void InitDamageSphere();                      // slot 18 0x802DFA9C
    virtual void UpdateDamageSphere();                    // slot 19 0x802DFF3C
    virtual bool GetWallSlashTarget(atn::Vector3& target) const;  // slot 42 0x802E0100
    virtual boost::function<void(), std::allocator<void> > GetSpecialWallSlashFunc(CharaTask* chara);  // slot 43 0x802E01A0
    virtual atn::Vector3 vfunc48() {                      // slot 48 0x802E1D50
        return mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
    }
    virtual void vfunc57();                               // slot 57 0x802E1054
    virtual float GetConditionEffScale() const { return 1.3f; }  // slot 34 0x802E1D48
    virtual atn::Vector3 GetConditionEffOffset() const {  // slot 35 0x802E1D30
        return atn::Vector3(0.0f, 50.0f, 0.0f);
    }
    virtual atn::Vector3 GetChantCountPos() const {       // slot 41 0x802E1CA0
        if (mDamageSpheres.empty()) {
            return CharaTask::GetChantCountPos();
        }
        return mDamageSpheres[0].mPosition + atn::Vector3(0.0f, 15.0f, 0.0f);
    }
    virtual void vfunc61();                               // slot 61 0x802DF398
    virtual void SetActionMode(int mode);                 // slot 62 0x802DF428
    virtual void vfunc63();                               // slot 63 0x802DF570
    virtual void vfunc64();                               // slot 64 0x802DF968
    virtual void GetSyncState(SyncState* state);          // slot 66 0x802E1A88
    virtual void SetSyncState(const SyncState* state);    // slot 67 0x802E1ACC

    void fn_802E03F0();          // carries out mUnk14DC
    int fn_802E0890();           // waits while it is hidden; 0 when the state ends
    void fn_802E094C();          // action 8: attacks the place of the target
    void fn_802E0C60();          // action 10: fires the laser
    void fn_802E0EC8();          // action 11: is hit by a thrust
    void fn_802E10D8(int type);  // appears
    void fn_802E1290();          // disappears
    void fn_802E1414();          // starts action 9, which charges the laser
    void fn_802E1624();          // starts action 10
    void fn_802E177C();          // starts the death
    void fn_802E1A0C();          // adds the values of this enemy to the debug menu

    // Inlined at every use, names descriptive.
    void ResetAction();
    void SetAction(int mode);
    void StopCharge();
    void EndAction();
    void SetState(int state);
    void SelectReinforce();
    void UpdatePosition();
    void MoveWait();  // inlined in UpdateWait
    void UpdateWait();
    void UpdateDisappear();
    void StartShades();
    int UpdateFight();
    int GetFootCount() const;
    GimmickCommon* BreakPillar(int no);
    void RepairPillars(int no);

    int mUnk14D4;                      // +0x14D4, step of Query
    unsigned char mUnk14D8[0x4];       // +0x14D8, unknown
    int mUnk14DC;                      // +0x14DC, state: 0 = appears, 1 = fights, 2 = disappears, 3 = hidden, 4 = laser
    int mUnk14E0;                      // +0x14E0, previous state
    int mUnk14E4;                      // +0x14E4, frames in this state
    int mUnk14E8;                      // +0x14E8, frames in this action
    int mUnk14EC;                      // +0x14EC, only cleared
    float mPosYOffset;                 // +0x14F0
    int mUnk14F4;                      // +0x14F4, number of times action 8 was started
    int mUnk14F8;                      // +0x14F8, frames since the last attack
    int mUnk14FC;                      // +0x14FC, frames since the start
    int mShadesSkillId;                // +0x1500
    atn::Vector3 mUnk1504;             // +0x1504, place of the attack of action 8
    atn::EfpFile mUnk1510;             // +0x1510, ef_bs030c
    int mUnk151C;                      // +0x151C, 1 = not drawn
    atn::EfpFile mUnk1520;             // +0x1520, ef_bu022
    atn::EfpFile mUnk152C;             // +0x152C, ef_bu023
    int mUnk1538;                      // +0x1538, how it appears, 0 or 1 (0x802E10D8)
    int mUnk153C;                      // +0x153C, 1 = the state ends
    int mUnk1540;                      // +0x1540, enemies to call, 1 to 4 (0x802DEE28)
    int mUnk1544;                      // +0x1544, mUnk1540 of the last frame
    int mUnk1548;                      // +0x1548, next value of mUnk1540
    int mUnk154C;                      // +0x154C, changes when the gimmicks 1092 are turned off
    int mUnk1550;                      // +0x1550, mUnk154C of the last frame
    int mUnk1554;                      // +0x1554, 1 = breaks a pillar, 2 = repairs the others
    int mUnk1558;                      // +0x1558, mUnk1554 of the last frame
    int mLaserSkillId;                 // +0x155C
    atn::SoundHandle mUnk1560;         // +0x1560, sound of the charge
    atn::EfpFile mUnk1564;             // +0x1564, ef_bs028
    atn::EfpFile mUnk1570;             // +0x1570, ef_bs029a
    atn::EfpFile mUnk157C;             // +0x157C, ef_bs029c
    atn::EfpFile mAngerEfp;            // +0x1588
    std::vector<Unk1594> mUnk1594;     // +0x1594
    atn::Vector3 mUnk15A0;             // +0x15A0, added to mPosition
    const gs::WarpPoint* mChargePoint;  // +0x15AC
    int mUnk15B0;                      // +0x15B0, frames until the gimmicks 1092 are turned off
    atn::Vector3 mExplodeCenter;       // +0x15B4
    atn::EfpFile mUnk15C0;             // +0x15C0, never loaded
    atn::EfpFile mUnk15CC;             // +0x15CC, ef_bd005
    int mUnk15D8;                      // +0x15D8, 0x802DDEE8, only cleared
    int mUnk15DC;                      // +0x15DC, 0x802DDEF0, only cleared
    const gs::WarpPoint* mUnk15E0;     // +0x15E0, element of mAppearPoint where it is
    int mUnk15E4;                      // +0x15E4, index in mAppearPoint and mPillarId
    std::vector<const gs::WarpPoint*> mAppearPoint;     // +0x15E8
    std::vector<int> mPillarId;        // +0x15F4
    unsigned char mUnk1600[0x8];       // +0x1600, unknown
    int mUnk1608;                      // +0x1608, 0x802DDF14, only cleared
    std::vector<const gs::WarpPoint*> mReinforcePoint;  // +0x160C
    std::vector<CharaTask*> mReinforceChara;            // +0x1618
    std::vector<Em303KrakenFootMp*> mFootChara;         // +0x1624
    atn::LH_Binary mUnk1630;           // +0x1630, text file with the values
    std::vector<KrakenFootMpOrder> mActCommand;  // +0x1638
    int mUnk1644;                      // +0x1644, 0x802DE220, only cleared
    int mUnk1648;                      // +0x1648, number of times it called enemies
    int mUnk164C;                      // +0x164C, 1 = it has used the skill 625
    bool mUnk1650;                     // +0x1650, the death was started
    int mUnk1654;                      // +0x1654, frames until the end of the death
    atn::MindowsScopePtr mUnk1658;     // +0x1658
    int mDebugDisp;                    // +0x165C, debug label "DebugDisp"
};

#endif  // EM302KRAKENMP_H
