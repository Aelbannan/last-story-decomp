#include "BattleTask.h"
#include "CharaTask.h"
#include "EventHookList.h"
#include "MP/Manager2.h"

void KillSlotChara(MP::CharaSlot* slot) {
    if (slot->mChara != 0) {
        EventHookList::GetInstance()->SetEnabled(0);
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->ExecDeadDamage(0, slot->mChara, atn::Vector3(0.0f, 1.0f, 0.0f));
        }
        EventHookList::GetInstance()->SetEnabled(1);
    }
}

void ReviveSlotChara(MP::CharaSlot* slot) {
    if (slot->mChara != 0) {
        slot->mChara->mStatus.ResetHpMp();
        slot->mChara->SetTaskPause(0);
        slot->mChara->mActionMode = 0;
        slot->mChara->StopMove();
        slot->mChara->mColliCapsule.SetFlags(1);
        if (slot->mChara->IsFreezeTask()) {
            slot->mChara->Activate();
            slot->mChara->SetTaskPause(0);
            slot->mChara->mDeadDone = 0;
            slot->mChara->mInactive = 0;
            slot->mChara->SetVisible(1);
        }
    }
}

namespace MP {

void PlayerScore::SetScore(int value) {
    if (gManager2 != 0 && gManager2->IsPlaying() == 1 &&
        (gManager2->mPlayStep == 3 || gManager2->mPlayStep == 4)) {
        return;
    }
    mScore = value;
}

}  // namespace MP
