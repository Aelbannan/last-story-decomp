#pragma once
#ifndef CHASERGUARD_H
#define CHASERGUARD_H

#include "CharaManager.h"

// Guard of the chase game. Primary vtable 0x8077C970, destructor 0x8017D000.
// Only the member that is used so far is listed.
class ChaserGuard : public EnemyTask {
public:
    int mState;  // +0x14B0; ChaseManager counts the guards in states 1 to 4
};

#endif  // CHASERGUARD_H
