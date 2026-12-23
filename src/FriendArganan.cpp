#include "FriendArganan.h"

// Only the members used here are listed.
struct AttackInfo {
    unsigned char mUnk00[0x10];  // +0x00, unknown
    atn::Vector3 mUnk10;         // +0x10
    unsigned char mUnk1C[0x4C];  // +0x1C, unknown
    int mUnk68;                  // +0x68
    unsigned char mUnk6C[0x24];  // +0x6C, unknown
    int mUnk90;                  // +0x90
};

FriendArganan::FriendArganan(atn::Task* parent, int type, int charaId) : PlayerTask(parent, type, charaId) {}

FriendArganan::~FriendArganan() {}

void FriendArganan::Damaged(AttackInfo& info, int a) {
    info.mUnk90 = 0;
    info.mUnk10.x *= 0.0f;
    info.mUnk10.y *= 0.0f;
    info.mUnk10.z *= 0.0f;
    info.mUnk68 = 0;
}
