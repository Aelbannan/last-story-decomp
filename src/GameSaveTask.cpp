#include "GameSaveTask.h"

#include "GameSaveBackground.h"
#include "MemoryTag.h"
#include "atn/CalenderTime.h"
#include "atn/DrawHelper.h"
#include "atn/Loader.h"
#include "atn/Pad.h"

#include <string.h>

GameSaveTask* GameSaveTask::SetTask(atn::Task* parent, GameSaveBackground* background) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) GameSaveTask(parent, background);
    }
    return 0;
}

GameSaveTask::~GameSaveTask() {}

bool GameSaveTask::Query() {
    atn::Loader::sInstance->SetNowLoading(0);
    if (mUnkD70 != 0 && mUnkD70->mUnk154) {
        return false;
    }
    if (fn_803B87A8() == 0) {
        return true;
    }
    return false;
}

void GameSaveTask::LoopExecute() {
    if (mUnkD64 == 0) {
        return;
    }

    switch (mUnkD6C) {
        case 0:
            mUnkD6C = 1;
            break;

        case 1:
            if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) ||
                atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
                mUnk48 = mUnk48 == 0 ? 16 : mUnk48 - 1;
            } else if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1) ||
                       atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
                mUnk48 = (mUnk48 + 1) % 17;
            }

            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                if (!mUnk4C[mUnk48].IsEnable()) {
                    mUnkD80.GetData()->fn_803BDEE4();
                    mUnk4C[mUnk48].Create(*mUnkD80.GetData(), atn::GetCalenderTime());
                    memcpy(mUnkD80.GetHeader(), &mUnk4C[mUnk48], sizeof(GameSaveDataHeader));
                    if (mUnkD70 != 0) {
                        mUnkD70->Start(mUnkD80, mUnk48, 1);
                    }
                    mUnkD6C = 4;
                } else {
                    mUnkD6C = 2;
                    mUnkD68 = 0;
                }
            } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                mUnkD6C = 3;
            }
            break;

        case 2:
            if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) ||
                atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
                mUnkD68 = !mUnkD68;
            }

            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                mUnkD6C = 1;
                if (mUnkD68 != 0) {
                    mUnkD80.GetData()->fn_803BDEE4();
                    mUnk4C[mUnk48].Create(*mUnkD80.GetData(), atn::GetCalenderTime());
                    memcpy(mUnkD80.GetHeader(), &mUnk4C[mUnk48], sizeof(GameSaveDataHeader));
                    if (mUnkD70 != 0) {
                        mUnkD70->Start(mUnkD80, mUnk48, 1);
                    }
                    mUnkD6C = 4;
                }
            } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                mUnkD6C = 1;
            }
            break;

        case 4:
            if (mUnkD70 != 0) {
                if (!mUnkD70->mUnk154) {
                    mUnkD6C = 1;
                }
            } else {
                mUnkD6C = 1;
            }
            break;

        case 5:
            if (mUnkD70 != 0) {
                if (!mUnkD70->mUnk154) {
                    mUnkD6C = 1;
                }
            } else {
                mUnkD6C = 1;
            }
            break;
    }
}

void GameSaveTask::Draw() {
    if (mUnkD64 == 0) {
        return;
    }

    fn_803B8B08(mUnk4C);

    switch (mUnkD6C) {
        case 2:
            atn::DrawHelper::instance_->DrawD2Rect(180.0f, 180.0f, 0.0f, 200.0f, 200.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFont(200.0f, 200.0f, 0.0f, 16.0f, 16.0f, "上書きしますか？",
                                                 0xFFFFFFFF, true, 1, 0.0f, false);
            atn::DrawHelper::instance_->DrawFont(250.0f, 240.0f, 0.0f, 16.0f, 16.0f, "はい",
                                                 mUnkD68 != 0 ? 0xFFFFFF00 : 0xFFFFFFFF, true, 1, 0.0f, false);
            atn::DrawHelper::instance_->DrawFont(250.0f, 260.0f, 0.0f, 16.0f, 16.0f, "いいえ",
                                                 mUnkD68 == 0 ? 0xFFFFFF00 : 0xFFFFFFFF, true, 1, 0.0f, false);
            break;

        case 4:
            atn::DrawHelper::instance_->DrawD2Rect(180.0f, 180.0f, 0.0f, 200.0f, 200.0f, 0xFF000000);
            atn::DrawHelper::instance_->DrawFont(200.0f, 200.0f, 0.0f, 16.0f, 16.0f, "セーブ中です",
                                                 0xFFFFFFFF, true, 1, 0.0f, false);
            break;
    }
}

void GameSaveTask::fn_803B7FC8(int slot) {
    if (mUnkD70 == 0) {
        mUnkD6C = 1;
        return;
    }

    mUnkD80.GetData()->fn_803BDEE4();
    mUnk4C[slot].Create(*mUnkD80.GetData(), atn::GetCalenderTime());
    memcpy(mUnkD80.GetHeader(), &mUnk4C[slot], sizeof(GameSaveDataHeader));
    if (mUnkD70 != 0) {
        mUnkD70->Start(mUnkD80, slot, 1);
    }
    mUnkD6C = 4;
}

void GameSaveTask::fn_803B807C(int slot) {
    if (mUnkD70 == 0) {
        mUnkD6C = 1;
        return;
    }

    if (mUnkD70 != 0) {
        mUnkD70->fn_803B8160(slot);
        memset(&mUnk4C[slot], 0, sizeof(GameSaveDataHeader));
    }
    mUnkD6C = 5;
}
