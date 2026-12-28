#include "GameLoadTask.h"

#include "GameLoadBackground.h"
#include "MP/ManagerMP.h"
#include "MemoryTag.h"
#include "SequenceRegister.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"
#include "atn/Pad.h"
#include "std/ios_base/Init.h"

#include <stdio.h>
#include <string.h>

GameSaveData* lbl_8087F460 = 0;
GameSaveDataHeader GameLoadTask::backupHeader_;
int GameLoadTask::saveDataIndex_ = -1;
int GameLoadTask::saveDataVersion_ = -1;

static const char* sUnk8087DD68 = "(New)";

GameLoadTask* GameLoadTask::SetTask(atn::Task* parent, const Option& option) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) GameLoadTask(parent, option);
    }
    return 0;
}

GameLoadTask::GameLoadTask(atn::Task* parent, const Option& option)
    : GameSaveLoadCommon(parent), mUnkD68(0), mUnkD6C(option), mUnkDB0(false), mUnkDB1(false) {
    mUnk14F60 = GameLoadBackground::SetTask(this);
    if (mUnkD6C.mSequence.size() != 0) {
        fn_803B85EC();
    } else if (mUnkD6C.mUnk40 != 0) {
        fn_803B8758(-1);
    }
}

GameLoadTask::~GameLoadTask() {}

bool GameLoadTask::Query() {
    return fn_803B87A8() == 0;
}

// Inlined in 0x803B2A68, which does not need the size. Descriptive name.
static inline char* ReadFile(const char* name) {
    unsigned int size;
    char* buffer = atn::FileReadBuffer(name, size, false);
    return buffer;
}

void GameLoadTask::LoopExecute() {
    if (mUnkD64 == 0) {
        return;
    }

    switch (mUnkD68) {
        case 0:
            mUnkD68 = 1;
            break;

        case 1:
            if (mUnkD6C.mSequence == "Multiplayer") {
            }

            if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) ||
                atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
                if (mUnkD6C.mSequence == "Multiplayer") {
                    mUnk48 = mUnk48 < 0 ? 16 : mUnk48 - 1;
                } else {
                    mUnk48 = mUnk48 == 0 ? 16 : mUnk48 - 1;
                }
            } else if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1) ||
                       atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
                mUnk48 = (mUnk48 + 1) % 17;
            }

            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                if (mUnk48 < 0) {
                    mUnkD68 = 4;
                } else if (mUnkDB0) {
                    if (mUnkDB4[mUnk48].IsEnable()) {
                        char filename[256];
                        sprintf(filename, "/test/savedata/savedata.dat");
                        if (lbl_8087F460 != 0) {
                            delete lbl_8087F460;
                            lbl_8087F460 = 0;
                        }
                        lbl_8087F460 = new (MEMORY_TAG_1, "", "", 0) GameSaveData();

                        int offset;
                        char* buffer = ReadFile(filename);
                        GetSaveFilename(filename, offset, mUnk48);
                        memcpy(lbl_8087F460, buffer + offset + sizeof(GameSaveDataHeader), sizeof(GameSaveData));
                        atn::FileFreeBuffer(buffer, false);
                        lbl_8087F460->fn_803BE850();
                        mUnkD68 = 4;
                    }
                } else if (mUnk4C[mUnk48].IsEnable()) {
                    fn_803B3270(mUnk48);
                }
            }

            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                SequenceRegister::instance_->SetNext("Title");
                DeleteTask();
            }
            break;

        case 3:
            if (!mUnk14F60->mUnk154) {
                mUnkD68 = 4;
            }
            break;

        case 4:
            if (!mUnkDB0 && mUnk48 >= 0) {
                if (lbl_8087F460 != 0) {
                    delete lbl_8087F460;
                    lbl_8087F460 = 0;
                }

                lbl_8087F460 = new (MEMORY_TAG_1, "", "", 0) GameSaveData();
                saveDataIndex_ = mUnk48;
                saveDataVersion_ = mUnk4C[mUnk48].mVersion;
                if (saveDataVersion_ < 4) {
                    memcpy(lbl_8087F460, &mUnk1A00[0x38], sizeof(GameSaveData));
                } else {
                    memcpy(lbl_8087F460, &mUnk1A00[sizeof(GameSaveDataHeader)], sizeof(GameSaveData));
                }
                lbl_8087F460->fn_803BE850();
            }
            SequenceRegister::instance_->SetNext(mUnkD6C.mSequence.c_str());
            DeleteTask();
            break;
    }
}

void GameLoadTask::fn_803B2FBC(int slot) {
    if (slot < 0) {
        return;
    }

    if (lbl_8087F460 != 0) {
        delete lbl_8087F460;
        lbl_8087F460 = 0;
    }

    lbl_8087F460 = new (MEMORY_TAG_1, "", "", 0) GameSaveData();
    saveDataIndex_ = slot;
    saveDataVersion_ = mUnk4C[slot].mVersion;
    if (saveDataVersion_ < 4) {
        memcpy(lbl_8087F460, &mUnk1A00[0x38], sizeof(GameSaveData));
    } else {
        memcpy(lbl_8087F460, &mUnk1A00[sizeof(GameSaveDataHeader)], sizeof(GameSaveData));
    }
    lbl_8087F460->fn_803BE850();
}

void GameLoadTask::Draw() {
    if (mUnkD64 == 0) {
        return;
    }

    if (mUnkDB0) {
        fn_803B8B08(mUnkDB4);
    } else {
        fn_803B8B08(mUnk4C);
    }

    if (mUnkD6C.mSequence == "Multiplayer") {
        const char* text;
        if (lbl_8087F630 == 0) {
            text = sUnk8087DD68;
        } else {
            static char sUnk807C85C0[64];
            sprintf(sUnk807C85C0, "(New) *** Enable LAN MATCH players:%d ***", lbl_8087F630);
            text = sUnk807C85C0;
        }
        atn::DrawHelper::instance_->DrawFont(100.0f, 62.0f, 0.0f, 16.0f, 16.0f, text,
                                             mUnk48 == -1 ? 0xFFFFFF00 : 0xFFFFFFFF, true, 1, 0.0f, false);
    }

    if (mUnkDB0) {
        atn::DrawHelper::instance_->DrawFont(60.0f, 40.0f, 0.0f, 16.0f, 16.0f, "Debug Data",
                                             0xFF00FFFF, true, 1, 0.0f, false);
    }
}

void GameLoadTask::fn_803B3270(int slot) {
    char filename[256];
    int offset;

    GetSaveFilename(filename, offset, slot);
    memset(mUnk1A00, 0, sizeof(mUnk1A00));
    mUnk14F60->Start(filename, mUnk1A00, sizeof(mUnk1A00), offset);
    memcpy(&backupHeader_, &mUnk4C[slot], sizeof(GameSaveDataHeader));
    mUnkD68 = 3;
}

void GameLoadTask::fn_803B3310(int slot) {
    if (mUnk14F60 == 0) {
        mUnkD68 = 1;
        return;
    }

    if (mUnk14F60 != 0) {
        mUnk14F60->fn_803B8160(slot);
        memset(&mUnk4C[slot], 0, sizeof(GameSaveDataHeader));
    }
    mUnkD68 = 5;
}
