#pragma once
#ifndef EM310GARGOYLE_H
#define EM310GARGOYLE_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1610 (operator new before 0x805A5778). Constructor 0x8030A144, destructor 0x8030A5D8, vtable 0x807880D0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em310Gargoyle : public EnemyTask {
public:
    // Values of one battle against it, sizeof 0x78; one entry of the table at 0x80787F68. The type name is unknown.
    // The flags are local flags of GameTask, the points are those of GameScene::mMovePointList (route) and mWarpPointList.
    struct Unk1510 {
        // Two points of GameScene::mWarpPointList, sizeof 0x08.
        struct Unk28 {
            int mUnk00;  // +0x00
            int mUnk04;  // +0x04
        };

        int mUnk00;              // +0x00, number of the gs::NpcSetPoint
        int mUnk04;              // +0x04, flag: it is there (0x8030A878)
        int mUnk08;              // +0x08, flag: 1 with two riders, 2 with one (0x8030A9CC)
        int mUnk0C;              // +0x0C, no access seen
        int mUnk10;              // +0x10, flag: the riders are down (0x8030C980)
        int mUnk14;              // +0x14, id of the first route point, "sp" in the user data
        int mUnk18;              // +0x18, id of the last route point, "ep" in the user data
        int mUnk1C;              // +0x1C, no access seen
        int mUnk20;              // +0x20, point where the riders get down (0x8030C780)
        int mUnk24;              // +0x24, point where it starts to shoot (0x8030C5D8)
        Unk28 mUnk28[4];         // +0x28
        atn::Vector3 mUnk48[4];  // +0x48, not in the table; the constructor stores the direction of each pair
    };

    Em310Gargoyle(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em310Gargoyle();                       // slot 0  0x8030A5D8
    virtual bool Query();                           // slot 1  0x8030A6A0
    virtual void LoopExecute();                     // slot 2  0x8030A848
    virtual void Draw();                            // slot 3  0x8030AF10
    virtual void UpdateCollision();                 // slot 6  0x8030D348
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x8030B41C
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x8030B5B0
    virtual void InitDamageSphere();                // slot 18 0x8030D5C8
    virtual void UpdateDamageSphere();              // slot 19 0x8030D9F0

    void fn_8030B74C(const atn::Vector3* points, float rate);  // moves along the curve through four points
    void fn_8030B92C();                                        // flies along the route
    void fn_8030C1A4(CharaTask* rider, const atn::Vector3& direction);  // lets a rider jump down
    void fn_8030C490();                                        // action 7: flies its round
    void fn_8030CBC0();                                        // action 8: dives through one of the point pairs
    void fn_8030CF84(int start);                               // starts action 7, from the first point if start is set
    void fn_8030D0D8();                                        // starts action 8

    int mUnk14B0;                   // +0x14B0, 0x8030A190
    int mUnk14B4;                   // +0x14B4, 0x8030A194
    int mUnk14B8;                   // +0x14B8, 0x8030A198
    unsigned char mUnk14BC[0x4];    // +0x14BC, unknown
    int mUnk14C0;                   // +0x14C0, index in the table of Unk1510, 0x8030A244
    float mUnk14C4;                 // +0x14C4, speed, 0x8030A19C
    int mUnk14C8;                   // +0x14C8, 0x8030A1A0
    float mUnk14CC;                 // +0x14CC, 0x8030A1A4
    int mUnk14D0;                   // +0x14D0, 0x8030A1A8
    int mUnk14D4;                   // +0x14D4, 0x8030A1AC
    unsigned char mUnk14D8[0x4];    // +0x14D8, unknown
    int mUnk14DC;                   // +0x14DC, 0x8030A1B0
    int mUnk14E0;                   // +0x14E0, 0x8030A1B4
    bool mUnk14E4;                  // +0x14E4, 0x8030A1B8
    int mUnk14E8;                   // +0x14E8, index of the point pair, 0x8030C5C8
    int mUnk14EC;                   // +0x14EC, 0x8030A1BC
    bool mUnk14F0;                  // +0x14F0, 0x8030A1C0
    bool mUnk14F1;                  // +0x14F1, 0x8030A1C4
    int mRide[3];                   // +0x14F4, "ride1" to "ride3" of the user data, 0x8030A40C
    CharaTask* mUnk1500[3];         // +0x1500, the riders with these numbers, 0x8030A404
    bool mUnk150C;                  // +0x150C, 0x8030A598
    bool mUnk150D;                  // +0x150D, 0x8030A1C8
    Unk1510 mUnk1510;               // +0x1510, 0x8030A24C
    int mUnk1588;                   // +0x1588, route point that it flies to, 0x8030A1CC
    int mUnk158C;                   // +0x158C, route point that it comes from, 0x8030A1D0
    float mUnk1590;                 // +0x1590, part of the way between two points, 0x8030AE40
    atn::Vector3 mUnk1594[5];       // +0x1594, points of the dive, 0x8030ACB0
    float mUnk15D0;                 // +0x15D0, tilt in the curves, 0x8030A1D4
    atn::EfpFile mUnk15D4;          // +0x15D4, constructed at 0x8030A1D8
    int mDamageCalcMode;            // +0x15E0, debug label "DamageCalcMode"
    atn::Vector3 mUnk15E4;          // +0x15E4, 0x8030AE90
    bool mUnk15F0;                  // +0x15F0, 0x8030A1E8
    bool mUnk15F1;                  // +0x15F1, 0x8030A1EC
    atn::EfpFile mUnk15F4;          // +0x15F4, constructed at 0x8030A1F0
    atn::MindowsScopePtr mUnk1600;  // +0x1600, destroyed at 0x8030A620
    int mDebugDisp;                 // +0x1604, debug label "DebugDisp"
    float mBulletRotX;              // +0x1608, debug label "BulletRotX"
    float mBulletRotY;              // +0x160C, debug label "BulletRotY"
};

#endif  // EM310GARGOYLE_H
