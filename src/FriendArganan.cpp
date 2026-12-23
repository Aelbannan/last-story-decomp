#include "FriendArganan.h"

#include "AttackInfo.h"

FriendArganan::FriendArganan(atn::Task* parent, int type, int charaId) : PlayerTask(parent, type, charaId) {}

FriendArganan::~FriendArganan() {}

void FriendArganan::Damaged(AttackInfo& info, int a) {
    info.mUnk90 = 0;
    info.mUnk10.x *= 0.0f;
    info.mUnk10.y *= 0.0f;
    info.mUnk10.z *= 0.0f;
    info.mUnk64.mAmount = 0;
}
