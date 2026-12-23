#include "MP/D2AMpMenuFriendRoom.h"

#include <stdio.h>
#include <wchar.h>

#include "MP/D2ACommonDialog.h"
#include "MP/D2AMpMenu.h"
#include "MP/D2AMpMenuLobby.h"
#include "MP/D2AMpMenuMessageList.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/D2ARect.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "std/basic_string.h"

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
// MP::D2ACommonDialog
int fn_804AC734(MP::D2ACommonDialog* dialog);
void fn_804ACAF8(MP::D2ACommonDialog* dialog);
void fn_804ACDBC(MP::D2ACommonDialog* dialog);
}

namespace MP {

D2AMpMenuFriendRoom* D2AMpMenuFriendRoom::fn_804B9D44(atn::Task* parent) {
    if (lbl_8087F5B8 == 0) {
        lbl_8087F5B8 = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuFriendRoom(parent);
    }
    return lbl_8087F5B8;
}

D2AMpMenuFriendRoom::D2AMpMenuFriendRoom(atn::Task* parent)
    : atn::Task(parent),
      mState(STATE_NONE),
      mPrevState(STATE_NONE),
      mTop(0),
      mCanceled(0),
      mUnkA4(0),
      mUnkA8(0),
      mCursor(0),
      mRoomNum(0),
      mUpdateTime(0) {
    mLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_groupselect_logo.d2a", 0);
    mLayouts.push_back(mLogo);
    mBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_groupselect_base.d2a", 0);
    mLayouts.push_back(mBase);
    mConnect = atn::D2A_Task::SetTask(this, "/data/d2anime/online_connect_base.d2a", 0);
    mLayouts.push_back(mConnect);
    mInfoBack = atn::D2A_Task::SetTask(this, "/data/d2anime/online_info_back.d2a", 0);
    mLayouts.push_back(mInfoBack);
    mInfoCancel = atn::D2A_Task::SetTask(this, "/data/d2anime/online_info_cancel.d2a", 0);
    mLayouts.push_back(mInfoCancel);
    for (int i = 0; i < ROW_NUM; i++) {
        mList[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_groupselect_list.d2a", 0);
        mLayouts.push_back(mList[i]);
    }
    mScrollBar = atn::D2A_Task::SetTask(this, "/data/d2anime/scroll_bar.d2a", 0);
    mLayouts.push_back(mScrollBar);
    mLayouts.SetTaskPause(1);
}

D2AMpMenuFriendRoom::~D2AMpMenuFriendRoom() {
    mLayouts.clear();
    if (lbl_8087F5B8 != 0) {
        lbl_8087F5B8 = 0;
    }
}

bool D2AMpMenuFriendRoom::Query() {
    if (IsChildTaskAllQueried()) {
        mCanceled = 0;
        fn_804BA350(STATE_WAIT);
        mLayouts.SetTaskPause(0);
        mScrollBar->SetFlag4();
        mInfoBack->SetFlag4();
        mInfoBack->GetVars().SetVariablePos("pos0007", -110.0f, 4);
        mInfoBack->GetVars().SetVariablePos("pos0017", -110.0f, 4);
        atn::d2a::VarString* text = mInfoBack->GetVars().GetVariableString("string0007(1)");
        if (text != 0) {
            float width = atn::Font::instance_->GetFontSizeUnicode(16.0f, text->GetValue(0, 0).c_str(), true, 1, 0.0f);
            mInfoBack->GetVars().SetVariablePos("pos0017", 590.0f - width, 0);
        }
        mBase->GetVars().SetVariableString("string0001(1)", L"");
        mBase->GetVars().SetVariableString("string0002(1)", L"");
        return true;
    }
    return false;
}

// Ends the previous state.
inline void D2AMpMenuFriendRoom::LeaveState() {
    if (mPrevState == STATE_CONNECT || mPrevState == STATE_LIST) {
        atn::D2A_Task::Play(mLogo, -1.0f, 0);
        atn::D2A_Task::Play(mBase, -1.0f, 0);
        for (int i = 0; i < ROW_NUM; i++) {
            atn::D2A_Task::Play(mList[i], -1.0f, 0);
        }
        atn::D2A_Task::Play(mScrollBar, -1.0f, 0);
    }
}

void D2AMpMenuFriendRoom::fn_804BA350(int state) {
    if (mState != state && state >= 0) {
        mCursor = 0;
        mPrevState = mState;
        mState = state;
        LeaveState();
        switch (mState) {
        case STATE_START:
            Slot5();
            fn_804BB2CC(1);
            atn::D2A_Task::Play(mLogo, 1.0f, 0);
            atn::D2A_Task::Play(mBase, 1.0f, 0);
            for (int i = 0; i < ROW_NUM; i++) {
                atn::D2A_Task::Play(mList[i], 1.0f, 0);
            }
            atn::D2A_Task::Play(mInfoBack, 1.0f, 0);
            break;
        case STATE_LIST:
            atn::D2A_Task::Play(mScrollBar, 1.0f, 0);
            break;
        case STATE_CLOSE:
            Slot6();
            atn::D2A_Task::Stop(mInfoBack);
            break;
        case STATE_LOBBY:
            D2AMpMenuLobby::fn_804BBBA0(this, 1, lbl_8087F610->mUnk544);
            D2AMpMenuMessageList::fn_804C2FF8(this);
            atn::D2A_Task::Stop(mInfoBack);
            break;
        case STATE_CONNECT: {
            int text = 257;
            if (lbl_8087F628->IsOnline() == true) {
                text = 256;
            }
            atn::D2A_Task::Play(mConnect, 1.0f, 1);
            mConnect->GetVars().SetVariableString("cmd01", lbl_8087F86C->GetText(text));
            mConnect->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(text));
            atn::D2A_Task::Stop(mInfoBack);
            atn::D2A_Task::Play(mInfoCancel, 1.0f, 0);
            break;
        }
        case STATE_CONNECT_END:
            atn::D2A_Task::Stop(mConnect);
            mConnect->SetTaskPause(1);
            atn::D2A_Task::Stop(mInfoBack);
            atn::D2A_Task::Stop(mInfoCancel);
            break;
        }
    }
}

void D2AMpMenuFriendRoom::Slot5() {
}

void D2AMpMenuFriendRoom::Slot6() {
}

// Waits until the list has opened.
void D2AMpMenuFriendRoom::UpdateStart() {
    fn_804BB2CC(1);
    if (mBase->GetTimer() >= 10.0f) {
        fn_804BA350(STATE_LIST);
    }
    atn::D2ARect rect;
    rect = mBase->GetRect("sb_null_0001");
    rect.mField0C = 1.0f;
    mScrollBar->fn_801F4728("basePos", rect);
    mScrollBar->GetVars().SetVariableFloat("s_hightMax", 197.0f);
}

void D2AMpMenuFriendRoom::LoopExecute() {
    switch (mState) {
    case STATE_START:
        UpdateStart();
        break;
    case STATE_LIST:
        fn_804BA970();
        break;
    case STATE_CLOSE:
        if (mBase->GetTimer() <= 0.0f) {
            fn_804BA350(STATE_END);
        }
        break;
    }
}

// 1 for the A button, 2 for B.
inline int D2AMpMenuFriendRoom::GetInput(int count) {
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

void D2AMpMenuFriendRoom::fn_804BA970() {
    if (mUpdateTime > 0) {
        mUpdateTime--;
    } else {
        lbl_8087F610->fn_804DC85C();
        fn_804BB2CC(1);
        mUpdateTime = 150;
    }
    if (!lbl_8087F588->IsClosed()) {
        if (fn_804AC734(lbl_8087F588)) {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
        }
        return;
    }
    int cursor = mCursor;
    int top = mTop;
    int input = GetInput(0);
    atn::Pad* pad = atn::Pad::GetInstance();
    if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
        mCursor--;
        if (mTop != 0) {
            if (mCursor < 1) {
                mCursor = 1;
                mTop--;
                fn_804BB2CC(0);
            }
        } else if (mCursor < 0) {
            mCursor = 0;
        }
    }
    if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
        if (mCursor > 0) {
            int before = mTop;
            mTop = mTop - ROW_NUM > 0 ? mTop - ROW_NUM : 0;
            if (mTop != before) {
                int next = mCursor - (ROW_NUM - (before - mTop));
                mCursor = next > 1 ? next : 1;
            } else {
                mCursor = 1;
            }
            fn_804BB2CC(0);
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
        mCursor++;
        if (mCursor > ROW_NUM) {
            if (mTop + mCursor <= mRoomNum) {
                mTop++;
                fn_804BB2CC(0);
            }
            mCursor = mRoomNum > ROW_NUM ? ROW_NUM : mRoomNum;
        } else if (mCursor >= mRoomNum) {
            mCursor = mRoomNum;
        }
    }
    if ((pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) &&
        mCursor > 0) {
        if (mTop >= mRoomNum - ROW_NUM) {
            mCursor = mRoomNum < ROW_NUM ? mRoomNum : ROW_NUM;
        }
        if (mRoomNum > ROW_NUM) {
            int before = mTop;
            mTop = mTop + ROW_NUM < mRoomNum - ROW_NUM ? mTop + ROW_NUM : mRoomNum - ROW_NUM;
            if (mTop != before) {
                int next = mCursor + ROW_NUM - (mTop - before);
                mCursor = next < ROW_NUM ? next : ROW_NUM;
            } else {
                mCursor = ROW_NUM;
            }
        }
        fn_804BB2CC(0);
    }
    if (mCursor != cursor || top != mTop) {
        fn_80117228(3);
    }
    if (input == 1) {
        bool isStart = false;
        if (mCursor == 0) {
            lbl_8087F628->SetOnline(true);
            isStart = true;
            if (lbl_8087F610->mMode540 != GAME_MODE_RAID) {
                lbl_8087F59C->mUnkC4 = 3;
            }
        } else if (mCursor <= mFriends.size()) {
            atn::d2a::VarString* var = mList[mCursor - 1]->GetVariableString("string0027(1)");
            // The pointer refers to a string that is gone; the original does the same.
            const wchar_t* text = var->GetValue(0, 0).c_str();
            int num = lbl_8087F610->fn_804DC7C4(mFriends[mTop + mCursor - 1]);
            int max = lbl_8087F610->fn_804DC810(mFriends[mTop + mCursor - 1]);
            if (wcscmp(text, L"") != 0 && num < max) {
                lbl_8087F628->SetOnline(false);
                isStart = true;
                lbl_8087F628->SetUnkC214(mFriends[mTop + mCursor - 1]);
                if (lbl_8087F610->mMode540 != GAME_MODE_RAID) {
                    lbl_8087F59C->mUnkC4 = 3;
                }
            }
        }
        if (isStart == true) {
            lbl_8087F59C->fn_804B4150(lbl_8087F59C->mUnkC4);
            lbl_8087F610->fn_804DB478();
            fn_804BA350(STATE_CONNECT);
        }
    } else if (input == 2) {
        mCanceled = 1;
        fn_804BA350(STATE_CLOSE);
        lbl_8087F610->fn_804DC454(0);
    }
    atn::D2ARect rect;
    rect = mBase->GetRect("sb_null_0001");
    rect.mField0C = 1.0f;
    mScrollBar->fn_801F4728("basePos", rect);
    mScrollBar->GetVars().SetVariableFloat("s_hightMax", 197.0f);
}

void D2AMpMenuFriendRoom::Draw() {
    for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
        if (*it != 0) {
            (*it)->SetFlag4();
        }
    }
    switch (mState) {
    case STATE_START:
    case STATE_LIST:
        fn_804BB10C();
        break;
    case STATE_CLOSE:
    case STATE_END:
        Slot6();
        mLogo->ClearFlag4();
        mBase->ClearFlag4();
        mScrollBar->ClearFlag4();
        mBase->GetVars().SetVariableColor("col0005", 128.0f, 0);
        break;
    case STATE_CONNECT:
        mConnect->ClearFlag4();
        if ((lbl_8087F628->GetNetThread()->GetCommand() == 8 || lbl_8087F628->GetNetThread()->GetIdle() == 1) &&
            !lbl_8087F610->fn_804D6650()) {
            mInfoCancel->ClearFlag4();
        }
        break;
    }
}

void D2AMpMenuFriendRoom::fn_804BB10C() {
    if (lbl_8087F580 != 0) {
        if (lbl_8087F588->IsClosed()) {
            char name[64];
            sprintf(name, "cursor_%04d", mCursor + 1);
            atn::D2ARect rect = mBase->GetRect(name);
            lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
        }
        mLogo->ClearFlag4();
        mBase->ClearFlag4();
        for (int i = 0; i < ROW_NUM; i++) {
            mList[i]->ClearFlag4();
        }
        mScrollBar->ClearFlag4();
        mInfoBack->ClearFlag4();
        mBase->GetVars().SetVariableColor("col0005", 128.0f, 0);
        fn_804A4738(mScrollBar, mTop, mFriends.size(), ROW_NUM);
    }
}

inline void D2AMpMenuFriendRoom::ReadFriends() {
    mFriends.clear();
    atn::net::UserData* user = lbl_8087F628->GetUserData();
    for (int i = user->fn_8050F5AC(0); i != -1; i = user->fn_8050F668(0)) {
        if (user->fn_8050F86C(i) && lbl_8087F610->fn_804DC118(i) != -1) {
            mFriends.push_back(i);
        }
    }
}

void D2AMpMenuFriendRoom::fn_804BB2CC(int isUpdate) {
    if (isUpdate != 0) {
        ReadFriends();
        mRoomNum = 0;
        for (int i = 0; i < mFriends.size(); i++) {
            if (lbl_8087F610->fn_804DC118(mFriends[i]) >= 0) {
                mRoomNum++;
            }
        }
        if (mRoomNum > ROW_NUM) {
            if (mTop + ROW_NUM > mRoomNum) {
                mTop = mRoomNum - ROW_NUM > 0 ? mRoomNum - ROW_NUM : 0;
            }
        } else {
            mTop = 0;
        }
        if (mCursor > 0 && mTop + mCursor - 1 >= mRoomNum) {
            mCursor = mRoomNum - mTop > 0 ? mRoomNum - mTop : 0;
        }
    }

    char name[64] = {0};
    atn::D2ARect rect;
    int points[ROW_NUM] = {12, 20, 25, 30, 35, 40, 45, 50, 55, 61};
    wchar_t text[16];
    atn::net::UserData* user = lbl_8087F628->GetUserData();

    for (int i = 0; i < ROW_NUM; i++) {
        int index = i + mTop;
        sprintf(name, "null_00%02d(1)", points[i]);
        rect = mBase->GetRect(name);
        mList[i]->fn_801F4728("pos0030(1)(1)", rect);
        if (index < mFriends.size()) {
            int state = lbl_8087F610->fn_804DC118(mFriends[index]);
            float frame = 10.0f;
            if (state >= 0) {
                user->fn_8050F768(mFriends[index]);
                mList[i]->GetVars().SetVariableString("string0028(1)", user->fn_8050F728(mFriends[index]));
                int status;
                if (state == 1) {
                    int num = lbl_8087F610->fn_804DC7C4(mFriends[index]);
                    int max = lbl_8087F610->fn_804DC810(mFriends[index]);
                    if (num >= max) {
                        status = 291;
                    } else {
                        frame = 12.0f;
                        status = 284;
                    }
                } else if (state == 5) {
                    status = 291;
                } else {
                    status = state + 283;
                }
                mList[i]->GetVars().SetVariableString("string0006(1)", lbl_8087F86C->GetText(status));
            } else {
                mList[i]->GetVars().SetVariableString("string0028(1)", L"");
                mList[i]->GetVars().SetVariableString("string0006(1)", L"");
            }
            mList[i]->SetTimerStep(0.0f);
            mList[i]->SetTimer(frame);
            if (state == 1) {
                atn::swprintf(text, L"%d", lbl_8087F610->fn_804DC7C4(mFriends[index]));
                mList[i]->GetVars().SetVariableString("string0027(1)", text);
                atn::swprintf(text, L"/");
                mList[i]->GetVars().SetVariableString("string0010(1)", text);
                atn::swprintf(text, L"%d", lbl_8087F610->fn_804DC810(mFriends[index]));
                mList[i]->GetVars().SetVariableString("string0011(1)", text);
            } else {
                mList[i]->GetVars().SetVariableString("string0027(1)", L"");
                mList[i]->GetVars().SetVariableString("string0010(1)", L"");
                mList[i]->GetVars().SetVariableString("string0011(1)", L"");
            }
        } else {
            mList[i]->GetVars().SetVariableString("string0028(1)", L"");
            mList[i]->SetVString("string0006(1)", "");
            mList[i]->GetVars().SetVariableString("string0027(1)", L"");
            mList[i]->GetVars().SetVariableString("string0010(1)", L"");
            mList[i]->GetVars().SetVariableString("string0011(1)", L"");
            mList[i]->SetTimerStep(0.0f);
            mList[i]->SetTimer(0.0f);
        }
    }
}

void D2AMpMenuFriendRoom::fn_804BBB60() {
    mLayouts.SetFlag4();
    mState = STATE_QUIT;
}

}  // namespace MP

MP::D2AMpMenuFriendRoom* lbl_8087F5B8;
