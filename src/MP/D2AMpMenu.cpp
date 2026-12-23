#include "MP/D2AMpMenu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "Config.h"
#include "GameTextList.h"
#include "MP/D2ACommonDialog.h"
#include "MP/D2AMpMenuFriend.h"
#include "MP/D2AMpMenuFriendRoom.h"
#include "MP/D2AMpMenuLobby.h"
#include "MP/D2AMpMenuMessageList.h"
#include "MP/D2AMpMenuRankMark.h"
#include "MP/D2AMpMenuSetMessage.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MP/SoftKeyboard.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/D2ARect.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"

extern MP::Ranking* lbl_8087F5A4;
extern MP::D2AMpMenuFriend* lbl_8087F5B0;
extern MP::D2AMpMenuFriendRoom* lbl_8087F5B8;

int fn_804F7EF4(atn::net::UserData* list, int size);  // writes the user data to the file

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
int wcsncmp(const wchar_t* a, const wchar_t* b, size_t n);  // missing in the header of the library
int fn_80624D40();  // is the parental control on

// MP::D2ACommonDialog
int fn_804AC734(MP::D2ACommonDialog* dialog);
int fn_804AC79C(MP::D2ACommonDialog* dialog);
int fn_804AC7EC(MP::D2ACommonDialog* dialog);
void fn_804AC83C(MP::D2ACommonDialog* dialog, int loop, float step, int);
void fn_804AC96C(MP::D2ACommonDialog* dialog, int loop, float step, int, int);
void fn_804ACAF8(MP::D2ACommonDialog* dialog);
void fn_804ACD10(MP::D2ACommonDialog* dialog);
void fn_804ACDBC(MP::D2ACommonDialog* dialog);
void fn_804AD000(MP::D2ACommonDialog* dialog, const wchar_t* text, int);

// The other menus and the keyboard; the first four create the instance when needed.
void fn_804B6988(atn::Task* parent);
void fn_804B9D44(atn::Task* parent);
void fn_804C2FF8(atn::Task* parent);
void fn_80502978(atn::Task* parent);
void fn_804BA350(MP::D2AMpMenuFriendRoom* menu, int state);
void fn_804C35F0(MP::D2AMpMenuMessageList* list, int state);
void fn_805053FC(MP::SoftKeyboard* keyboard);


// Friends of the matchmaking service.
void fn_8050EFD0(atn::net::UserData* list, const wchar_t* name, int);
}

namespace MP {

static const unsigned int sCustomDataCrc = atn::crc32("CustomData");

static const char* sRankMarkTable = "/database/online/rank_mark_table.csv";

// Makes the cursor as wide as a text of the layout.
static void FitCursor(atn::D2A_Task* task, const char* text, const char* cursor) {
    float width = atn::Font::instance_->GetFontSizeUnicode(
        21.0f, task->mData.mVars.GetVariableString(text)->GetValue(0, 0).c_str(), true, 1, 0.0f);
    task->mData.mVars.SetVariablePos(cursor, (7.0f + width) / 100.0f, 2);
}

static inline void DrawScreen(float depth, unsigned int color) {
    atn::DrawHelper::instance_->DrawD2Rect(0.0f, 0.0f, depth, atn::GraphicsDevice::instance_->GetWidth(),
                                           atn::GraphicsDevice::instance_->GetHeight(), color);
}

D2AMpMenu* D2AMpMenu::fn_804AE820(atn::Task* parent) {
    if (lbl_8087F59C == 0) {
        lbl_8087F59C = new (MEMORY_TAG_1, "", "", 0) D2AMpMenu(parent);
    }
    return lbl_8087F59C;
}

D2AMpMenu::D2AMpMenu(atn::Task* parent)
    : atn::Task(parent),
      mState(STATE_NONE),
      mUnkC4(0),
      mTab(0),
      mOwnRow(-1),
      mReady(0),
      mHasFriend(0),
      mSkip(0),
      mUnkDC(0),
      mCursor(0),
      mNextCursor(-1),
      mNameState(3) {
    atn::RenderConfig::instance_->SetClearColor(atn::Color(0.0f, 0.0f, 0.0f, 0.0f));
    mRankings[0] = &mNearList;
    mRankings[1] = &mTopList;
    mRankings[2] = &mFriendList;

    mTitleBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_title_top_base.d2a", 0);
    mLayouts.push_back(mTitleBase);
    mTitleLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_title_logo.d2a", 0);
    mLayouts.push_back(mTitleLogo);
    mMatchBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_match_select_base.d2a", 0);
    mLayouts.push_back(mMatchBase);
    mMatchLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_match_select_logo.d2a", 0);
    mLayouts.push_back(mMatchLogo);
    for (unsigned int i = 0; i < FRIEND_ICON_NUM; i++) {
        mFriendOn[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friend_on.d2a", 0);
        mLayouts.push_back(mFriendOn[i]);
    }
    mProfile = atn::D2A_Task::SetTask(this, "/data/d2anime/online_profile.d2a", 0);
    mLayouts.push_back(mProfile);
    mGameBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_game_select_base.d2a", 0);
    mLayouts.push_back(mGameBase);
    mGameLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_game_select_logo.d2a", 0);
    mLayouts.push_back(mGameLogo);
    mConnect = atn::D2A_Task::SetTask(this, "/data/d2anime/online_connect_base.d2a", 0);
    mLayouts.push_back(mConnect);
    mInfoBack = atn::D2A_Task::SetTask(this, "/data/d2anime/online_info_back.d2a", 0);
    mLayouts.push_back(mInfoBack);
    mInfoCancel = atn::D2A_Task::SetTask(this, "/data/d2anime/online_info_cancel.d2a", 0);
    mLayouts.push_back(mInfoCancel);
    mSideSelect = atn::D2A_Task::SetTask(this, "/data/d2anime/online_side_select.d2a", 0);
    mLayouts.push_back(mSideSelect);
    mLoadRanking = atn::D2A_Task::SetTask(this, "/data/d2anime/online_load_ranking.d2a", 0);
    mLayouts.push_back(mLoadRanking);
    mRankingBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_ranking_base.d2a", 0);
    mLayouts.push_back(mRankingBase);
    mRankingLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_ranking_logo.d2a", 0);
    mLayouts.push_back(mRankingLogo);
    mRankingSelect = atn::D2A_Task::SetTask(this, "/data/d2anime/online_ranking_select.d2a", 0);
    mLayouts.push_back(mRankingSelect);
    mScrollBar = atn::D2A_Task::SetTask(this, "/data/d2anime/scroll_bar.d2a", 0);
    mLayouts.push_back(mScrollBar);
    for (int i = 0; i < RANKING_ROW_NUM; i++) {
        mRankingList[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_ranking_list.d2a", 0);
        mLayouts.push_back(mRankingList[i]);
    }
    mLayouts.SetTaskPause(1);
    for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
        if (*it != 0) {
            (*it)->SetTimerStep(0.0f);
        }
    }

    MenuCommonTask::fn_804A29C4(this);
    D2AMpMenuRankMark::Create(this);
    fn_804B9D44(this);
    for (int i = 0; i < RANKING_TAB_NUM; i++) {
        mRankings[i]->Clear();
    }
    for (int i = 0; i < 2; i++) {
        mArrowTimes[i] = -1;
    }
    ClearCursors();
    mFade.Clear();
}

D2AMpMenu::~D2AMpMenu() {
    mLayouts.clear();
    if (lbl_8087F59C != 0) {
        lbl_8087F59C = 0;
    }
}

bool D2AMpMenu::Query() {
    if (IsChildTaskAllQueried()) {
        mLayouts.SetTaskPause(0);
        mReady = 1;
        fn_804AF520(STATE_START);
        mInfoBack->GetVars().SetVariablePos("pos0007", -110.0f, 4);
        mInfoBack->GetVars().SetVariablePos("pos0017", -110.0f, 4);
        atn::d2a::VarString* text = mInfoBack->GetVars().GetVariableString("string0007(1)");
        if (text != 0) {
            // The width is not used.
            atn::Font::instance_->GetFontSizeUnicode(16.0f, text->GetValue(0, 0).c_str(), true, 1, 0.0f);
        }
        lbl_8087F580->fn_804A5CD8(5.0f);
        lbl_8087F5A0->fn_804B4770(-1);
        return true;
    }
    return false;
}

void D2AMpMenu::StartKeyboard() {
    if (lbl_8087F860 == 0) {
        fn_80502978(this);
    }
    const wchar_t* name = lbl_8087F628->GetUserData()->GetName();
    lbl_8087F860->SetText(name);
    fn_805053FC(lbl_8087F860);
}

// Copies the received ranking to the list of the tab and shows it.
inline void D2AMpMenu::ReadRanking() {
    char name[64] = {0};
    atn::D2ARect rect;
    if (mUnkDC != 0) {
        RANKING_DATA_LIST* ranking = mRankings[mTab];
        for (int i = 0; i < ranking->getCount(); i++) {
            ranking->getEntry(i)->Clear();
        }
        atn::static_vector<Ranking::Entry, 65>& entries = lbl_8087F5A4->GetEntries();
        RANKING_DATA_LIST* list = mRankings[mTab];
        for (int i = 0; i < list->getCount(); i++) {
            if (i < entries.size()) {
                const Ranking::Entry& entry = entries[i];
                list->getEntry(i)->mPlace = entry.mPlace;
                list->getEntry(i)->mScore = entry.mScore;
                atn::swprintf(list->getEntry(i)->mName, entry.mName);
                list->getEntry(i)->mValid = 1;
                list->getEntry(i)->mPlayer = entry.mUnk04;
            } else {
                list->getEntry(i)->mValid = 0;
            }
        }
        list->mNum = entries.size();
        mRankings[mTab]->mTop = 0;
    }
    fn_804B3EFC(mTab, mRankings[mTab]->mTop, RANKING_ROW_NUM);
    mUnkDC = 1;
}

void D2AMpMenu::fn_804AF520(int state) {
    if (mReady && mState != state && state >= 0) {
        if (mState >= 0 && mState < STATE_NUM) {
            mCursors[mState] = mCursor;
        }
        int cursor = mCursor;
        mCursor = 0;
        if (state >= 0 && state < STATE_NUM && mCursors[state] >= 0) {
            mCursor = mCursors[state];
        }
        mPrevState = mState;
        mState = state;
        fn_804B0A78();
        switch (mState) {
        case STATE_START:
            Slot5();
            break;
        case STATE_TITLE:
            MenuCommonTask::fn_804A29C4(this);
            lbl_8087F580->SetTaskPause(0);
            lbl_8087F580->fn_804A2F98();
            if (mPrevState == STATE_DISCONNECT) {
                lbl_8087F628->fn_80509AFC();
                lbl_8087F610->mUnk9750 = -1;
                lbl_8087F610->SetState(-2);
                fn_804AC83C(lbl_8087F588, 0, 1.0f, 0);
                fn_804ACD10(lbl_8087F588);
                fn_804AD000(lbl_8087F588, lbl_8087F86C->GetText(230), 0);
            } else {
                FitCursor(mTitleBase, "cmd01", "cursorPos1(1)");
                FitCursor(mTitleBase, "cmd01(1)", "cursorPos1(1)(1)");
                FitCursor(mTitleBase, "string0006(1)(1)", "pos0003(1)(1)");
                FitCursor(mTitleBase, "string0003(1)", "pos0006(1)");
                FitCursor(mTitleBase, "string0004", "cursorPos3");
                atn::D2A_Task::Play(mTitleBase, 1.0f, 0);
                atn::D2A_Task::Play(mTitleLogo, 1.0f, 0);
                if (mPrevState == STATE_QUIT) {
                    mCursor = cursor;
                }
            }
            if (mNextCursor >= 0) {
                mCursor = mNextCursor;
                mNextCursor = -1;
            }
            break;
        case STATE_QUIT:
            fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 0);
            fn_804AD000(lbl_8087F588, lbl_8087F86C->GetText(231), 0);
            fn_804ACD10(lbl_8087F588);
            lbl_8087F588->FreezeTask();
            mCursor = cursor;
            break;
        case STATE_SET_MESSAGE:
            D2AMpMenuSetMessage::fn_804C8778(this);
            break;
        case STATE_NAME: {
            mCursor = cursor;
            atn::net::UserData* user = lbl_8087F628->GetUserData();
            if (wcslen(user->GetName()) != 0) {
                if (user->GetSetting()->mExp > 0) {
                    mNameState = 1;
                    fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 1);
                    fn_804AD000(lbl_8087F588, lbl_8087F1E4->GetText(461), 0);
                    fn_804ACD10(lbl_8087F588);
                } else {
                    mNameState = 3;
                    StartKeyboard();
                }
            } else {
                mNameState = 0;
                fn_804AC83C(lbl_8087F588, 0, 1.0f, 0);
                fn_804AD000(lbl_8087F588, lbl_8087F1E4->GetText(460), 0);
                fn_804ACD10(lbl_8087F588);
            }
            break;
        }
        case STATE_FRIEND:
            fn_804B6988(this);
            atn::D2A_Task::Play(mInfoBack, 1.0f, 0);
            break;
        case STATE_CONNECT:
            mUnkDC = lbl_8087F628 != 0 && !fn_80624D40();
            atn::D2A_Task::Play(mConnect, 1.0f, 1);
            mConnect->GetVars().SetVariableString("cmd01", lbl_8087F86C->GetText(250));
            mConnect->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(250));
            lbl_8087F610->SetState(STATE_REGISTER);
            break;
        case STATE_DISCONNECT:
            fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 0);
            fn_804AD000(lbl_8087F588, lbl_8087F86C->GetText(232), 0);
            fn_804ACD10(lbl_8087F588);
            lbl_8087F588->FreezeTask();
            mCursor = cursor;
            break;
        case STATE_MATCH: {
            mUnkE0 = 1;
            lbl_8087F580->SetTaskPause(0);
            lbl_8087F580->fn_804A2F98();
            if (mPrevState == STATE_CONNECT) {
                fn_804AC83C(lbl_8087F588, 0, 1.0f, 0);
                fn_804ACD10(lbl_8087F588);
                fn_804AD000(lbl_8087F588, lbl_8087F86C->GetText(233), 0);
            } else {
                atn::D2A_Task::Play(mMatchBase, 1.0f, 0);
                atn::D2A_Task::Play(mMatchLogo, 1.0f, 0);
                for (unsigned int i = 0; i < FRIEND_ICON_NUM; i++) {
                    atn::D2A_Task::Play(mFriendOn[i], 1.0f, 1);
                }
                atn::D2A_Task::Play(mProfile, 1.0f, 0);
                lbl_8087F5A0->fn_804B4678(0, 1.0f, 0);
                lbl_8087F5A0->fn_804B4700(0);
                mHasFriend = lbl_8087F628->GetUserData()->fn_8050F5AC(0) != -1;
                if (mHasFriend) {
                    mMatchBase->SetVColorRGB("col0006", 255.0f, 255.0f, 255.0f);
                } else {
                    mMatchBase->SetVColorRGB("col0006", 100.0f, 100.0f, 100.0f);
                }
                if (mPrevState == STATE_DISCONNECT) {
                    if (cursor == 1 && !mHasFriend) {
                        mCursor = 0;
                    } else {
                        mCursor = cursor;
                    }
                }
            }
            wchar_t text[64] = {0};
            atn::net::UserData* user = lbl_8087F628->GetUserData();
            int exp = user->GetSetting()->mExp;
            mProfile->GetVars().SetVariableString("string0027(2)(1)", user->GetName());
            atn::swprintf(text, L"%d", exp);
            mProfile->GetVars().SetVariableString("string0008(1)(1)", text);
            mProfile->GetVars().SetVariableString("string0007(1)(1)", lbl_8087F610->fn_804FA890(exp));
            lbl_8087F5A0->fn_804B47E0(-1, 0);
            if (lbl_8087F5C4 != 0) {
                lbl_8087F5C4->DeleteTask();
            }
            if (lbl_8087F5D4 != 0) {
                lbl_8087F5D4->DeleteTask();
            }
            break;
        }
        case STATE_GAME:
            FitCursor(mGameBase, "cmd01", "cursorPos1(1)");
            FitCursor(mGameBase, "string0006(1)", "pos0003(1)");
            FitCursor(mGameBase, "string0004", "cursorPos3");
            atn::D2A_Task::Play(mGameBase, 1.0f, 0);
            atn::D2A_Task::Play(mGameLogo, 1.0f, 0);
            for (unsigned int i = 0; i < FRIEND_ICON_NUM; i++) {
                atn::D2A_Task::Play(mFriendOn[i], 1.0f, 1);
            }
            break;
        case STATE_MATCHING:
            atn::D2A_Task::Play(mConnect, 1.0f, 1);
            mConnect->GetVars().SetVariableString("cmd01", lbl_8087F86C->GetText(251));
            mConnect->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(251));
            atn::D2A_Task::Play(mInfoCancel, 1.0f, 0);
            fn_804B4150(mUnkC4);
            lbl_8087F610->fn_804DB478();
            mCancelTime = 0;
            break;
        case STATE_FRIEND_ROOM:
            fn_804BA350(lbl_8087F5B8, 1);
            lbl_8087F610->fn_804DC454(4);
            break;
        case STATE_LOBBY:
            if (lbl_8087F610 != 0) {
                D2AMpMenuLobby::fn_804BBBA0(this, mPrevState != STATE_PLAY, lbl_8087F610->mUnk544);
            } else {
                D2AMpMenuLobby::fn_804BBBA0(this, mPrevState != STATE_PLAY, 0);
            }
            fn_804C2FF8(this);
            break;
        case STATE_RANKING_LOAD:
            mUnkDC = 0;
            atn::D2A_Task::Play(mLoadRanking, 1.0f, 1);
            atn::D2A_Task::Play(mRankingBase, 1.0f, 0);
            atn::D2A_Task::Play(mRankingLogo, 1.0f, 0);
            atn::D2A_Task::Play(mScrollBar, 1.0f, 0);
            mRankingSelect->SetTimer(0.0f);
            mRankingSelect->GetVars().SetVariableString("conf_before", fn_80116FC0(0, 9000059));
            fn_804B3EFC(-1, 0, RANKING_ROW_NUM);
            if (mPrevState != STATE_RANKING) {
                mSideSelect->SetTimer(0.0f);
                atn::D2A_Task::Play(mSideSelect, 1.0f, 0);
            }
            break;
        case STATE_RANKING:
            atn::D2A_Task::Play(mInfoBack, 1.0f, 0);
            for (int i = 0; i < RANKING_ROW_NUM; i++) {
                atn::D2A_Task::Play(mRankingList[i], 1.0f, 0);
            }
            ReadRanking();
            break;
        case STATE_LOAD:
            atn::D2A_Task::Play(mConnect, 1.0f, 1);
            mConnect->GetVars().SetVariableString("cmd01", lbl_8087F86C->GetText(252));
            mConnect->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(252));
            break;
        case STATE_PLAY:
        case STATE_21:
            if (lbl_8087F5C4 != 0) {
                lbl_8087F5C4->DeleteTask();
            }
            mFade.Clear();
            break;
        case STATE_FADE_OUT:
            Slot6();
            mFade.Start(Fade::BLACK_OUT, 14);
            break;
        case STATE_CLOSE:
            if (lbl_8087F5C4 != 0) {
                lbl_8087F5C4->DeleteTask();
            }
            if (lbl_8087F5D4 != 0) {
                lbl_8087F5D4->DeleteTask();
            }
            ClearCursors();
            mFade.Clear();
            DrawScreen(-10000.0f, 0xFFFFFF);
            break;
        }
    }
}

void D2AMpMenu::Slot5() {}

void D2AMpMenu::Slot6() {}

void D2AMpMenu::fn_804B0A78() {
    switch (mPrevState) {
    case STATE_QUIT:
    case STATE_DISCONNECT:
        if (lbl_8087F610->mState != STATE_ERROR && lbl_8087F610->mState != -1) {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
        }
        lbl_8087F5A0->fn_804B4770(-1);
        break;
    case STATE_RANKING_LOAD:
        atn::D2A_Task::Stop(mConnect);
        break;
    case STATE_MATCH:
        if (mState != STATE_DISCONNECT) {
            atn::D2A_Task::Stop(mMatchBase);
            atn::D2A_Task::Stop(mMatchLogo);
            for (unsigned int i = 0; i < FRIEND_ICON_NUM; i++) {
                atn::D2A_Task::Stop(mFriendOn[i]);
            }
            lbl_8087F5A0->fn_804B4770(0);
        }
        mTab = 0;
        break;
    case STATE_MATCHING:
        atn::D2A_Task::Play(mConnect, 1.0f, 1);
        atn::D2A_Task::Play(mInfoCancel, -1.0f, 0);
        break;
    case STATE_SET_MESSAGE:
        if (lbl_8087F5EC != 0) {
            lbl_8087F5EC->DeleteTask();
        }
        break;
    case STATE_NAME:
        if (lbl_8087F860 != 0) {
            if (lbl_8087F860->mUnk25B8 != 0) {
                atn::net::UserData* user = lbl_8087F628->GetUserData();
                const wchar_t* name = lbl_8087F860->GetText();
                if (wcsncmp(user->GetName(), name, 8) != 0) {
                    fn_8050EFD0(user, name, 0);
                    user->GetSetting()->mExp = 0;
                    user->fn_8050EAEC();
                    fn_804F7EF4(user, 0x9F0);
                }
            }
            lbl_8087F860->DeleteTask();
        }
        break;
    case STATE_CONNECT:
        mConnect->SetTaskPause(1);
        mUnkDC = 1;
        break;
    case STATE_GAME:
        atn::D2A_Task::Stop(mGameBase);
        atn::D2A_Task::Stop(mGameLogo);
        for (unsigned int i = 0; i < FRIEND_ICON_NUM; i++) {
            atn::D2A_Task::Stop(mFriendOn[i]);
        }
        break;
    case STATE_FRIEND:
        lbl_8087F5B0->DeleteTask();
        atn::D2A_Task::Stop(mInfoBack);
        break;
    case STATE_RANKING:
        if (mState != STATE_RANKING_LOAD) {
            atn::D2A_Task::Stop(mRankingBase);
            atn::D2A_Task::Stop(mRankingLogo);
            atn::D2A_Task::Stop(mScrollBar);
            atn::D2A_Task::Stop(mRankingSelect);
            atn::D2A_Task::Stop(mInfoBack);
        }
        for (int i = 0; i < RANKING_ROW_NUM; i++) {
            atn::D2A_Task::Stop(mRankingList[i]);
        }
        mUnkDC = 0;
        lbl_8087F610->fn_804E4E78();
        break;
    case STATE_PLAY:
        MenuCommonTask::fn_804A29C4(this);
        lbl_8087F580->SetTaskPause(0);
        lbl_8087F580->fn_804A2F98();
        break;
    }
}

void D2AMpMenu::LoopExecute() {
    if (mSkip) {
        mSkip = 0;
        return;
    }
    switch (mState) {
    case STATE_TITLE:
        fn_804B12F8();
        break;
    case STATE_QUIT:
        if (!lbl_8087F588->IsClosed()) {
            if (fn_804AC79C(lbl_8087F588)) {
                fn_804AF520(STATE_FADE_OUT);
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804AF520(STATE_TITLE);
            }
        }
        break;
    case STATE_SET_MESSAGE:
        if (lbl_8087F5EC->GetState() == 8) {
            fn_804AF520(STATE_TITLE);
        } else if (lbl_8087F5EC->GetState() == 1) {
            atn::D2A_Task::Play(mInfoBack, 1.0f, 0);
        } else if (lbl_8087F5EC->GetState() == 7) {
            atn::D2A_Task::Play(mInfoBack, -1.0f, 0);
        }
        break;
    case STATE_NAME:
        fn_804B2934();
        break;
    case STATE_FRIEND:
        if (lbl_8087F5B0->mUnk2BC == 6) {
            fn_804AF520(mPrevState);
        }
        break;
    case STATE_DISCONNECT:
        if (!lbl_8087F588->IsClosed()) {
            if (fn_804AC79C(lbl_8087F588)) {
                ClearCursors();
                fn_804AF520(STATE_TITLE);
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804AF520(STATE_MATCH);
            }
        }
        break;
    case STATE_MATCH:
        fn_804B1528();
        break;
    case STATE_PLAY:
        if (Config::instance_->GetKeyInput().fn_801231D0(52) && lbl_8087F610->fn_804EA524() && lbl_8087F5D4 != 0 &&
            lbl_8087F5D4->fn_804D65B0() && (lbl_8087F610->mState != MP::STATE_PLAY || lbl_8087F610->GetUnk50C() == 0)) {
            fn_80117228(10);
            fn_804C35F0(lbl_8087F5D4, 1);
        }
        break;
    case STATE_RANKING_LOAD:
        fn_804B1C88();
        break;
    case STATE_RANKING:
        fn_804B1E48();
        break;
    case STATE_GAME:
        fn_804B274C();
        break;
    case STATE_FRIEND_ROOM:
        if (lbl_8087F5B8->mUnk88 == 5 && lbl_8087F5B8->mUnkA0 != 0) {
            fn_804BA350(lbl_8087F5B8, 6);
            fn_804AF520(STATE_GAME);
        }
        break;
    case STATE_LOBBY:
        if (lbl_8087F5C4->GetState() == 9 && !lbl_8087F5C4->IsMapDecided()) {
            if (lbl_8087F5C4 != 0) {
                lbl_8087F5C4->DeleteTask();
            }
            if (lbl_8087F610->fn_804EAA54() == 1) {
                fn_804AF520(STATE_FRIEND_ROOM);
            } else {
                fn_804AF520(STATE_GAME);
            }
        }
        break;
    case STATE_FADE_OUT:
        if (mFade.IsEnd()) {
            fn_804AF520(STATE_END);
        }
        break;
    }
    mFade.Update();
}

// Moves the cursor: 1 for the A button, 2 for B.
int D2AMpMenu::GetInput(int count) {
    atn::Pad* pad = atn::Pad::GetInstance();
    int result = 0;
    fn_804A436C(&mCursor, count, count, 1, 3);
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        fn_80117228(1);
        result = 1;
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        result = 2;
    }
    return result;
}

void D2AMpMenu::fn_804B12F8() {
    if (mFade.IsActive()) {
        if (mFade.IsEnd()) {
            mFade.Clear();
        }
        return;
    }
    if (!lbl_8087F588->IsClosed()) {
        if (fn_804AC734(lbl_8087F588)) {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            atn::D2A_Task::Play(mTitleBase, 1.0f, 0);
            atn::D2A_Task::Play(mTitleLogo, 1.0f, 0);
        } else {
            return;
        }
    }
    if (lbl_8087F628->GetNetThread()->GetIdle() == 1) {
        int input = GetInput(5);
        if (input == 1) {
            if (mCursor == 0) {
                fn_804AF520(STATE_CONNECT);
            } else if (mCursor == 1) {
                fn_804AF520(STATE_SET_MESSAGE);
            } else if (mCursor == 2) {
                fn_804AF520(STATE_NAME);
            } else if (mCursor == 3) {
                fn_804AF520(STATE_FRIEND);
            } else if (mCursor == 4) {
                fn_804AF520(STATE_QUIT);
            }
        } else if (input == 2) {
            fn_804AF520(STATE_QUIT);
        }
    }
}

void D2AMpMenu::fn_804B1528() {
    if (!lbl_8087F588->IsClosed()) {
        if (fn_804AC734(lbl_8087F588)) {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            FitCursor(mMatchBase, "cmd01", "cursorPos1(1)");
            FitCursor(mMatchBase, "string0006(1)", "pos0003(1)");
            FitCursor(mMatchBase, "string0001(1)", "pos0007(1)");
            FitCursor(mMatchBase, "string0010(1)", "pos0008(1)");
            FitCursor(mMatchBase, "string0004", "cursorPos3");
            atn::D2A_Task::Play(mMatchBase, 1.0f, 0);
            atn::D2A_Task::Play(mMatchLogo, 1.0f, 0);
            for (unsigned int i = 0; i < FRIEND_ICON_NUM; i++) {
                atn::D2A_Task::Play(mFriendOn[i], 1.0f, 1);
            }
            atn::d2a::VarString* title = mProfile->GetVars().GetVariableString("string0001(1)(1)");
            float width =
                atn::Font::instance_->GetFontSizeUnicode(16.0f, title->GetValue(0, 0).c_str(), true, 1, 0.0f);
            atn::d2a::VarPos* pos = mProfile->GetVars().fn_801FEC08("pos0001");
            width += pos->GetValue(0, 0);
            mProfile->GetVars().SetVariablePos("pos0008(2)", width, 0);
            atn::D2A_Task::Play(mProfile, 1.0f, 0);
            lbl_8087F5A0->fn_804B4678(0, 1.0f, 0);
            lbl_8087F5A0->fn_804B4700(0);
            mHasFriend = lbl_8087F628->GetUserData()->fn_8050F5AC(0) != -1;
            if (mHasFriend) {
                mMatchBase->SetVColorRGB("col0006", 255.0f, 255.0f, 255.0f);
            } else {
                mMatchBase->SetVColorRGB("col0006", 100.0f, 100.0f, 100.0f);
            }
        } else {
            return;
        }
    }
    if (mCursor == 1 && !mHasFriend) {
        mCursor = 0;
    }
    atn::Pad* pad = atn::Pad::GetInstance();
    do {
        fn_804A436C(&mCursor, 5, 5, 1, 3);
    } while (mCursor == 1 && !mHasFriend);
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        fn_80117228(1);
        if (mCursor == 0) {
            lbl_8087F610->fn_804EAA60(0);
            fn_804AF520(STATE_GAME);
        } else if (mCursor == 1) {
            lbl_8087F610->fn_804EAA60(1);
            fn_804AF520(STATE_GAME);
        } else if (mCursor == 2) {
            fn_804AF520(STATE_RANKING_LOAD);
        } else if (mCursor == 3) {
            fn_804AF520(STATE_FRIEND);
        } else if (mCursor == 4) {
            fn_804AF520(STATE_DISCONNECT);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        fn_804AF520(STATE_DISCONNECT);
    }
}

void D2AMpMenu::fn_804B1C88() {
    // The arrows of the ranking flash after they were used.
    for (int i = 0; i < 2; i++) {
        if (mArrowTimes[i] != -1) {
            int level;
            if (mArrowTimes[i] <= 5) {
                level = mArrowTimes[i] * 30;
            } else {
                level = 150 - (mArrowTimes[i] - 5) * 30;
            }
            unsigned int color = 0xFF000000 | (level & 0xFF) << 16 | (level & 0xFF) << 8 | (level & 0xFF);
            if (i == 0) {
                mSideSelect->SetVColor("col0101(1)", color);
            } else if (i == 1) {
                mSideSelect->SetVColor("col0102(1)", color);
            }
            mArrowTimes[i]++;
            if (mArrowTimes[i] > 10) {
                mArrowTimes[i] = -1;
            }
        } else {
            if (i == 0) {
                mSideSelect->SetVColor("col0101(1)", 0xFF000000);
            } else if (i == 1) {
                mSideSelect->SetVColor("col0102(1)", 0xFF000000);
            }
        }
    }
    if (mUnkDC == 0) {
        mUnkDC = lbl_8087F610->fn_804E4DD8(mTab, mUnkE0 != 0);
        mUnkE0 = 0;
        if (mUnkDC == 0) {
            fn_804AF520(STATE_RANKING);
            lbl_8087F610->SetState(42);
        }
        atn::D2ARect rect = mRankingBase->GetRect("sb_null_0003(1)");
        rect.mField0C = 1.0f;
        mScrollBar->fn_801F4728("basePos", rect);
        mScrollBar->GetVars().SetVariableFloat("s_hightMax", 170.0f);
    }
}

void D2AMpMenu::fn_804B1E48() {
    char name[64] = {0};
    atn::D2ARect rect;
    atn::Pad* pad = atn::Pad::GetInstance();
    for (int i = 0; i < RANKING_ROW_NUM; i++) {
        sprintf(name, "ranking_list%02d", i + 1);
        rect = mRankingBase->GetRect(name);
        mRankingList[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
    }
    int input = GetInput(1);
    if (input == 1) {
        fn_804AF520(STATE_MATCH);
    } else if (input == 2) {
        fn_804AF520(STATE_MATCH);
    }
    // The arrows of the ranking flash after they were used.
    for (int i = 0; i < 2; i++) {
        if (mArrowTimes[i] != -1) {
            int level;
            if (mArrowTimes[i] <= 5) {
                level = mArrowTimes[i] * 30;
            } else {
                level = 150 - (mArrowTimes[i] - 5) * 30;
            }
            unsigned int color = 0xFF000000 | (level & 0xFF) << 16 | (level & 0xFF) << 8 | (level & 0xFF);
            if (i == 0) {
                mSideSelect->SetVColor("col0101(1)", color);
            } else if (i == 1) {
                mSideSelect->SetVColor("col0102(1)", color);
            }
            mArrowTimes[i]++;
            if (mArrowTimes[i] > 10) {
                mArrowTimes[i] = -1;
            }
        } else {
            if (i == 0) {
                mSideSelect->SetVColor("col0101(1)", 0xFF000000);
            } else if (i == 1) {
                mSideSelect->SetVColor("col0102(1)", 0xFF000000);
            }
        }
    }

    int tab = mTab;
    bool changed = false;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_23) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
        mArrowTimes[0] = 0;
        if (--mTab < 0) {
            mTab = RANKING_TAB_NUM - 1;
        }
        changed = true;
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_24) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
        mTab++;
        mArrowTimes[1] = 0;
        if (mTab > RANKING_TAB_NUM - 1) {
            mTab = 0;
        }
        changed = true;
    }
    if (changed) {
        fn_80117228(3);
        if (lbl_8087F5A4->fn_8050C844(mTab)) {
            fn_804AF520(STATE_RANKING_LOAD);
        } else {
            mUnkDC = 0;
            fn_804B3EFC(-1, 0, RANKING_ROW_NUM);
            ReadRanking();
        }
        fn_804B3C78(tab, mTab, 1);
    } else {
        int top = mRankings[mTab]->mTop;
        if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
            if (--mRankings[mTab]->mTop < 0) {
                mRankings[mTab]->mTop = 0;
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
            if (mRankings[mTab]->IsValid(mRankings[mTab]->mTop + RANKING_ROW_NUM) == true) {
                mRankings[mTab]->mTop++;
            }
        }
        if (top != mRankings[mTab]->mTop) {
            fn_804B3EFC(mTab, mRankings[mTab]->mTop, RANKING_ROW_NUM);
            fn_80117228(3);
        }
    }

    for (int i = 0; i < RANKING_ROW_NUM; i++) {
        if (i != mOwnRow && mRankingList[i]->GetTimer() >= 11.0f) {
            mRankingList[i]->SetTimerStep(0.0f);
            mRankingList[i]->SetTimer(11.0f);
        }
    }
    rect = mRankingBase->GetRect("sb_null_0003(1)");
    rect.mField0C = 1.0f;
    mScrollBar->fn_801F4728("basePos", rect);
    mScrollBar->GetVars().SetVariableFloat("s_hightMax", 170.0f);
}

void D2AMpMenu::SetMode(int mode, int gameMode) {
    mUnkC4 = mode;
    lbl_8087F610->mMode540 = gameMode;
    if (lbl_8087F628 != 0) {
        unsigned char* session = lbl_8087F628->GetSessionMode();
        if (session != 0) {
            session[0] = lbl_8087F610->fn_804EAA54();
            session[1] = lbl_8087F610->mMode540;
            lbl_8087F628->SetSessionMode(session);
        }
    }
}

void D2AMpMenu::fn_804B274C() {
    int input = GetInput(3);
    if (input == 1) {
        int state = STATE_MATCHING;
        if (lbl_8087F610->fn_804EAA54() == 1) {
            state = STATE_FRIEND_ROOM;
        }
        if (mCursor == 0) {
            SetMode(3, GAME_MODE_PLAYER);
            fn_804AF520(state);
        } else if (mCursor == 1) {
            SetMode(2, GAME_MODE_RAID);
            fn_804AF520(state);
        } else if (mCursor == 2) {
            fn_804AF520(STATE_MATCH);
        }
    } else if (input == 2) {
        fn_804AF520(STATE_MATCH);
    }
}

void D2AMpMenu::fn_804B2934() {
    switch (mNameState) {
    case 0:
        if (!lbl_8087F588->IsClosed() && fn_804AC734(lbl_8087F588)) {
            ClearCursors();
            StartKeyboard();
            mUnkDC = 0;
            mNameState = 3;
        }
        break;
    case 1:
        if (!lbl_8087F588->IsClosed()) {
            if (fn_804AC79C(lbl_8087F588)) {
                fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 0);
                fn_804AD000(lbl_8087F588, lbl_8087F1E4->GetText(462), 0);
                fn_804ACD10(lbl_8087F588);
                mNameState = 2;
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804AF520(STATE_TITLE);
            }
        }
        break;
    case 2:
        if (!lbl_8087F588->IsClosed()) {
            if (fn_804AC79C(lbl_8087F588)) {
                ClearCursors();
                StartKeyboard();
                mUnkDC = 0;
                mNameState = 3;
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804AF520(STATE_TITLE);
            }
        }
        break;
    case 3:
        if (lbl_8087F860->mUnk25AC == 0) {
            mNameState = 1;
            fn_804AF520(STATE_TITLE);
        }
        break;
    }
}

// Shows the cursor of the menu and its help text.
void D2AMpMenu::DrawCursor(atn::D2A_Task* task) {
    if (lbl_8087F580 != 0 && lbl_8087F588->IsClosed()) {
        char name[64];
        sprintf(name, "top_cursor%d", mCursor + 1);
        atn::D2ARect rect = task->GetRect(name);
        lbl_8087F580->fn_804A53D4(static_cast<atn::D2A_Task*>(0), 0, &rect, 0);
        const wchar_t* text = fn_804B424C(mState, mCursor);
        if (wcscmp(text, L"") != 0) {
            lbl_8087F580->fn_804A3C24(text, 0);
        }
    }
}

inline void D2AMpMenu::Fade::Draw() {
    if (mType != 0) {
        int alpha = 255;
        if (mLength != 0) {
            alpha = 255 / mLength * mTime;
        }
        bool isFadeIn = mType == BLACK_IN || mType == WHITE_IN;
        if (isFadeIn) {
            alpha = 255 - alpha;
        }
        bool isBlack = mType == BLACK_IN || mType == BLACK_OUT;
        unsigned int color = isBlack ? 0 : 0xFFFFFF;
        DrawScreen(-10000.0f, color + (alpha << 24));
    }
}

void D2AMpMenu::Draw() {
    for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
        if (*it != 0) {
            (*it)->SetFlag4();
        }
    }
    switch (mState) {
    case STATE_TITLE:
        mTitleBase->ClearFlag4();
        mTitleLogo->ClearFlag4();
        if (lbl_8087F588->IsClosed()) {
            DrawCursor(mTitleBase);
        }
        break;
    case STATE_QUIT:
        lbl_8087F588->MeltTask();
        mTitleBase->ClearFlag4();
        mTitleLogo->ClearFlag4();
        if (lbl_8087F588->IsClosed()) {
            DrawCursor(mTitleBase);
        }
        break;
    case STATE_SET_MESSAGE:
        if (lbl_8087F5EC != 0) {
            mInfoBack->ClearFlag4();
            if (lbl_8087F5EC->GetState() < 1 || lbl_8087F5EC->GetState() == 8) {
                DrawScreen(100.0f, 0x80000000);
            }
        }
        break;
    case STATE_NAME:
        lbl_8087F588->MeltTask();
        if (mNameState == 3) {
            if (lbl_8087F860->mUnk25AC == 1) {
                DrawScreen(100.0f, 0x80000000);
            }
        } else {
            mTitleBase->ClearFlag4();
            mTitleLogo->ClearFlag4();
            if (lbl_8087F588->IsClosed()) {
                DrawCursor(mTitleBase);
            }
        }
        break;
    case STATE_FRIEND:
        if (lbl_8087F5B0 != 0 && lbl_8087F5B0->mUnk2BC < 1) {
            DrawScreen(100.0f, 0x80000000);
        }
        if (lbl_8087F588->IsClosed()) {
            mInfoBack->ClearFlag4();
        }
        break;
    case STATE_DISCONNECT:
        lbl_8087F588->MeltTask();
        fn_804B3494();
        break;
    case STATE_MATCH:
        fn_804B3494();
        break;
    case STATE_RANKING:
        fn_804B3838();
        break;
    case STATE_RANKING_LOAD:
        mSideSelect->ClearFlag4();
        mLoadRanking->ClearFlag4();
        mRankingBase->ClearFlag4();
        mRankingLogo->ClearFlag4();
        mRankingSelect->ClearFlag4();
        fn_804A4738(mScrollBar, 0, 0, RANKING_ROW_NUM);
        mRankingBase->GetVars().SetVariableColor("col0005", 125.0f, 0);
        break;
    case STATE_MATCHING:
        mConnect->ClearFlag4();
        if (lbl_8087F628->GetNetThread()->GetCommand() == 8 || lbl_8087F628->GetNetThread()->GetIdle() == 1) {
            if (!lbl_8087F610->fn_804D6650()) {
                if (lbl_8087F628->GetByteC0() == 1) {
                    mCancelTime++;
                } else {
                    mCancelTime = 0;
                }
                if (mCancelTime < 30) {
                    mInfoCancel->ClearFlag4();
                }
            }
        }
        break;
    case STATE_GAME:
        fn_804B39F8();
        break;
    case STATE_LOBBY:
        if (lbl_8087F5C4 != 0 && lbl_8087F5C4->GetState() < 1) {
            DrawScreen(100.0f, 0x80000000);
        }
        break;
    case STATE_LOAD:
        mConnect->ClearFlag4();
        break;
    case STATE_CONNECT:
        if (mUnkDC != 0) {
            mConnect->ClearFlag4();
        } else {
            DrawScreen(100.0f, 0x80000000);
        }
        break;
    case STATE_FADE_OUT:
        mTitleBase->ClearFlag4();
        mTitleLogo->ClearFlag4();
        Slot6();
        break;
    case STATE_END:
        mTitleBase->ClearFlag4();
        mTitleLogo->ClearFlag4();
        break;
    case STATE_CLOSE:
        DrawScreen(100.0f, 0x80000000);
        break;
    }
    mFade.Draw();
}

void D2AMpMenu::fn_804B3494() {
    if (!lbl_8087F588->IsClosed() && mState != STATE_DISCONNECT) {
        DrawScreen(100.0f, 0x80000000);
        return;
    }
    atn::net::UserData* user = lbl_8087F628->GetUserData();
    mMatchBase->ClearFlag4();
    DrawCursor(mMatchBase);
    mMatchLogo->ClearFlag4();
    mProfile->ClearFlag4();
    lbl_8087F5A0->fn_804B4700(0);
    if (lbl_8087F628->IsConnected()) {
        for (int i = lbl_8087F628->GetUserData()->fn_8050F5AC(0); i != -1;
             i = lbl_8087F628->GetUserData()->fn_8050F668(0)) {
            if (lbl_8087F610->fn_804DCA50(i, 1) || lbl_8087F610->fn_804DCA50(i, 0) || lbl_8087F610->fn_804DCA50(i, 2)) {
                mFriendOn[0]->ClearFlag4();
                atn::D2ARect rect = mMatchBase->GetRect("friend_online");
                mFriendOn[0]->fn_801F4728("pos0009(1)", rect);
                break;
            }
        }
    }
    atn::D2ARect rect = mProfile->GetRect("rank_null");
    lbl_8087F5A0->fn_804B49C0(rect, 0);
    lbl_8087F5A0->fn_804B49E0(user->GetSetting()->mExp, 0);
    if (!lbl_8087F588->IsClosed()) {
        return;
    }
}

void D2AMpMenu::fn_804B3838() {
    if (mUnkDC != 0) {
        mSideSelect->ClearFlag4();
        mRankingBase->ClearFlag4();
        mRankingLogo->ClearFlag4();
        mRankingSelect->ClearFlag4();
        mScrollBar->ClearFlag4();
        mInfoBack->ClearFlag4();
        mRankingBase->GetVars().SetVariableColor("col0005", 125.0f, 0);
        for (int i = 0; i < RANKING_ROW_NUM; i++) {
            mRankingList[i]->ClearFlag4();
        }
        lbl_8087F580->fn_804A3C24(lbl_8087F86C->GetText(mTab + 173), 0);
        fn_804A4738(mScrollBar, mRankings[mTab]->mTop, mRankings[mTab]->mNum, RANKING_ROW_NUM);
    }
}

void D2AMpMenu::fn_804B39F8() {
    mGameBase->ClearFlag4();
    mGameLogo->ClearFlag4();
    DrawCursor(mGameBase);
    if (lbl_8087F610->fn_804EAA54() == 1) {
        if (lbl_8087F628->IsConnected()) {
            for (int i = lbl_8087F628->GetUserData()->fn_8050F5AC(0); i != -1;
                 i = lbl_8087F628->GetUserData()->fn_8050F668(0)) {
                if (lbl_8087F610->fn_804DCA50(i, 2)) {
                    mFriendOn[0]->ClearFlag4();
                    atn::D2ARect rect = mGameBase->GetRect("friend_online1");
                    mFriendOn[0]->fn_801F4728("pos0009(1)", rect);
                }
                if (lbl_8087F610->fn_804DCA50(i, 0)) {
                    mFriendOn[1]->ClearFlag4();
                    atn::D2ARect rect = mGameBase->GetRect("friend_online2");
                    mFriendOn[1]->fn_801F4728("pos0009(1)", rect);
                }
            }
        }
        mGameLogo->GetVars().SetVariableString("title", fn_80116FC0(0, 358));
    } else {
        mGameLogo->GetVars().SetVariableString("title", fn_80116FC0(0, 356));
    }
}

void D2AMpMenu::fn_804B3C78(int before, int after, int direction) {
    wchar_t beforeText[256] = {0};
    wchar_t afterText[256] = {0};

    if (before == 0) {
        atn::swprintf(beforeText, fn_80116FC0(0, 9000059));
    } else if (before == 2) {
        atn::swprintf(beforeText, fn_80116FC0(0, 9000060));
    } else if (before == 1) {
        atn::swprintf(beforeText, fn_80116FC0(0, 9000151));
    }
    if (after == 0) {
        atn::swprintf(afterText, fn_80116FC0(0, 9000059));
    } else if (after == 2) {
        atn::swprintf(afterText, fn_80116FC0(0, 9000060));
    } else if (after == 1) {
        atn::swprintf(afterText, fn_80116FC0(0, 9000151));
    }
    if (direction == 0) {
        mRankingSelect->GetVars().SetVariableString("conf_before", beforeText);
        mRankingSelect->GetVars().SetVariableString("conf_after(1)", afterText);
        mRankingSelect->SetTimer(0.0f);
        atn::D2A_Task::Play(mRankingSelect, 1.0f, 0);
    } else {
        mRankingSelect->GetVars().SetVariableString("conf_before", afterText);
        mRankingSelect->GetVars().SetVariableString("conf_after(1)", beforeText);
        mRankingSelect->SetTimer(10.0f);
        atn::D2A_Task::Play(mRankingSelect, -1.0f, 0);
    }
}

void D2AMpMenu::fn_804B3EFC(int tab, int top, int num) {
    mOwnRow = -1;
    int row = 0;
    for (int i = top; i < top + num; i++, row++) {
        if (tab >= 0 && mRankings[tab]->getEntry(i)->mValid) {
            RANKING_ENTRY* entry = mRankings[tab]->getEntry(i);
            mRankingList[row]->fn_801F4CB4("string0006(1)", entry->mPlace, 0);
            mRankingList[row]->GetVars().SetVariableString("string0028(1)", entry->mName);
            mRankingList[row]->GetVars().SetVariableString("string0029(1)", lbl_8087F610->fn_804FA8EC(entry->mScore));
            mRankingList[row]->fn_801F4CB4("string0027(1)", entry->mScore, 0);
            atn::D2A_Task::Play(mRankingList[row], 1.0f, 0);
            if (entry->mPlayer == lbl_8087F628->GetUnkE38()) {
                mOwnRow = row;
            }
        } else {
            mRankingList[row]->fn_801F4CB4("string0006(1)", i + 1, 0);
            mRankingList[row]->GetVars().SetVariableString("string0028(1)", L"");
            mRankingList[row]->GetVars().SetVariableString("string0029(1)", L"");
            mRankingList[row]->GetVars().SetVariableString("string0027(1)", L"");
            atn::D2A_Task::Stop(mRankingList[row]);
        }
    }
}

void D2AMpMenu::fn_804B4150(int mode) {
    lbl_8087F610->fn_804EA760(-1, 1);
    if (mode == 3) {
        lbl_8087F610->mMode540 = GAME_MODE_PLAYER;
        lbl_8087F610->fn_804EA538(9, 1);
        lbl_8087F610->fn_804EAA6C(8);
        lbl_8087F610->fn_804EA6B4(8, 1);
        lbl_8087F610->fn_804EA814(0, 1);
        lbl_8087F610->fn_804EA60C(300, 1);
    } else if (mode == 2) {
        lbl_8087F610->mMode540 = GAME_MODE_RAID;
        lbl_8087F610->fn_804EA538(5, 1);
        lbl_8087F610->fn_804EAA6C(8);
        lbl_8087F610->fn_804EA6B4(8, 1);
        lbl_8087F610->fn_804EA814(1, 1);
        lbl_8087F610->fn_804EA60C(-1, 1);
    }
}

const wchar_t* D2AMpMenu::fn_804B424C(int state, int cursor) {
    int first = 0;
    if (state == STATE_TITLE && cursor == 4) {
        return L"";
    }
    if (state == STATE_MATCH && cursor == 4) {
        return L"";
    }
    if (state == STATE_GAME && cursor == 2) {
        return L"";
    }
    if (state == STATE_TITLE) {
        first = 0;
    } else if (state == STATE_MATCH) {
        first = 4;
    } else if (state == STATE_GAME) {
        first = 8;
    }
    return lbl_8087F86C->GetText(first + cursor + 163);
}

D2AMpMenuRankMark* D2AMpMenuRankMark::Create(atn::Task* parent) {
    if (lbl_8087F5A0 == 0) {
        lbl_8087F5A0 = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuRankMark(parent);
    }
    return lbl_8087F5A0;
}

D2AMpMenuRankMark::D2AMpMenuRankMark(atn::Task* parent) : atn::Task(parent) {
    for (int i = 0; i < MARK_NUM; i++) {
        mMarks[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_rank_mark.d2a", 0);
        mMarks[i]->SetTaskPause(1);
    }
    mTable.VFunc01(sRankMarkTable);
}

D2AMpMenuRankMark::~D2AMpMenuRankMark() {
    if (lbl_8087F5A0 != 0) {
        lbl_8087F5A0 = 0;
    }
}

bool D2AMpMenuRankMark::Query() {
    if (IsChildTaskAllQueried() && !mTable.IsLoading()) {
        fn_804B4400();
        return true;
    }
    return false;
}

void D2AMpMenuRankMark::fn_804B4400() {
    int i;
    int num = 0;
    atn::Csv csv(mTable.GetBuffer(), mTable.GetSize());
    const char* cell = csv.GetNextCell();
    do {
        int red = atoi(cell);
        int green = atoi(csv.GetNextCell());
        int blue = atoi(csv.GetNextCell());
        const char* part = csv.GetNextCell();
        if (strcmp(part, "base") == 0) {
            mColors[num].mBase = (red & 0xFF) << 16 | (green & 0xFF) << 8 | (blue & 0xFF);
        } else if (strcmp(part, "pattern") == 0) {
            mColors[num].mPattern = (red & 0xFF) << 16 | (green & 0xFF) << 8 | (blue & 0xFF);
        } else if (strcmp(part, "sword") == 0) {
            mColors[num].mSword = (red & 0xFF) << 16 | (green & 0xFF) << 8 | (blue & 0xFF);
            num++;
        }
        csv.NextLine();
    } while (num < COLOR_NUM && strcmp(cell = csv.GetNextCell(), "rank_num") != 0);

    i = 0;
    int count = atoi(csv.GetNextCell());
    mRanks.Create(count, MEMORY_TAG_0);
    while (csv.NextLine()) {
        Rank& rank = mRanks[i];
        rank.mColor = atoi(csv.GetNextCell());
        rank.mPattern = atoi(csv.GetNextCell());
        rank.mSword = atoi(csv.GetNextCell());
        rank.mDrawNum = atoi(csv.GetNextCell());
        i++;
        if (i >= count) {
            break;
        }
    }
}

void D2AMpMenuRankMark::fn_804B4678(int index, float step, int loop) {
    for (int i = 0; i < MARK_NUM; i++) {
        if (index == -1 || i == index) {
            atn::D2A_Task::Play(mMarks[i], step, loop);
        }
    }
}

void D2AMpMenuRankMark::fn_804B4700(int index) {
    for (int i = 0; i < MARK_NUM; i++) {
        if (index == -1 || i == index) {
            mMarks[i]->ClearFlag4();
        }
    }
}

void D2AMpMenuRankMark::fn_804B4770(int index) {
    for (int i = 0; i < MARK_NUM; i++) {
        if (index == -1 || i == index) {
            mMarks[i]->SetFlag4();
        }
    }
}

void D2AMpMenuRankMark::fn_804B47E0(int exp, int index) {
    if (exp < 0) {
        exp = lbl_8087F628->GetUserData()->GetSetting()->mExp;
    }
    unsigned int rank = lbl_8087F610->mRankMarkTable.fn_805075C8(exp)->mNo;
    char name[64] = {0};
    if (index > MARK_NUM) {
        index = MARK_NUM;
    }
    if (rank >= mRanks.size()) {
        rank = mRanks.size() - 1;
    }
    mMarks[index]->GetVars().SetVariableFloat("patternIndex", mRanks[rank].mPattern);
    mMarks[index]->GetVars().SetVariableFloat("swordIndex", mRanks[rank].mSword + 3);
    for (int i = 0; i < 4; i++) {
        sprintf(name, "drawFlg%d", i + 1);
        if (i < mRanks[rank].mDrawNum) {
            mMarks[index]->GetVars().SetVariableFloat(name, 1.0f);
        } else {
            mMarks[index]->GetVars().SetVariableFloat(name, 0.0f);
        }
    }
}

void D2AMpMenuRankMark::fn_804B49C0(atn::D2ARect rect, int index) {
    mMarks[index]->fn_801F4728("pos0026(1)", rect);
}

void D2AMpMenuRankMark::fn_804B49E0(int exp, int index) {
    unsigned int rank = lbl_8087F610->mRankMarkTable.fn_805075C8(exp)->mNo;
    if (rank >= mRanks.size()) {
        rank = mRanks.size() - 1;
    }
    int color = mRanks[rank].mColor;
    mMarks[index]->SetVColor("col0009(1)(1)", mColors[color].mBase);
    mMarks[index]->SetVColor("col0021(1)(1)", mColors[color].mPattern);
    mMarks[index]->SetVColor("col1", mColors[color].mSword);
    mMarks[index]->SetVColor("col2", mColors[color].mSword);
    mMarks[index]->SetVColor("col3", mColors[color].mSword);
    mMarks[index]->SetVColor("col4", mColors[color].mSword);
}

}  // namespace MP

MP::D2AMpMenu* lbl_8087F59C;
MP::D2AMpMenuRankMark* lbl_8087F5A0;
MP::Ranking* lbl_8087F5A4;
