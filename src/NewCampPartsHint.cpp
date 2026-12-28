#include "NewCampPartsHint.h"

#include <stdio.h>
#include <string.h>

#include "CampCommon.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "NewCampTask.h"
#include "TutorialTask.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/Vector4.h"
#include "db/TutorialInfo.h"

static const NewCampPartsBase::PartName sPartNames[NewCampPartsHint::PART_NUM] = {
    {"shop_board01_0001", "hint_logo.d2a", false},
    {"item_board01_0001", "", false},
    {"shop_board03_1001", "", false},
    {"protector_in_board18_1001", "", false},
    {"protector_in_board18_1002", "", false},
    {"shop_board04_1001", "item_menu.d2a", false},
    {"shop_board04_1002", "item_menu.d2a", false},
    {"shop_board04_1003", "item_menu.d2a", false},
    {"shop_board04_1004", "item_menu.d2a", false},
    {"shop_board04_1005", "item_menu.d2a", false},
    {"shop_board04_1006", "item_menu.d2a", false},
    {"shop_board04_1007", "item_menu_all.d2a", false},
};

static const char* const sLocatorSetName = "hint_board";

static const struct {
    int mCategory;  // +0x00, for db::TutorialInfo::mCategory, -1 for all
    int mText;      // +0x04, for GameTextList
} sCategories[NewCampPartsHint::CATEGORY_NUM] = {{1, 367}, {2, 368}, {3, 369}, {4, 370}, {5, 372}, {6, 371}, {-1, 366}};

NewCampPartsHint* NewCampPartsHint::SetTask(NewCampTask* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewCampPartsHint(parent);
    }
    return 0;
}

NewCampPartsHint::NewCampPartsHint(NewCampTask* parent)
    : NewCampPartsBase(parent),
      mUnkD4(STATE_CATEGORY),
      mUnkD8(0),
      mUnkE0(0),
      mUnkE8(0),
      mUnkEC(0),
      mUnkF0(0),
      mUnk11C(0),
      mUnk120(0),
      mUnk124(0),
      mUnk128(0),
      mUnk140(1.0f),
      mMoveOffset(292.0f, 0.0f, 0.0f),
      mOpenOffset(-150.0f, 0.0f, -100.0f) {
    mUnk98 = "hint_board";
    mUnk4C = PART_NUM;
    if (mUnk4C > 0) {
        mUnk50.reset(new (MEMORY_TAG_1, "", "", 0) LayoutPart[mUnk4C]);
        fn_8050FB3C(mUnk4C, mUnk50.get(), sPartNames, 0, 0);
        fn_8050FC8C(mUnk4C, mUnk50.get(), 1);
    }
    mUnk11C = atn::D3Anime::SetTask(this, "/data/d2anime/item_list_base.d2a", 1);
    mUnk11C->SetTaskPause(1);
    mUnk120 = atn::D3Anime::SetTask(this, "/data/d2anime/shop_text_noitem.d2a", 1);
    mUnk120->SetTaskPause(1);
    for (int i = 0; i < ROW_NUM; i++) {
        mUnkF4[i] = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/hint_tutorial_list.d2a", 1);
        mUnkF4[i]->SetTaskPause(1);
    }
    mUnk124 = atn::D3AnimeInstance::SetTask(this, "scroll_bar.d2a", 1);
    mUnk124->SetTaskPause(1);
    mUnk5C.VFunc01("camera/ui/shop_camera.xsca");
    mTutorial = atn::Color(55.0f / 255.0f, 136.0f / 255.0f, 1.0f, 1.0f);
    mTutorialShadow = atn::Color(0.0f, 0.0f, 0.0f, 1.0f);
    mTips = atn::Color(239.0f / 255.0f, 204.0f / 255.0f, 69.0f / 255.0f, 1.0f);
    mTipsShadow = atn::Color(0.0f, 0.0f, 0.0f, 1.0f);
    mOffsetPos = atn::Vector3(20.0f, -10.0f, -75.0f);
    mUnk138 = 0;
    mUnk13C = 0;
}

NewCampPartsHint::~NewCampPartsHint() {}

int NewCampPartsHint::VFunc17() {
    return 0;
}

void NewCampPartsHint::VFunc05(MapTask* map) {
    fn_8050FD3C(map, mUnk50.get(), sPartNames, mUnk4C, sLocatorSetName);
    mUnk58 = -1.0f;
    mUnk11C->SetTaskPause(0);
    mUnk120->SetTaskPause(0);
    for (int i = 0; i < ROW_NUM; i++) {
        mUnkF4[i]->SetTaskPause(0);
    }
    mUnk124->SetTaskPause(0);
    mUnk80 = 0;
    mUnk84 = 0;
    mUnk88 = 0;
    mUnk8C = 0;
    mUnkE8 = 0;
    VFunc13(0);
}

void NewCampPartsHint::LoopExecute() {
    VFunc06();
    if (IsActivePage()) {
        mUnk140 = atn::Lerp(mUnk140, 0.0f, 0.2f);
    } else {
        mUnk140 = atn::Lerp(mUnk140, 1.0f, 0.2f);
    }
}

void NewCampPartsHint::Draw() {
    int isActive = 0;
    if (IsActivePage() && mUnk48->GetUnk11F8() != 1) {
        isActive = 1;
    }
    VFunc13(isActive);

    atn::Vector3 offset = mMoveOffset * 0.0f;
    offset += mOpenOffset * mUnk140;
    for (int i = 0; i < mUnk4C; i++) {
        LayoutPart* part = &mUnk50[i];
        VFunc22(part, 0, 7, 0.0f);
        atn::Matrix3x4 matrix(part->GetInstance()->mMtx);
        atn::Vector3 position = matrix.GetTranslation() + offset;
        matrix.SetTranslation(position);
        part->GetInstance()->SetMatrix(matrix);
        VFunc20(part, "reference");
        VFunc19(part, "reference");
        VFunc21(part);
    }

    char name[0x40];
    atn::D2ARect rect;
    LayoutPart* cursor = &mUnk50[mUnkE8 + PART_CATEGORY];
    for (int i = 0; i < CATEGORY_NUM; i++) {
        LayoutPart* part = &mUnk50[i + PART_CATEGORY];
        if (part->mAnime->GetModel() != 0) {
            if (mUnkE8 == i) {
                part->mAnime->GetModel()->SetTimer(11.0f);
                if (isActive) {
                    int isList = mUnkD4 != STATE_CATEGORY;
                    sprintf(name, "cursor_point");
                    rect = cursor->mAnime->GetModel()->GetRect(name);
                    fn_805118B8(cursor->mAnime->GetModel(), 0, cursor, &rect, isList);
                }
            } else {
                part->mAnime->GetModel()->SetTimer(10.0f);
            }
        }
    }

    LayoutPart* list = &mUnk50[PART_LIST];
    PlaceAnime(list, mUnk11C, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    PlaceAnime(list, mUnk120, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    PlaceAnime(list, mUnk124, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    if (mUnk11C->GetModel() != 0) {
        for (int i = 0; i < ROW_NUM; i++) {
            if (mUnkF4[i]->GetModel() != 0) {
                sprintf(name, "item_list%d", i + 1);
                rect = mUnk11C->GetModel()->GetRect(name);
                mUnkF4[i]->GetModel()->SetVariableRect("base_point", rect);
                PlaceAnime(list, mUnkF4[i], atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                           "reference");
            }
        }
        if (mUnkD4 == STATE_LIST || mUnkD4 == STATE_TUTORIAL) {
            int isTutorial = mUnkD4 != STATE_LIST;
            int row = mUnkEC - mUnkF0;
            sprintf(name, "item_cursor%d", row + 1);
            rect = mUnk11C->GetModel()->GetRect(name);
            SetPartCursor(mUnkF4[row]->GetModel(), 0, list, &rect, isTutorial);
        }
        if (mUnk124->GetModel() != 0) {
            sprintf(name, "scroll_point");
            rect = mUnk11C->GetModel()->GetRect(name);
            mUnk124->GetModel()->SetVariableRect("basePos", rect);
            mUnk124->GetModel()->SetVariableFloat("s_hightMax", 245.0f);
            fn_804A4930(mUnk124->GetModel(), mUnkF0, mUnk12C.size(), ROW_NUM);
        }
    }
}

// Lists the tutorials of the chosen category that the player knows.
inline void NewCampPartsHint::MakeList() {
    int category = sCategories[mUnkE8].mCategory;
    mUnk12C.clear();
    int num = fn_8021F094();
    for (int i = 0; i < num; i++) {
        const db::TutorialInfo* info = fn_8021F0D4(i);
        if (info != 0 && GameTask::instance_->GetGlobalFlag(info->mNo) > 0 && info->mCategory < 7 &&
            (category < 0 || info->mCategory == category)) {
            mUnk12C.push_back(info);
        }
    }
    fn_80516548();
}

void NewCampPartsHint::VFunc06() {
    if (!mUnk96) {
        return;
    }
    int isLoaded = 1;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->IsLoading()) {
            isLoaded = 0;
            break;
        }
    }
    if (mUnk11C->IsLoading()) {
        isLoaded = 0;
    }
    if (mUnk120->IsLoading()) {
        isLoaded = 0;
    }
    for (int i = 0; i < ROW_NUM; i++) {
        if (mUnkF4[i]->IsLoading()) {
            isLoaded = 0;
        }
    }
    if (!isLoaded) {
        return;
    }

    for (int i = 0; i < mUnk4C; i++) {
        StartLayoutAnime(mUnk50[i].mAnime, 1, 0.0f, 0, 0.0f);
    }
    StartLayoutAnime(mUnk11C, 1, 0.0f, 0, 1.0f);
    StartLayoutAnime(mUnk120, 0, 0.0f, 0, 1.0f);
    for (int i = 0; i < ROW_NUM; i++) {
        StartLayoutAnime(mUnkF4[i], 0, 0.0f, 0, 1.0f);
    }
    StartLayoutAnime(mUnk124, 1, 0.0f, 0, 1.0f);
    for (int i = 0; i < CATEGORY_NUM; i++) {
        LayoutPart* part = &mUnk50[i + PART_CATEGORY];
        if (part->mAnime->GetModel() != 0) {
            const wchar_t* text = lbl_8087F1E4->GetText(sCategories[i].mText);
            part->mAnime->GetModel()->SetVariableString("name", text);
            part->mAnime->GetModel()->SetTimerStep(0.0f);
            part->mAnime->GetModel()->SetTimer(10.0f);
        }
    }
    if (mUnk120->GetModel() != 0) {
        const wchar_t* text = GetMenuText(0, 10050);
        mUnk120->GetModel()->SetVariableString("message", text);
    }
    if (IsActivePage()) {
        VFunc13(0);
    }
    MakeList();
    VFunc16();
    mUnk96 = false;
}

void NewCampPartsHint::VFunc13(int visible) {
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mUnk3C) {
            if (mUnk50[i].GetAnime() != 0) {
                mUnk50[i].GetAnime()->SetVisible(visible);
            }
            if (mUnk50[i].GetLocator() != 0) {
                mUnk50[i].GetLocator()->mUnk88_31 = visible == 0;
            }
        }
    }
}

void NewCampPartsHint::VFunc07() {
    mUnkEC = 0;
    mUnkF0 = 0;
    mUnkE8 = 0;
    SetState(STATE_CATEGORY);
    if (mUnk138 != 0) {
        mUnk138->DeleteTask();
        mUnk138 = 0;
    }
    mUnk13C = 0;
    mUnk128 = 0;
    mUnk96 = true;
}

void NewCampPartsHint::VFunc08() {
    mUnk80 = 0;
    mUnkD8 = 0;
    mUnk58 = -1.0f;
    mUnk95 = false;
    mUnk140 = 1.0f;
    if (mUnk138 != 0) {
        mUnk138->DeleteTask();
        mUnk138 = 0;
    }
    mUnk13C = 0;
    if (mUnk128 != 0) {
        GameTask::instance_->fn_803766E4();
    }
    mUnk128 = 0;
    mUnk96 = false;
}

void NewCampPartsHint::VFunc10() {
    mUnkD8 = 0;
    mUnkE0 = 0;
    mUnk80 = 0;
    mUnk84 = 0;
    mUnkD4 = STATE_CATEGORY;
    mUnk140 = 1.0f;
    mUnk95 = true;
    mUnkEC = 0;
    mUnkF0 = 0;
    mUnkE8 = 0;
    if (mUnk138 != 0) {
        mUnk138->DeleteTask();
        mUnk138 = 0;
    }
    mUnk13C = 0;
    MakeList();
}

void NewCampPartsHint::VFunc09() {
    mUnk58 = 1.0f;
    mUnk95 = false;
    switch (mUnkD4) {
        case STATE_CATEGORY:
            fn_80516008();
            break;
        case STATE_LIST:
            fn_80516410();
            break;
        case STATE_TUTORIAL:
            if (mUnk138 == 0) {
                if (--mUnk13C <= 0) {
                    SetState(STATE_LIST);
                }
            } else if (mUnk138->IsQueriedTask() && mUnk138->mState == TutorialTask::STATE_LOAD) {
                mUnk138->Start(mUnk48->mUnk6C);
            } else if (mUnk138->mState == TutorialTask::STATE_END) {
                mUnk138->DeleteTask();
                mUnk138 = 0;
                mUnk13C = 15;
            }
            break;
    }
}

void NewCampPartsHint::SetState(int state) {
    mUnkD4 = state;
    switch (state) {
        case STATE_CATEGORY:
            fn_80516548();
            break;
        case STATE_LIST:
            fn_80516548();
            break;
        case STATE_TUTORIAL:
            fn_80516548();
            if (mUnkEC < (int)mUnk12C.size()) {
                const db::TutorialInfo* info = mUnk12C[mUnkEC];
                if (info->mIsPopup != 0) {
                    mUnk128 = 1;
                    if (GameTask::instance_ != 0) {
                        GameTask::instance_->fn_803766E4();
                        GameTask::instance_->fn_80376324(mUnk12C[mUnkEC]->mNo);
                    }
                    SetState(STATE_LIST);
                } else {
                    mUnk138 = TutorialTask::SetTask(this, info->mNo, 0);
                }
            }
            break;
    }
}

inline void NewCampPartsHint::ResetList() {
    mUnkF0 = 0;
    mUnkEC = 0;
    MakeList();
}

void NewCampPartsHint::fn_80516008() {
    int category = mUnkE8;
    MoveListCursor(&mUnkE8, CATEGORY_NUM, 7, 1, 4);
    if (category != mUnkE8) {
        ResetList();
    }
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        PlaySystemSe(8);
        mUnk48->ChangePage(0);
        mUnk58 = -1.0f;
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnk12C.empty()) {
            PlaySystemSe(11);
        } else {
            PlaySystemSe(1);
            SetState(STATE_LIST);
        }
    }
}

void NewCampPartsHint::fn_80516410() {
    atn::Pad* pad = atn::Pad::instance_;
    int index = mUnkEC;
    fn_804A4494(&mUnkEC, &mUnkF0, mUnk12C.size(), ROW_NUM, 1, 3);
    if (index != mUnkEC) {
        fn_80516548();
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        PlaySystemSe(2);
        SetState(STATE_CATEGORY);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnkEC < (int)mUnk12C.size()) {
            if (GameTask::instance_->GetGlobalFlag(mUnk12C[mUnkEC]->mNo) >= 1) {
                PlaySystemSe(1);
                SetState(STATE_TUTORIAL);
            } else {
                PlaySystemSe(11);
            }
        }
    }
}

void NewCampPartsHint::fn_80516548() {
    for (int i = 0; i < ROW_NUM; i++) {
        atn::D2A_TaskInstanceBase<32, 8>* model = mUnkF4[i]->GetModel();
        if (model != 0) {
            int isShown = 0;
            int index = mUnkF0 + i;
            if (index < (int)mUnk12C.size()) {
                const db::TutorialInfo* info = mUnk12C[index];
                if (info != 0 && GameTask::instance_->GetGlobalFlag(info->mNo) >= 1) {
                    model->SetVariableString("item", info->mItemText.c_str());
                    if (info->mIsPopup != 0) {
                        model->SetVariableUv("iconUvMask", atn::Vector4(0.5f, 0.0f, 1.0f, 1.0f));
                        model->SetVariableColor("iconCol", 200.0f, 230.0f, 255.0f);
                    } else {
                        model->SetVariableUv("iconUvMask", atn::Vector4(0.0f, 0.0f, 0.5f, 1.0f));
                        model->SetVariableColor("iconCol", 244.0f, 233.0f, 192.0f);
                    }
                    if (mUnkD4 == STATE_LIST && index == mUnkEC) {
                        model->SetVariableColor("pushCol", 255.0f, 0);
                    } else {
                        model->SetVariableColor("pushCol", 0.0f, 0);
                    }
                    isShown = 1;
                }
            }
            mUnkF4[i]->SetVisible(isShown);
        }
    }
    if (!mUnk12C.empty()) {
        mUnk120->SetVisible(0);
    } else {
        mUnk120->SetVisible(1);
    }
}

void NewCampPartsHint::VFunc14(atn::MindowsFolder* parent) {
    atn::MindowsFolder* folder = parent->AddFolder(mUnk98.c_str());
    folder->AddVector3("MoveOffset", &mMoveOffset, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Tutorial", &mTutorial, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddColorRGB("TutorialShadow", &mTutorialShadow, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddColorRGB("Tips", &mTips, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddColorRGB("TipsShadow", &mTipsShadow, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddVector3("OpenOffset", &mOpenOffset, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("OffsetPos", &mOffsetPos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("OffsetScl", &mOffsetScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("LocatorScl", &mLocatorScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("BasePos", &mBasePos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
}

void NewCampPartsHint::VFunc16() {
    float frameOn = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
            mUnk50[i].mAnime->GetModel()->GetVars().SetVariableFloat("frameOn", frameOn);
        }
    }
    if (mUnk11C->GetModel() != 0) {
        mUnk11C->GetModel()->GetVars().SetVariableFloat("frameOn", frameOn);
    }
}
