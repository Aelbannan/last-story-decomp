#pragma once
#ifndef ENEMYMANAGER_H
#define ENEMYMANAGER_H

#include "CharaManager.h"
#include "atn/MindowsScopePtr.h"

// sizeof 0x60 (allocation in 0x80334B38). Primary vtable 0x807890F8, instance pointer 0x8087F408.
// LoopExecute, Draw and slot 5 are inherited from CharaManager<EnemyTask>.
class EnemyManager : public CharaManager<EnemyTask> {
public:
    static EnemyManager* SetTask(atn::Task* parent);  // 0x80334B38; the name follows ChaseManager

    explicit EnemyManager(atn::Task* parent);
    virtual ~EnemyManager();  // 0x80334BCC
    virtual bool Query();     // 0x80334C5C

    atn::MindowsFolder* GetFolder() { return mUnk58; }  // inlined at 0x803C0E44; the name is descriptive

    static EnemyManager* Order() { return instance_; }  // 0x801A03E0 where it is not inlined, name in LastWorld_tools.rso, assigned by elimination
    static EnemyManager* instance_;  // 0x8087F408

private:
    atn::MindowsScopePtr mFolder;  // +0x54
    atn::MindowsFolder* mUnk58;    // +0x58, folder returned by CreateFolder("EnemyManager")
    int mUnk5C;                    // +0x5C, unknown: no access found, not initialised
};

#endif  // ENEMYMANAGER_H
