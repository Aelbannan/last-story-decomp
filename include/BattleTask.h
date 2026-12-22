#pragma once
#ifndef BATTLETASK_H
#define BATTLETASK_H

#include "atn/Task.h"
#include "atn/Vector3.h"

class CharaTask;

namespace db {
struct Skill;
}

// Vtable functions 0x800F1F94, 0x800F26D4, 0x800F3EF4 and 0x800F5314. The members are not recovered yet.
class BattleTask : public atn::Task {
public:
    virtual ~BattleTask();       // 0x800F1F94
    virtual bool Query();        // 0x800F26D4
    virtual void LoopExecute();  // 0x800F3EF4
    virtual void Draw();         // 0x800F5314

    int GetHitId();  // 0x800F8548
    void Explode(CharaTask* attacker, const db::Skill* skill, int hitId, const atn::Vector3& position,
                 const atn::Vector3& rotation, float radius, int arg6, int arg7, int arg8, int arg9,
                 float arg10);  // 0x800FAB80
};

// BattleTask::instance_ in the RSO.
extern "C" BattleTask* lbl_8087F048;

#endif  // BATTLETASK_H
