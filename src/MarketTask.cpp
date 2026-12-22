#include "MarketTask.h"

#include <stdlib.h>

#include "GameTask.h"

extern "C" {
extern unsigned int lbl_8087F578;

int fn_802179B4();
void fn_804A233C(MarketTask* task);
}

MarketTask::~MarketTask() {
    lbl_8087F578 = 0;
    mSound.Stop(0, 0);
}

bool MarketTask::Query() {
    if (GameTask::instance_ != 0) {
        MarketEntry* entry = mEntries;
        for (unsigned int i = 0; i < mCount58; entry++, i++) {
            int count = fn_802179B4();
            int value = rand() % count * 58 + rand() % 58;
            GameTask::instance_->SetGlobalFlag(entry->mField04, value, 1);
        }
    }

    atn::MindowsFolder* folder = mFolder.CreateFolder("Market");
    folder->AddInt("Interval", &mField4C, 1, 999999, 1, 0, 0);
    folder->AddFloat("Power", &mField50, 0.0f, 10.0f, 0.1f, 0, 0);
    folder->AddInt("MessageId", &mField54, 0, 999999, 1, 0, 0);
    return true;
}

void MarketTask::LoopExecute() {
    if (mSoundTimer > 0) {
        mSoundTimer--;
    }
    if (mSoundTimer <= 0 && mSound.GetCore() != 0) {
        mSound.Stop(90, 0);
    }
    if (GameTask::instance_->GetGlobalFlag(250) != 1) {
        if (GameTask::instance_->mUnk5744 != 0) {
            if (GameTask::instance_->mUnk5744 % mField4C == 0) {
                fn_804A233C(this);
            }
        }
    }
}

void MarketTask::Draw() {
}
