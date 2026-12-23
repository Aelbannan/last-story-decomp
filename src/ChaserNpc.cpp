#include "ChaserNpc.h"

#include "PlayerManager.h"

extern "C" void fn_8014C0B4(CharaTask* chara, int index, int motionNo);

ChaserNpc* ChaserNpc::sInstance;

ChaserNpc* ChaserNpc::GetInstance() {
    return sInstance;
}

ChaserNpc::~ChaserNpc() {
    sInstance = 0;
}

void ChaserNpc::Start() {
    SetState(1);
    fn_8014C0B4(PlayerManager::instance_->GetHead(), 3, 31);
    fn_8014C0B4(PlayerManager::instance_->GetHead(), 2, 25);
    fn_8014C0B4(this, 3, 31);
    fn_8014C0B4(this, 2, 25);
}

void ChaserNpc::Move() {
    SetState(3);
}
