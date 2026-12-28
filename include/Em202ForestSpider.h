#pragma once
#ifndef EM202FORESTSPIDER_H
#define EM202FORESTSPIDER_H

#include "EnemyTask.h"
#include "GameScene.h"
#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1968 (operator new before 0x805A594C). Constructor 0x8027278C, destructor 0x80272E0C, vtable 0x807850E0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em202ForestSpider : public EnemyTask {
public:
    // A thread of the spider, sizeof 0xEC, constructor 0x80272C6C, destructor 0x80272CF0 (both inline).
    struct Unk1538 {
        Unk1538() : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk88(0) {}

        int mUnk00;                   // +0x00, in use; its address is the owner given to the EffectManager
        int mUnk04;                   // +0x04, has it hit a character
        int mUnk08;                   // +0x08, time left for the flight
        int mUnk0C;                   // +0x0C, is the character the target
        atn::Vector3 mUnk10;          // +0x10, movement of one frame
        unsigned char mUnk1C[0xC];    // +0x1C, unknown
        atn::Matrix3x4 mUnk28;        // +0x28
        atn::Matrix3x4 mUnk58;        // +0x58
        CharaTask* mUnk88;            // +0x88, 0x8027A634
        atn::EfpFile mUnk8C;          // +0x8C
        atn::EffFile mUnk98;          // +0x98
        atn::EfpFile mUnkA4;          // +0xA4
        atn::EffFile mUnkB0;          // +0xB0
        atn::EffFile mUnkBC;          // +0xBC
        atn::EfpFile mUnkC8;          // +0xC8
        atn::EfpFile mUnkD4;          // +0xD4
        atn::EfpFile mUnkE0;          // +0xE0
    };

    Em202ForestSpider(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em202ForestSpider();                   // slot 0  0x80272E0C
    virtual bool Query();                           // slot 1  0x80272FB8
    virtual void LoopExecute();                     // slot 2  0x80273970
    virtual void Draw();                            // slot 3  0x80273FE8
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x80274268
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x802744BC
    virtual void UpdateDamageSphere();              // slot 19 0x80274518
    virtual void StartGuarded(int a);               // slot 29 0x80274508
    virtual float GetConditionEffScale() const { return 5.0f; }  // slot 34 0x80279858
    virtual void vfunc57();                         // slot 57 0x80274F54
    virtual void vfunc60();                         // slot 60 0x802745A0, new
    virtual void vfunc61();                         // slot 61 0x802747D0, new
    virtual void vfunc62();                         // slot 62 0x80274CFC, new
    virtual void vfunc63();                         // slot 63 0x80274E7C, new
    virtual void vfunc64();                         // slot 64 0x80275094, new
    virtual void vfunc65();                         // slot 65 0x80275160, new
    virtual void vfunc66();                         // slot 66 0x80275228, new
    virtual void vfunc67();                         // slot 67 0x80275AFC, new
    virtual void vfunc68();                         // slot 68 0x8027606C, new
    virtual void vfunc69();                         // slot 69 0x8027641C, new
    virtual void vfunc70();                         // slot 70 0x80276484, new
    virtual void vfunc71();                         // slot 71 0x80276648, new
    virtual void vfunc72();                         // slot 72 0x802766B8, new
    virtual void vfunc73();                         // slot 73 0x802767B0, new
    virtual void vfunc74();                         // slot 74 0x80277A88, new
    virtual void vfunc75();                         // slot 75 0x8027686C, new
    virtual void vfunc76();                         // slot 76 0x802768CC, new
    virtual void vfunc77();                         // slot 77 0x80276BF4, new
    virtual void vfunc78();                         // slot 78 0x80276B3C, new
    virtual void vfunc79();                         // slot 79 0x80276CAC, new
    virtual void vfunc80();                         // slot 80 0x80276E44, new
    virtual void vfunc81();                         // slot 81 0x80276ECC, new
    virtual void vfunc82();                         // slot 82 0x802773F8, new
    virtual bool vfunc83(int mode);                 // slot 83 0x80277478, new
    virtual void vfunc84();                         // slot 84 0x802777CC, new
    virtual void vfunc85();                         // slot 85 0x80277850, new
    virtual void vfunc86();                         // slot 86 0x802778B0, new
    virtual void vfunc87();                         // slot 87 0x80276944, new
    virtual void vfunc88();                         // slot 88 0x80277AF0, new
    virtual void vfunc89();                         // slot 89 0x80277968, new
    virtual const gs::WarpPoint* vfunc90();      // slot 90 0x80278330, new
    virtual CharaTask* vfunc91();                   // slot 91 0x80276D58, new

    void ResetAction();  // 0x8027688C, name descriptive: starts an action: clears two counters, takes a hit id
    int fn_80277B84(const CharaTask* chara) const;
    void fn_80277BC0();
    void fn_80278218(atn::Vector3& result);           // middle of the player and the friends that are alive
    void fn_80277DC4();                               // lets the characters of mReinforceChara appear again
    bool fn_8027819C() const;                         // is at most one character of mReinforceChara alive
    int fn_8027851C(CharaTask* chara);
    void HitThread(CharaTask* player, int index, int isTarget);  // inlined in vfunc66, the name is descriptive
    void fn_80278634(CharaTask* chara, int index, int isTarget);  // starts a thread
    void fn_802790A0(int index);                      // ends a thread
    void fn_80279054();
    void fn_80279280();
    void fn_802797DC();

    std::vector<CharaTask*> mReinforceChara;  // +0x14B0, destroyed at 0x80272F78
    int mReinforceCenter;              // +0x14BC, "ReinforceCenter" in the file (0x80279E50)
    std::vector<const gs::WarpPoint*> mThreadPoint;  // +0x14C0, "ThreadPoint" in the file (0x80279ED4)
    const gs::WarpPoint* mUnk14CC;  // +0x14CC, 0x80277904
    CharaTask* mUnk14D0;               // +0x14D0, 0x80277730
    CharaTask* mUnk14D4;               // +0x14D4, 0x80272824
    int mUnk14D8;                      // +0x14D8, 0x802754BC
    int mUnk14DC;                      // +0x14DC, 0x80272828
    int mUnk14E0;                      // +0x14E0, 0x8027282C
    int mUnk14E4;                      // +0x14E4, 0x80272830
    int mUnk14E8;                      // +0x14E8, 0x80272834
    int mUnk14EC;                      // +0x14EC, 0x80272838
    float mUnk14F0;                    // +0x14F0, 0x8027283C
    float mUnk14F4;                    // +0x14F4, 0x80272840
    int mUnk14F8;                      // +0x14F8, 0x80272844
    int mUnk14FC;                      // +0x14FC, 0x80272848
    int mUnk1500;                      // +0x1500, 0x8027284C
    float mAttackDist;                 // +0x1504, "AttackDist"
    int mAttackID;                     // +0x1508, "AttackID"
    int mTackleID;                     // +0x150C, "TackleID"
    float mStopDist;                   // +0x1510, "StopDist"
    float mGuardTheta;                 // +0x1514, "GuardTheta"
    int mAttackNum;                    // +0x1518, "AttackNum"
    int mUnk151C;                      // +0x151C, 0x80272868
    int mTackleNum;                    // +0x1520, "TackleNum"
    int mWaitTime;                     // +0x1524, "WaitTime"
    int mUnk1528;                      // +0x1528, 0x80272874
    int mReinforceCount;               // +0x152C, "ReinforceCount"
    int mUnk1530;                      // +0x1530, 0x8027287C
    int mUnk1534;                      // +0x1534, 0x80272880
    Unk1538 mUnk1538[4];               // +0x1538, constructed at 0x80272884
    CharaTask* mUnk18E8;               // +0x18E8, 0x80272888
    CharaTask* mUnk18EC;               // +0x18EC, 0x80272890
    int mUnk18F0;                      // +0x18F0, 0x80272894
    atn::SoundHandle mUnk18F4;         // +0x18F4, constructed at 0x80272898
    float mUnk18F8;                    // +0x18F8, 0x802728A4
    float mUnk18FC;                    // +0x18FC, 0x80272938
    int mUnk1900;                      // +0x1900, 0x8027293C
    int mUnk1904;                      // +0x1904, 0x802728A8
    std::vector<CharaTask*> mUnk1908;  // +0x1908, destroyed at 0x80272EF4
    atn::EfpFile mUnk1914;             // +0x1914, constructed at 0x802728B8
    atn::EfpFile mUnk1920;             // +0x1920, constructed at 0x802728C0
    atn::EfpFile mUnk192C;             // +0x192C, constructed at 0x802728C8
    atn::LH_Binary mUnk1938;           // +0x1938, constructed at 0x802728D4
    atn::Color mUnk1940;               // +0x1940, 0x8027290C
    atn::Color mUnk1950;               // +0x1950, set as one at 0x802798EC
    atn::MindowsScopePtr mUnk1960;     // +0x1960, destroyed at 0x80272E54
    int mDebugDisp;                    // +0x1964, debug label "DebugDisp"
};

#endif  // EM202FORESTSPIDER_H
