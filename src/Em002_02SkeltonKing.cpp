#include "Em002_02SkeltonKing.h"

#include "gs/NpcSetPoint.h"

Em002_02SkeltonKing::Em002_02SkeltonKing(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14FC(0), mUnk1500(0), mUnk1504(0) {
    mUnk54C |= 0x2000000;
}

Em002_02SkeltonKing::~Em002_02SkeltonKing() {}
