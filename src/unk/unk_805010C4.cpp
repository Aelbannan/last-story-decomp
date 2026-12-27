#include "BattleTask.h"
#include "CharaTask.h"
#include "EventHookList.h"
#include "MP/Manager2.h"

extern "C" {

void fn_805010C4(MP::CharaSlot* slot) {
    if (slot->mChara != 0) {
        EventHookList::GetInstance()->SetEnabled(0);
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_800FDE60(0, slot->mChara, atn::Vector3(0.0f, 1.0f, 0.0f));
        }
        EventHookList::GetInstance()->SetEnabled(1);
    }
}

void fn_805011D0(MP::CharaSlot* slot) {
    if (slot->mChara != 0) {
        slot->mChara->mStatus.ResetHpMp();
        slot->mChara->SetTaskPause(0);
        slot->mChara->mActionMode = 0;
        slot->mChara->fn_801446F0();
        slot->mChara->mColliCapsule.SetFlags(1);
        if (slot->mChara->IsFreezeTask()) {
            slot->mChara->fn_80176ACC();
            slot->mChara->SetTaskPause(0);
            slot->mChara->mUnk12A6_80 = 0;
            slot->mChara->mUnk12A4_02 = 0;
            slot->mChara->fn_8016E4C4(1);
        }
    }
}

}

namespace MP {

void PlayerScore::fn_8050128C(int value) {
    if (lbl_8087F610 != 0 && lbl_8087F610->fn_803D7060() == 1 &&
        (lbl_8087F610->mUnk50C == 3 || lbl_8087F610->mUnk50C == 4)) {
        return;
    }
    mScore = value;
}

}  // namespace MP
