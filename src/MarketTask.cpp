#include "MarketTask.h"

#include <stdlib.h>

#include "Config.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "TownTask.h"
#include "atn/SE.h"
#include "db/Item.h"
#include "db/MarketPrice.h"

MarketTask* gMarketTask;

MarketTask* MarketTask::SetTask(atn::Task* parent) {
    if (gMarketTask == 0) {
        gMarketTask = new (MEMORY_TAG_3, "", "", 0) MarketTask(parent);
    }
    return gMarketTask;
}

MarketTask::MarketTask(atn::Task* parent)
    : atn::Task(parent),
      mField48(0),
      mInterval(5400),
      mPower(1.0f),
      mMessageId(17001),
      mSoundTimer(0) {
    int flag04 = 251;
    int flag08 = 350;
    int flag0C = 470;
    for (int i = 0; i < db::GetItemNum(); i++) {
        if (mEntries.full()) {
            break;
        }
        const db::Item* item = db::GetItemByIndex(i);
        if (item->mItemType == 9 && item->mPrice > 0) {
            mEntries.push_back(MarketEntry(item->mId, flag04, flag08, flag0C));
            flag04++;
            flag08++;
            flag0C++;
        }
    }
}

MarketTask::~MarketTask() {
    gMarketTask = 0;
    mSound.Stop(0, 0);
}

bool MarketTask::Query() {
    if (GameTask::instance_ != 0) {
        MarketEntry* entry = mEntries.begin();
        for (unsigned int i = 0; i < mEntries.size(); entry++, i++) {
            int count = GetMarketItemNum();
            int value = rand() % count * 58 + rand() % 58;
            GameTask::instance_->SetGlobalFlag(entry->mField04, value, 1);
        }
    }

    atn::MindowsFolder* folder = mFolder.CreateFolder("Market");
    folder->AddInt("Interval", &mInterval, 1, 999999, 1, 0, 0);
    folder->AddFloat("Power", &mPower, 0.0f, 10.0f, 0.1f, 0, 0);
    folder->AddInt("MessageId", &mMessageId, 0, 999999, 1, 0, 0);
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
        if (GameTask::instance_->mPlayTime != 0) {
            if (GameTask::instance_->mPlayTime % mInterval == 0) {
                UpdatePrices();
            }
        }
    }
}

void MarketTask::Draw() {
}

void MarketTask::UpdatePrices() {
    if (GameTask::instance_ != 0) {
        MarketEntry* entry = mEntries.begin();
        for (unsigned int i = 0; i < mEntries.size(); entry++, i++) {
            int value = GameTask::instance_->GetGlobalFlag(entry->mField04) + 1;
            if (value % 58 == 0) {
                int count = GetMarketItemNum();
                value = (rand() % count) * 58;
            }
            GameTask::instance_->SetGlobalFlag(entry->mField04, value, 0);
        }
    }

    GameTask* game = GameTask::instance_;
    if (game != 0 && game->IsQueriedTask()) {
        if (game->mScene == 0 || !game->mScene->IsQueriedTask()) {
            return;
        }
        if (game->mState != GameTask::STATE_PLAY || Config::instance_->mKeyInput.IsPadDisable()) {
            return;
        }
        if (TownTask::instance_ != 0) {
            mSound.Stop(15, 0);
            mSound = atn::SE::Play("SE_VRTWN_017", 1.0f, 0, -1);
            mSound.FadeIn(60);
            mSoundTimer = 240;
        }
    }
}

int MarketTask::IsMarketItem(int id) const {
    if (FindEntry(id) != 0) {
        return 1;
    }
    return 0;
}

int MarketTask::GetPrice(int id) const {
    const db::Item* item = id > 0 ? db::GetItem(id) : 0;
    if (item != 0 && GameTask::instance_ != 0) {
        const MarketEntry* entry = FindEntry(id);
        if (entry != 0) {
            int flag = GameTask::instance_->GetGlobalFlag(entry->mField04);
            float rate = GetMarketRate(flag / 58, flag % 58);
            if (rate > 100.0f) {
                rate = (rate - 100.0f) * mPower + 100.0f;
            }
            int sceneNo = GameTask::instance_->mSceneNo;
            if (300000 <= sceneNo && sceneNo < 400000) {
                rate *= 3.0f;
            } else if (400000 <= sceneNo) {
                rate *= 4.0f;
            }

            int price = (int)(item->mPrice * rate / 100.0f);
            return (price / 10) * 10;
        }
        return item->mPrice;
    }
    return 0;
}

int MarketTask::fn_804A26DC() const { return GameTask::instance_->GetGlobalFlag(251) % 11; }

int MarketTask::GetAveragePrice(int id) const {
    const db::Item* item = id > 0 ? db::GetItem(id) : 0;
    if (item != 0 && GameTask::instance_ != 0) {
        const MarketEntry* entry = FindEntry(id);
        if (entry != 0) {
            int paid = GameTask::instance_->GetGlobalFlag(entry->mField08);
            int num = GameTask::instance_->GetGlobalFlag(entry->mField0C);
            if (num <= 0) {
                return 0;
            }
            return paid / num;
        }
    }
    return 0;
}

void MarketTask::AddBoughtItem(int id, int num) {
    const db::Item* item = id > 0 ? db::GetItem(id) : 0;
    if (item != 0 && GameTask::instance_ != 0) {
        const MarketEntry* entry = FindEntry(id);
        if (entry != 0) {
            int paid = GameTask::instance_->GetGlobalFlag(entry->mField08);
            int price = GetPrice(id);
            paid += price * num;
            GameTask::instance_->SetGlobalFlag(entry->mField08, paid, 0);
            int count = GameTask::instance_->GetGlobalFlag(entry->mField0C);
            count += num;
            GameTask::instance_->SetGlobalFlag(entry->mField0C, count, 0);
        }
    }
}

void MarketTask::ClearBoughtItem(int id) {
    const db::Item* item = id > 0 ? db::GetItem(id) : 0;
    if (item != 0 && GameTask::instance_ != 0) {
        const MarketEntry* entry = FindEntry(id);
        if (entry != 0) {
            GameTask::instance_->SetGlobalFlag(entry->mField08, 0, 0);
            GameTask::instance_->SetGlobalFlag(entry->mField0C, 0, 0);
        }
    }
}
