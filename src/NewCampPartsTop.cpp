#include "NewCampPartsTop.h"

#include <stdio.h>

#include "EnemyManager.h"
#include "GameBgm.h"
#include "GameLoadBackground.h"
#include "GameLoadTask.h"
#include "GameMessageWindow.h"
#include "GameSaveData.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "MenuLoadTask.h"
#include "NewCampTask.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "SequenceRegister.h"
#include "TacView.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/FadeColor.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"

extern "C" {
void fn_803B6C88(GameTextMessageWindow* window, int now);
}

extern GameSaveData* lbl_8087F460;  // save data for the next GameTask
extern int lbl_8087DCC8;            // 1 after a save to another slot
extern int lbl_8087DCCC;            // 1 after a save to slot 0
extern int lbl_8087F434;

static const NewCampPartsBase::PartName sPartNames[1] = {
    {"menu_board01_0001", "main_menu.d2a", false},
};

static const char* const sLocatorSetName = "board01_01_01";

// sizeof 0xC, 0x8075D110.
struct Unk8075D110 {
    int mUnk00;  // +0x00
    int mUnk04;  // +0x04
    int mUnk08;  // +0x08
};

static const Unk8075D110 sUnk8075D110[8] = {
    {0, 0x272F, 0x2739},
    {6, 0x2733, 0x273D},
    {2, 0x2730, 0x273A},
    {3, 0x2731, 0x273B},
    {1, 0x272E, 0x2738},
    {4, 0x2734, 0x273E},
    {5, 0x2732, 0x273C},
    {7, 0x2735, 0x273F},
};

static const int sUnk8075D170[3] = {0, 1, 2};
static const int sUnk8075D17C[3] = {3, 1, 2};

NewCampPartsTop* NewCampPartsTop::SetTask(NewCampTask* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewCampPartsTop(parent);
    }
    return 0;
}

NewCampPartsTop::NewCampPartsTop(NewCampTask* parent)
    : NewCampPartsBase(parent), mUnk1C0(0), mUnk1C8(0), mUnk1CC(1), mUnk1D0(0) {
    mUnk98 = "top_board";
    mUnk7C = 0;
    mUnk4C = 1;
    mUnk1BC = 1;
    if (mUnk4C > 0) {
        mUnk50.reset(new (MEMORY_TAG_1, "", "", 0) LayoutPart[mUnk4C]);
        fn_8050FB3C(mUnk4C, mUnk50.get(), sPartNames, 0, 0);
        fn_8050FC8C(mUnk4C, mUnk50.get(), 0);
    }
    for (int i = 0; i < 8; i++) {
        mUnkD4[i].mUnk10 = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/main_menu_list.d2b", 1);
        mUnkD4[i].mUnk10->SetTaskPause(1);
        mUnkD4[i].mUnk14 = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/main_menu_list_shine.d2b", 1);
        mUnkD4[i].mUnk14->SetTaskPause(1);
        mUnkD4[i].mUnk00 = i;
        mUnkD4[i].mUnk04 = sUnk8075D110[i].mUnk00;
        mUnkD4[i].mUnk08 = sUnk8075D110[i].mUnk04;
        mUnkD4[i].mUnk0C = sUnk8075D110[i].mUnk08;
    }
    mUnk1B8 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info3.d2b", 0);
    mUnk1B8->SetTaskPause(1);
}

NewCampPartsTop::~NewCampPartsTop() {}

void NewCampPartsTop::VFunc05(MapTask* map) {
    fn_8050FD3C(map, mUnk50.get(), sPartNames, mUnk4C, sLocatorSetName);
    VFunc13(0);
    mUnk80 = 0;
    mUnk84 = 8;
    mUnk88 = 0;
    mUnk8C = 8;
    for (int i = 0; i < mUnk4C; i++) {
        fn_805113EC(mUnk50[i].mAnime, 1, 0.0f, 0, 0.0f);
    }
    for (int i = 0; i < 8; i++) {
        fn_805114D8(mUnkD4[i].mUnk10, 0, 0.0f, 0, 0.0f);
        fn_805114D8(mUnkD4[i].mUnk14, 0, 0.0f, 1, 1.0f);
    }
    fn_805115D4(mUnk1B8, 0, 0.0f, 0, -3.0f);
}

bool NewCampPartsTop::fn_805294E8() {
    return mUnk7C != 0;
}

void NewCampPartsTop::LoopExecute() {
    if (mUnk7C == 1) {
        mUnk1B8->SetTimerStep(3.0f);
    } else {
        mUnk1B8->SetTimerStep(-3.0f);
    }
}

void NewCampPartsTop::Draw() {
    if (mUnk4C <= 0) {
        return;
    }
    for (int i = 0; i < mUnk4C; i++) {
        mUnk50[i].GetInstance()->fn_8009EE30(mUnk50[i].mUnk0C);
        VFunc20(&mUnk50[i], "reference");
        VFunc19(&mUnk50[i], "reference");
        VFunc21(&mUnk50[i]);
    }
    for (unsigned int i = 0; i < mUnk194.size(); i++) {
        UnkD4* item = mUnk194[i];
        fn_805112AC(&mUnk50[0], item->mUnk10, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                    "reference");
        fn_805112AC(&mUnk50[0], item->mUnk14, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                    "reference");
        char name[0x40];
        if (item->mUnk00 == 7) {
            sprintf(name, "ListPoint07");
        } else {
            sprintf(name, "ListPoint%02d", i);
        }
        atn::D2ARect rect = mUnk50[0].mAnime->GetModel()->GetRect(name);
        item->mUnk10->GetModel()->SetVariableRect("basePoint", rect);
        item->mUnk10->GetModel()->SetVariableFloat("index", (float)item->mUnk04);
        item->mUnk10->GetModel()->SetVariableString("title", fn_80116FC0(0, item->mUnk08));
        item->mUnk10->GetModel()->SetVariableString("titleSub", fn_80116FC0(0, item->mUnk08));
        item->mUnk10->GetModel()->SetVariableString("titleLang", fn_80116FC0(0, item->mUnk0C));
        item->mUnk14->GetModel()->SetVariableRect("basePoint", rect);
        item->mUnk14->GetModel()->SetVariableString("title", fn_80116FC0(0, item->mUnk08));
        item->mUnk14->GetModel()->SetVariableFloat("index", (float)item->mUnk04);
        if (i == (unsigned int)mUnk80) {
            item->mUnk10->GetModel()->SetTimer(0.0f);
            item->mUnk14->SetVisible(0);
        } else {
            item->mUnk10->GetModel()->SetTimer(1.0f);
            item->mUnk14->SetVisible(0);
        }
    }
    if (mUnk50[0].mAnime != 0 && mUnk50[0].mAnime->GetModel() != 0) {
        atn::D2A_Task* task = mUnk50[0].mAnime->GetModel();
        unsigned int sec = GameTask::instance_->mUnk5744 / 30;
        unsigned int min = sec / 60;
        unsigned int hour = min / 60;
        wchar_t timeText[0x100];
        atn::swprintf(timeText, L"%d:%02d:%02d", hour, min % 60, sec % 60);
        task->SetVariableString("playTime(1)", timeText);
        task->fn_801F4CB4("price(1)", Inventory::instance_->mMoney, 0);
    }
    if (GameTask::instance_->fn_803754F0()) {
        mUnk1B8->GetVars().SetVariableString("select00_text", fn_80116FC0(0, 0x2767));
        mUnk1B8->GetVars().SetVariableFloat("enableLoad", mUnk1CC != 0 ? 1.0f : 0.5f);
        mUnk1B8->GetVars().SetVariableFloat("enableCheckPoint", 1.0f);
    } else {
        mUnk1B8->GetVars().SetVariableString("select00_text", fn_80116FC0(0, 0x2764));
        if (GameTask::instance_->GetGlobalFlag(0x394) != 0) {
            mUnk1B8->GetVars().SetVariableFloat("enableLoad", 0.5f);
            mUnk1B8->GetVars().SetVariableFloat("enableCheckPoint", 0.5f);
        } else {
            mUnk1B8->GetVars().SetVariableFloat("enableLoad", mUnk1CC != 0 ? 1.0f : 0.5f);
            if (lbl_8087DCCC != 0) {
                mUnk1B8->GetVars().SetVariableFloat("enableCheckPoint", 1.0f);
            } else {
                mUnk1B8->GetVars().SetVariableFloat("enableCheckPoint", 0.5f);
            }
        }
    }
    if (mUnk7C == 1) {
        char textName[0x40];
        sprintf(textName, "lw_list_text_select%02d", mUnk1BC);
        lbl_8087F580->fn_804A5824(mUnk1B8, textName, 0);
    }
}

void NewCampPartsTop::VFunc06() {}

void NewCampPartsTop::VFunc07() {
    VFunc10();
    mUnk7C = 0;
    mUnk80 = 0;
    mUnk1BC = 1;
    mUnk1C0 = 0;
    mUnk1CC = 1;
    if (mUnk1C8 != 0) {
        mUnk1C8->DeleteTask();
        mUnk1C8 = 0;
    }
    mUnk1C8 = GameLoadTask::SetTask(this, GameLoadTask::Option("\0", 0));
    mUnk1C8->mUnkD64 = 0;
}

void NewCampPartsTop::VFunc08() {
    mUnk7C = 0;
    mUnk80 = 0;
    mUnk1BC = 1;
    mUnk1C0 = 0;
    if (mUnk1C8 != 0) {
        mUnk1C8->DeleteTask();
        mUnk1C8 = 0;
    }
}

void NewCampPartsTop::VFunc09() {
    if (mUnk1C8 == 0 || !mUnk1C8->IsQueriedTask()) {
        return;
    }
    const int* table = GameTask::instance_->fn_803754F0() ? sUnk8075D17C : sUnk8075D170;
    if (mUnk7C == 4) {
        if (++mUnk1C0 > 60) {
            switch (table[mUnk1BC]) {
                case 0:
                case 1:
                    mUnk48->fn_8052CA70();
                    GameTask::instance_->fn_80370F8C(0, lbl_8087F460, 0);
                    if (GameTask::instance_->mUnk10D8 != 0) {
                        GameTask::instance_->mUnk10D8->FreezeTask();
                    }
                    break;
                case 2:
                    GameTask::instance_->DeleteTask();
                    SequenceRegister::instance_->SetNext("Title");
                    break;
                case 3:
                    mUnk48->fn_8052CA70();
                    GameTask::instance_->SetGlobalFlag(0x1B, 1, 0);
                    if (GameTask::instance_->mUnk10D8 != 0) {
                        GameTask::instance_->mUnk10D8->fn_803CCC70(999999);
                    }
                    GameUI::instance_->mUnk263C->Close(1);
                    fn_803B6C88(GameUI::instance_->mUnk2640, 1);
                    PlayerManager::instance_->SetTaskPause(1);
                    EnemyManager::instance_->SetTaskPause(1);
                    NpcManager::instance_->SetTaskPause(1);
                    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
                        lbl_8087F9F8->fn_805AA738();
                        GameTask::instance_->fn_803743AC();
                    }
                    if (GameBgm::instance_ != 0) {
                        GameBgm::instance_->ChangeBgm(0, 1.0f, 90, 1, 0);
                    }
                    break;
            }
        }
    } else if (mUnk7C == 5) {
        int isSuccess = 0;
        int isError = 0;
        if (table[mUnk1BC] == 0) {
            if (mUnk1D0 != 0) {
                if (mUnk1C8->fn_803B87A8() == 0) {
                    if (mUnk1C8->mUnkC84 == 7) {
                        mUnk1D0 = 0;
                        isError = 1;
                    } else {
                        mUnk1D0 = 0;
                        mUnk1C8->fn_803B3270(0);
                    }
                }
            } else if (mUnk1C8 != 0 && !mUnk1C8->mUnk14F60->mUnk154) {
                if (mUnk1C8->mUnk14F60->GetLastError() != 0) {
                    isError = 1;
                } else {
                    mUnk1C8->fn_803B2FBC(0);
                    if (lbl_8087F460->fn_803BE854()) {
                        if (lbl_8087F460 != 0) {
                            delete lbl_8087F460;
                            lbl_8087F460 = 0;
                        }
                        isError = 1;
                    } else {
                        isSuccess = 1;
                    }
                }
            }
        } else {
            if (MenuLoadTask::instance_ != 0) {
                if (MenuLoadTask::instance_->mUnk13C == 7) {
                    MenuLoadTask::instance_->DeleteTask();
                    mUnk7C = 1;
                } else if (MenuLoadTask::instance_->mUnk13C == 8) {
                    MenuLoadTask::instance_->DeleteTask();
                    fn_80117228(1);
                    isSuccess = 1;
                }
            }
        }
        if (isSuccess != 0) {
            mUnk7C = 4;
            atn::FadeColor* fade = atn::FadeColor::fn_8006A250(GameTask::instance_->GetParent(), 0, 0, 0);
            fade->mDeleteAtEnd = 1;
            fade->mTime = 0;
            fade->mStart = 0;
            fade->mDuration = 45;
            fade->mHold = 30;
            fade->mColorStart = 0;
            fade->mColorEnd = 0xFF000000;
            fade->mDepth = -100000.0f;
            fade->mActive = 1;
        } else if (isError != 0) {
            lbl_8087DCCC = 0;
            lbl_8087F434 = 1;
            GameLoadTask* load = mUnk1C8;
            if (load != 0) {
                load->mUnkD60 = 0;
                load->mUnkC84 = 0;
            }
            lbl_8087F580->fn_804A4300(lbl_8087F1E4->GetText(283));
            mUnk7C = 6;
            fn_80117228(11);
        }
    } else if (mUnk7C == 2) {
        if (lbl_8087F580->mUnk68 == 0) {
            if (table[mUnk1BC] == 0) {
                if (mUnk1C8 != 0) {
                    if (mUnk1C8->mUnkD60 == 0) {
                        mUnk1C8->fn_803B8758(0);
                        mUnk1D0 = 1;
                    } else {
                        mUnk1C8->fn_803B3270(0);
                    }
                    mUnk7C = 5;
                    fn_80117228(1);
                } else {
                    mUnk7C = 1;
                    fn_80117228(2);
                }
            } else {
                mUnk7C = 4;
                fn_80117228(1);
                atn::FadeColor* fade = atn::FadeColor::fn_8006A250(GameTask::instance_->GetParent(), 0, 0, 0);
                fade->mDeleteAtEnd = 1;
                fade->mTime = 0;
                fade->mStart = 0;
                fade->mDuration = 45;
                fade->mHold = 20;
                fade->mColorStart = 0;
                fade->mColorEnd = 0xFF000000;
                fade->mDepth = -100000.0f;
                fade->mActive = 1;
            }
        } else {
            mUnk7C = 1;
            fn_80117228(2);
        }
    } else if (mUnk7C == 1) {
        fn_804A436C(&mUnk1BC, 3, 3, 1, 3);
        atn::Pad* pad = atn::Pad::instance_;
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            switch (table[mUnk1BC]) {
                case 0:
                    if (GameTask::instance_->GetGlobalFlag(0x394) != 0) {
                        fn_80117228(11);
                        return;
                    }
                    if (lbl_8087DCCC != 0) {
                        lbl_8087F580->fn_804A62C8(2, 0);
                        mUnk7C = 2;
                    } else {
                        fn_80117228(11);
                        return;
                    }
                    break;
                case 1:
                    if (mUnk1CC == 0 || GameTask::instance_->GetGlobalFlag(0x394) != 0) {
                        fn_80117228(11);
                        return;
                    }
                    mUnk7C = 5;
                    if (MenuLoadTask::instance_ == 0) {
                        MenuLoadTask::SetTask(this, mUnk1C8, 0);
                    }
                    break;
                case 2:
                    lbl_8087F580->fn_804A62C8(1, 0);
                    mUnk7C = 2;
                    break;
                case 3:
                    lbl_8087F580->fn_804A62C8(10, 0);
                    mUnk7C = 2;
                    break;
            }
            fn_80117228(1);
        } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
            mUnk7C = 0;
            fn_80117228(2);
        }
    } else if (mUnk7C == 6) {
        if (lbl_8087F580->mUnk54 == 0) {
            mUnk7C = 1;
            fn_80117228(1);
        }
    } else if (mUnk7C == 0) {
        fn_80510D68(1, 3);
        atn::D2A_Task* task = mUnk50[0].mAnime->GetModel();
        float width = atn::Font::instance_->GetFontSizeUnicode(
            16.0f, task->GetVariableString("string0004(1)(1)")->GetValue(0, 0).c_str(), true, 1, 0.0f);
        task->SetVariablePos("TimePos", 18.0f + width, 0);
        atn::Pad* pad = atn::Pad::instance_;
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            switch (mUnk194[mUnk80]->mUnk00) {
                case 4:
                    mUnk48->fn_8052DEF0(4);
                    break;
                case 0:
                    mUnk48->fn_8052DEF0(5);
                    if (atn::SoundManager::instance_ != 0) {
                        atn::SoundManager::instance_->fn_800CFBA0(1, 1, 0x20, 30);
                        atn::SoundManager::instance_->fn_800CFBA0(2, 1, 0x20, 15);
                    }
                    break;
                case 1:
                    mUnk48->fn_8052DEF0(7);
                    if (atn::SoundManager::instance_ != 0) {
                        atn::SoundManager::instance_->fn_800CFBA0(1, 1, 0x20, 30);
                        atn::SoundManager::instance_->fn_800CFBA0(2, 1, 0x20, 15);
                    }
                    break;
                case 2:
                    mUnk48->fn_8052DEF0(2);
                    break;
                case 3:
                    mUnk48->fn_8052DEF0(1);
                    break;
                case 6:
                    mUnk48->fn_8052DEF0(6);
                    break;
                case 5:
                    mUnk48->fn_8052DEF0(8);
                    break;
                case 7:
                    mUnk7C = 1;
                    mUnk1BC = 2;
                    mUnk1CC = lbl_8087DCC8;
                    if (mUnk1CC != 0) {
                        mUnk1BC = 1;
                    }
                    break;
            }
            fn_80117228(6);
        } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
            mUnk48->fn_8052C9C8();
        }
    }
}

void NewCampPartsTop::VFunc10() {
    mUnk194.clear();
    for (int i = 0; i < 8; i++) {
        mUnkD4[i].mUnk10->SetVisible(0);
        mUnkD4[i].mUnk14->SetVisible(0);
    }
    for (int i = 0; i < 8; i++) {
        mUnkD4[i].mUnk10->SetVisible(1);
        mUnk194.push_back(&mUnkD4[i]);
    }
    mUnk84 = mUnk194.size();
    mUnk8C = mUnk194.size();
    VFunc16();
}
