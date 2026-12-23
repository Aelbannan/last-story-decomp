#include "Em002_01BlackSkelton.h"

Em002_01BlackSkelton::Em002_01BlackSkelton(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mUnk14B8(0), mUnk14CC(0) {
    mUnk14BC.clear();
    mUnk14D0.LoadRequest("/effect/ef_uc023.efp");
}

Em002_01BlackSkelton::~Em002_01BlackSkelton() {}
