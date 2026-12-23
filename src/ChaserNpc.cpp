#include "ChaserNpc.h"

#include "PlayerManager.h"

ChaserNpc* ChaserNpc::sInstance;

ChaserNpc* ChaserNpc::GetInstance() {
    return sInstance;
}

ChaserNpc::~ChaserNpc() {
    sInstance = 0;
}

void ChaserNpc::Start() {
    SetState(1);
    PlayerManager::instance_->GetHead()->fn_8014C0B4(3, 31);
    PlayerManager::instance_->GetHead()->fn_8014C0B4(2, 25);
    fn_8014C0B4(3, 31);
    fn_8014C0B4(2, 25);
}

void ChaserNpc::Move() {
    SetState(3);
}
