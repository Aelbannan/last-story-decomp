#include "Em002Skelton.h"

Em002Skelton::Em002Skelton(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mUnk14B0(0), mUnk14B4(0), mUnk14D0(0) {
    mUnk14B8.LoadRequest("/effect/ef_uc001.efp");
    mUnk14C4.LoadRequest("/effect/ef_cm009.efp");
}

Em002Skelton::~Em002Skelton() {}
