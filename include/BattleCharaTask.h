#pragma once
#ifndef BATTLE_CHARA_TASK_H
#define BATTLE_CHARA_TASK_H

#include "CharaTask.h"
#include "GimmickCommon.h"

// sizeof 0x14B0; the last member ends at 0x14AC, where the first member of PlayerTask and
// EnemyTask starts. Constructor 0x800E2AF8, destructor 0x800E2D4C, vtable 0x80779B70 (59 slots).
class BattleCharaTask : public CharaTask {
public:
    BattleCharaTask(atn::Task* parent, int type, int charaId);

    virtual ~BattleCharaTask();                                                   // slot 0  0x800E2D4C
    virtual bool Query();                                                         // slot 1  0x800E2DD4
    virtual void LoopExecute();                                                   // slot 2  0x800EF3E8
    virtual void Draw();                                                          // slot 3  0x800E41FC
    virtual void AnalyzePointUserData(const char* data, const GameScene* scene);  // slot 9  0x800EBF1C
    virtual void DamagedSub(AttackInfo& info);                                    // slot 14 0x800E854C
    virtual void SetDead();                                                       // slot 15 0x800E8630
    virtual bool GetMagicApplyPosRot(atn::Vector3& position, atn::Vector3& rotation);  // slot 39 0x800EE494
    virtual bool vfunc55();                                                       // slot 55 0x800EE4D8, new
    virtual void vfunc56(AttackInfo& info);                                       // slot 56 0x800EAFD4, new
    virtual void vfunc57();                                                       // slot 57 0x800EA9D4, new
    virtual void vfunc58();                                                       // slot 58 0x800EACEC, new

    // Inline virtual functions of CharaTask emitted in BattleCharaTask.cpp. The fragments
    // BattleCharaTaskLeaf, LeafB and Misc still define them under these names.
    int vfunc5();
    void vfunc8();
    void vfunc12();
    float vfunc22();
    int vfunc24();
    void vfunc25();
    float vfunc26();
    float vfunc34();
    float vfunc38();
    int vfunc42();
    int vfunc45();
    void vfunc46();
    float vfunc51();
    float vfunc53();

    int mUnk1424[5];            // +0x1424, unknown
    GimmickCommon* mUnk1438;    // +0x1438, set by EnemyTask (0x8035B648)
    int mUnk143C[28];           // +0x143C, unknown
};

#endif  // BATTLE_CHARA_TASK_H
