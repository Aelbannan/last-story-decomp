#include "MP/D2AMpMenuFriend.h"

#include <stdio.h>

#include "Config.h"
#include "MP/D2ACommonDialog.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/D2ARect.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "std/basic_string.h"

int fn_804F7EF4(atn::net::UserData* list, int size);  // writes the user data to the file

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
std::wstring fn_8050F474(u64 key);                             // friend key as text
wchar_t* fn_8068B2A0(int value, wchar_t* text, int radix);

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
void fn_804AD1EC(MP::D2ACommonDialog* dialog, const wchar_t* text);
}

namespace MP {

D2AMpMenuFriend* D2AMpMenuFriend::fn_804B6988(atn::Task* parent) {
    if (lbl_8087F5B0 == 0) {
        lbl_8087F5B0 = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuFriend(parent);
    }
    return lbl_8087F5B0;
}

D2AMpMenuFriend::D2AMpMenuFriend(atn::Task* parent)
    : atn::Task(parent),
      mSaving(false),
      mState(STATE_NONE),
      mPrevState(STATE_NONE),
      mTop(0),
      mSkip(0),
      mUnk2D8(0),
      mUnk2DC(0),
      mCursor(0),
      mSelected(-1),
      mUpdateTime(0) {
    for (int i = 0; i < ARROW_NUM; i++) {
        mArrowTimes[i] = -1;
    }
    mLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friendlist_logo.d2a", 0);
    mLayouts.push_back(mLogo);
    mBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friendlist_base.d2a", 0);
    mLayouts.push_back(mBase);
    mMyself = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friendlist_list.d2a", 0);
    mLayouts.push_back(mMyself);
    for (int i = 0; i < ROW_NUM; i++) {
        mList[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friendlist_list.d2a", 0);
        mLayouts.push_back(mList[i]);
    }
    mInputBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friendlist_input_base.d2a", 0);
    mLayouts.push_back(mInputBase);
    mInputCursor = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friendlist_input2.d2a", 0);
    mLayouts.push_back(mInputCursor);
    for (int i = 0; i < DIGIT_NUM; i++) {
        mInputDigits[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friendlist_input1.d2a", 0);
        mLayouts.push_back(mInputDigits[i]);
        mDigits[i] = 0;
    }
    mScrollBar = atn::D2A_Task::SetTask(this, "/data/d2anime/scroll_bar.d2a", 0);
    mLayouts.push_back(mScrollBar);
    mLayouts.SetTaskPause(1);
}

D2AMpMenuFriend::~D2AMpMenuFriend() {
    mLayouts.clear();
    if (lbl_8087F5B0 != 0) {
        lbl_8087F5B0 = 0;
    }
}

bool D2AMpMenuFriend::Query() {
    if (IsChildTaskAllQueried()) {
        mLayouts.SetTaskPause(0);
        mScrollBar->SetFlag4();
        fn_804B6F08(STATE_START);
        if (lbl_8087F628->IsConnected()) {
            mBase->GetVars().SetVariableString("string0001(1)", L"");
            mBase->GetVars().SetVariableString("string0002(1)", L"");
        }
        return true;
    }
    return false;
}

inline void D2AMpMenuFriend::ReadFriends() {
    mFriends.clear();
    atn::net::UserData* user = lbl_8087F628->GetUserData();
    for (int i = user->fn_8050F5AC(0); i != -1; i = user->fn_8050F668(0)) {
        mFriends.push_back(i);
    }
}

// A friend without a name has a text instead.
static inline const wchar_t* GetNameText(const wchar_t* name) {
    if (name[0] == 0) {
        return lbl_8087F86C->GetText(290);
    }
    return name;
}

inline const wchar_t* D2AMpMenuFriend::GetFriendName(atn::net::UserData* user, int index) {
    if (user->fn_8050F86C(mFriends[index])) {
        return GetNameText(user->fn_8050F728(mFriends[index]));
    }
    return lbl_8087F86C->GetText(288);
}

void D2AMpMenuFriend::fn_804B6F08(int state) {
    if (mState != state && state >= 0) {
        int cursor = mCursor;
        mPrevState = mState;
        mCursor = 0;
        mState = state;
        fn_804B76F4();
        switch (mState) {
        case STATE_START:
            Slot5();
            ReadFriends();
            fn_804B9014();
            if (lbl_8087F628->GetUserData()->mKey == 0 && mPrevState != STATE_INPUT) {
                fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
                fn_804ACD10(lbl_8087F588);
                fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(247));
            }
            if (lbl_8087F628->IsConnected()) {
                mBase->GetVars().SetVariableColor("col0068", 153.0f, 1);
                mBase->GetVars().SetVariableColor("col0068", 153.0f, 2);
                mBase->GetVars().SetVariableColor("col0068", 153.0f, 3);
            }
            atn::D2A_Task::Play(mLogo, 1.0f, 0);
            atn::D2A_Task::Play(mBase, 1.0f, 0);
            atn::D2A_Task::Play(mMyself, 1.0f, 0);
            for (int i = 0; i < ROW_NUM; i++) {
                atn::D2A_Task::Play(mList[i], 1.0f, 0);
            }
            break;
        case STATE_LIST:
            mCursor = cursor;
            atn::D2A_Task::Play(mScrollBar, 1.0f, 0);
            break;
        case STATE_DELETE: {
            mSaving = false;
            fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 0);
            fn_804ACD10(lbl_8087F588);
            lbl_8087F588->FreezeTask();
            mCursor = cursor;
            mSelected = cursor;
            wchar_t text[256] = {0};
            atn::net::UserData* user = lbl_8087F628->GetUserData();
            int index = mSelected + mTop - 1;
            const wchar_t* name = GetFriendName(user, index);
            atn::swprintf(text, lbl_8087F86C->GetText(238), name);
            fn_804AD000(lbl_8087F588, text, 0);
            break;
        }
        case STATE_INPUT:
            mSaving = false;
            mDigit = 0;
            for (int i = 0; i < ARROW_NUM; i++) {
                mArrowTimes[i] = -1;
            }
            mInputCursor->GetVars().SetVariableColor("col0002(1)", 0.0f, 0);
            mInputCursor->GetVars().SetVariableColor("col0001(1)", 0.0f, 0);
            atn::D2A_Task::Play(mLogo, 1.0f, 0);
            atn::D2A_Task::Play(mInputBase, 1.0f, 0);
            atn::D2A_Task::Play(mInputCursor, 1.0f, 0);
            for (int i = 0; i < DIGIT_NUM; i++) {
                atn::D2A_Task::Play(mInputDigits[i], 1.0f, 0);
                mDigits[i] = 0;
            }
            atn::D2A_Task::Stop(mScrollBar);
            fn_804B9960();
            break;
        case STATE_CLOSE:
            fn_804B9694();
            mCloseFrame = 10;
            Slot6();
            break;
        }
    }
}

void D2AMpMenuFriend::Slot5() {
}

void D2AMpMenuFriend::Slot6() {
}

void D2AMpMenuFriend::fn_804B76F4() {
    switch (mPrevState) {
    case STATE_LIST:
        if (mState != STATE_DELETE) {
            atn::D2A_Task::Play(mLogo, -1.0f, 0);
            atn::D2A_Task::Play(mBase, -1.0f, 0);
            atn::D2A_Task::Play(mMyself, -1.0f, 0);
            for (int i = 0; i < ROW_NUM; i++) {
                atn::D2A_Task::Play(mList[i], -1.0f, 0);
            }
        }
        break;
    case STATE_DELETE:
        fn_804ACAF8(lbl_8087F588);
        fn_804ACDBC(lbl_8087F588);
        break;
    case STATE_INPUT:
        mDigit = 0;
        atn::D2A_Task::Play(mLogo, -1.0f, 0);
        atn::D2A_Task::Play(mInputBase, -1.0f, 0);
        atn::D2A_Task::Play(mInputCursor, -1.0f, 0);
        for (int i = 0; i < DIGIT_NUM; i++) {
            atn::D2A_Task::Play(mInputDigits[i], -1.0f, 0);
            mDigits[i] = 0;
        }
        break;
    }
}

void D2AMpMenuFriend::LoopExecute() {
    if (mSkip != 0) {
        mSkip = 0;
        return;
    }
    switch (mState) {
    case STATE_START:
        fn_804B6F08(STATE_LIST);
        mMyself->SetTimerStep(0.0f);
        fn_804B9694();
        mMyself->SetTimer(10.0f);
        break;
    case STATE_LIST:
        fn_804B79F4();
        break;
    case STATE_DELETE:
        fn_804B7F88();
        break;
    case STATE_INPUT:
        fn_804B83F4();
        break;
    case STATE_CLOSE:
        if (mBase->GetTimer() <= 0.0f) {
            fn_804B6F08(STATE_END);
        }
        break;
    }
}

// The cursor of the own line: 1 for the A button, 2 for B.
inline int D2AMpMenuFriend::GetInput(int count) {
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

void D2AMpMenuFriend::fn_804B79F4() {
    if (mUpdateTime > 0) {
        mUpdateTime--;
    } else {
        lbl_8087F610->fn_804DC85C();
        fn_804B9014();
        mUpdateTime = 150;
    }
    if (!lbl_8087F588->IsClosed()) {
        if (fn_804AC734(lbl_8087F588)) {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
        }
        return;
    }
    fn_804B9694();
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
                fn_804B9014();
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
                int next = mCursor - ROW_NUM - (before - mTop);
                mCursor = next > 1 ? next : 1;
            } else {
                mCursor = 1;
            }
            fn_804B9014();
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
        mCursor++;
        if (mCursor > ROW_NUM) {
            if (mTop + mCursor < mFriends.size() + 1) {
                mTop++;
                fn_804B9014();
            }
            mCursor = ROW_NUM;
        } else if (mCursor >= mFriends.size()) {
            mCursor = mFriends.size();
        }
    }
    if ((pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) &&
        mCursor > 0) {
        if (mTop >= (int)(mFriends.size() - ROW_NUM)) {
            mCursor = mFriends.size() < ROW_NUM ? mFriends.size() : ROW_NUM;
        }
        if (mFriends.size() > ROW_NUM) {
            int before = mTop;
            mTop = mTop + ROW_NUM < mFriends.size() - ROW_NUM ? mTop + ROW_NUM : mFriends.size() - ROW_NUM;
            if (mTop != before) {
                int next = mCursor + ROW_NUM - (mTop - before);
                mCursor = next < ROW_NUM ? next : ROW_NUM;
            } else {
                mCursor = ROW_NUM;
            }
        }
        fn_804B9014();
    }
    if (mCursor != cursor || top != mTop) {
        fn_80117228(3);
    }
    if (input == 1) {
        if (mCursor == 0) {
            if (lbl_8087F628->IsConnected()) {
                fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
                fn_804ACD10(lbl_8087F588);
                fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(246));
            } else if (lbl_8087F628->GetUserData()->IsFriendListFull()) {
                fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
                fn_804ACD10(lbl_8087F588);
                fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(234));
            } else {
                fn_804B6F08(STATE_INPUT);
            }
        }
    } else if (input == 2) {
        fn_804B6F08(STATE_CLOSE);
    }
    if (Config::instance_->mUnk48C.fn_801231D0(0x34) && mCursor != 0 && !lbl_8087F628->IsConnected()) {
        fn_80117228(1);
        fn_804B6F08(STATE_DELETE);
    }
    atn::D2ARect rect;
    rect = mBase->GetRect("sb_null_0001");
    rect.mField0C = 1.0f;
    mScrollBar->fn_801F4728("basePos", rect);
    mScrollBar->GetVars().SetVariableFloat("s_hightMax", 197.0f);
}

void D2AMpMenuFriend::fn_804B7F88() {
    if (!mSaving) {
        if (!lbl_8087F588->IsClosed()) {
            if (fn_804AC79C(lbl_8087F588)) {
                if (fn_804B9B68(mMessage) == true) {
                    mSaving = true;
                } else {
                    fn_804B6F08(STATE_LIST);
                }
                ReadFriends();
                if (mTop > 0 && mTop + ROW_NUM >= mFriends.size()) {
                    mTop = mFriends.size() - ROW_NUM > 0 ? mFriends.size() - ROW_NUM : 0;
                }
                fn_804B9014();
                fn_804A4738(mScrollBar, mTop, mFriends.size(), ROW_NUM);
                if (mFriends.empty()) {
                    mCursor = 0;
                } else if (mCursor > mFriends.size()) {
                    mCursor = mFriends.size();
                }
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804B6F08(STATE_LIST);
                mCursor = mSelected;
                mSelected = -1;
            }
        }
    } else if (mMessage[0] == 0 || lbl_8087F610->mSaveLoad == 0 || !lbl_8087F610->mSaveLoad->fn_8050284C()) {
        fn_80117228(12);
        fn_804B6F08(STATE_LIST);
        if (mMessage[0] != 0) {
            fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
            fn_804ACD10(lbl_8087F588);
            fn_804AD1EC(lbl_8087F588, mMessage);
        }
        mSaving = false;
    }
}

void D2AMpMenuFriend::fn_804B83F4() {
    if (!lbl_8087F588->IsClosed()) {
        if (fn_804AC734(lbl_8087F588)) {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            if (lbl_8087F628->GetUserData()->mUnkA04 == 0) {
                fn_804B6F08(STATE_START);
            }
        }
        return;
    }
    if (!mSaving) {
        atn::Pad* pad = atn::Pad::GetInstance();
        int digit = mDigit;
        if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
            mDigits[mDigit]++;
            if (mDigits[mDigit] > 9) {
                mDigits[mDigit] = 0;
            }
            mArrowTimes[0] = 0;
            fn_80117228(3);
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
            mDigits[mDigit]--;
            if (mDigits[mDigit] < 0) {
                mDigits[mDigit] = 9;
            }
            mArrowTimes[1] = 0;
            fn_80117228(3);
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
            if (--digit < 0) {
                digit = DIGIT_NUM - 1;
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
            if (++digit >= DIGIT_NUM) {
                digit = 0;
            }
        }
        if (digit != mDigit) {
            fn_80117228(3);
            mDigit = digit;
        }
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            u64 key = 0;
            for (int i = 0; i < DIGIT_NUM; i++) {
                key = key * 10 + mDigits[i];
            }
            lbl_8087F628->GetUserData()->fn_8050EBCC(key, 0);
            atn::net::UserData* user = lbl_8087F628->GetUserData();
            int result = user->mUnkA04;
            if (result == 0) {
                user->fn_8050EAEC();
                fn_804F7EF4(lbl_8087F628->GetUserData(), 0x9F0);
                mSaving = true;
                fn_804B9694();
                fn_80117228(1);
            } else {
                fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
                fn_804ACD10(lbl_8087F588);
                if (result == 3) {
                    fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(236));
                    fn_80117228(11);
                } else if (result == 1) {
                    fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(237));
                    fn_80117228(11);
                } else if (result == 2) {
                    fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(245));
                    fn_80117228(11);
                }
            }
        } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
            for (int i = 0; i < DIGIT_NUM; i++) {
                mDigits[i] = 0;
            }
            fn_80117228(2);
            fn_804B6F08(STATE_START);
        }
        fn_804B9960();
    } else if (lbl_8087F610->mSaveLoad == 0 || !lbl_8087F610->mSaveLoad->fn_8050284C()) {
        fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
        fn_804ACD10(lbl_8087F588);
        fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(235));
        fn_80117228(12);
        mSaving = false;
    }
    // The arrows of the digit flash after they were used.
    for (int i = 0; i < ARROW_NUM; i++) {
        if (mArrowTimes[i] != -1) {
            int level;
            if (mArrowTimes[i] <= 5) {
                level = mArrowTimes[i] * 51;
            } else {
                level = 255 - (mArrowTimes[i] - 5) * 51;
            }
            float color = level;
            if (i == 0) {
                mInputCursor->GetVars().SetVariableColor("col0002(1)", color, 0);
            } else if (i == 1) {
                mInputCursor->GetVars().SetVariableColor("col0001(1)", color, 0);
            }
            mArrowTimes[i]++;
            if (mArrowTimes[i] > 10) {
                mArrowTimes[i] = -1;
            }
        }
    }
}

void D2AMpMenuFriend::Draw() {
    mLayouts.SetFlag4();
    switch (mState) {
    case STATE_START:
    case STATE_LIST:
        fn_804B8C54();
        break;
    case STATE_DELETE:
        fn_804B8C54();
        lbl_8087F588->MeltTask();
        break;
    case STATE_INPUT:
        mLogo->ClearFlag4();
        mInputBase->ClearFlag4();
        for (int i = 0; i < DIGIT_NUM; i++) {
            mInputDigits[i]->ClearFlag4();
        }
        if (lbl_8087F588->IsClosed()) {
            mInputCursor->ClearFlag4();
        }
        break;
    case STATE_CLOSE:
    case STATE_END:
        Slot6();
        fn_804B8E14();
        break;
    }
}

void D2AMpMenuFriend::fn_804B8C54() {
    if (lbl_8087F580 != 0) {
        if (lbl_8087F588->IsClosed()) {
            char name[64];
            sprintf(name, "cursor_%04d", mCursor + 1);
            atn::D2ARect rect = mBase->GetRect(name);
            lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
        }
        mLogo->ClearFlag4();
        mBase->ClearFlag4();
        mMyself->ClearFlag4();
        for (int i = 0; i < ROW_NUM; i++) {
            mList[i]->ClearFlag4();
        }
        mScrollBar->ClearFlag4();
        mBase->GetVars().SetVariableColor("col0005", 128.0f, 0);
        fn_804A4738(mScrollBar, mTop, mFriends.size(), ROW_NUM);
    }
}

void D2AMpMenuFriend::fn_804B8E14() {
    mLogo->ClearFlag4();
    mBase->ClearFlag4();
    mMyself->ClearFlag4();
    for (int i = 0; i < ROW_NUM; i++) {
        mList[i]->ClearFlag4();
    }
    mBase->GetVars().SetVariableColor("col0005", 128.0f, 0);
    mCloseFrame--;
    for (int i = 0; i < ROW_NUM; i++) {
        int frame = mList[i]->GetTimer();
        if (frame == 12) {
            frame = 10;
        }
        if (frame > mCloseFrame && frame > 0) {
            mList[i]->SetTimer(frame - 1);
        }
    }
}

void D2AMpMenuFriend::fn_804B9014() {
    atn::net::UserData* user = lbl_8087F628->GetUserData();
    char name[64] = {0};
    atn::D2ARect rect;
    int points[ROW_NUM] = {12, 20, 25, 30, 35, 40, 45, 50, 55, 61};

    rect = mBase->GetRect("basePoint");
    mMyself->fn_801F4728("pos0030(1)", rect);
    mMyself->GetVars().SetVariableString("string0028(1)", user->GetName());
    u64 myKey = user->mKey;
    if (myKey != 0) {
        mMyself->fn_801F4CB4("code_first", myKey % 10000, -4);
        mMyself->fn_801F4CB4("code_second", myKey / 10000 % 10000, -4);
        mMyself->fn_801F4CB4("code_third", myKey / 10000 / 10000 % 10000, -4);
        mMyself->GetVars().SetVariableFloat("showError", 0.0f);
    } else {
        mMyself->GetVars().SetVariableFloat("showError", 1.0f);
    }
    const wchar_t* status = lbl_8087F610->mState == 7 ? lbl_8087F86C->GetText(283) : lbl_8087F86C->GetText(287);
    mMyself->GetVars().SetVariableString("string0027(1)", status);

    for (int i = 0; i < ROW_NUM; i++) {
        int index = i + mTop;
        sprintf(name, "null_00%02d(1)", points[i]);
        rect = mBase->GetRect(name);
        mList[i]->fn_801F4728("pos0030(1)", rect);
        if (index < mFriends.size()) {
            u64 key = user->fn_8050F768(mFriends[index]);
            if (!user->fn_8050F86C(mFriends[index])) {
                mList[i]->GetVars().SetVariableString("string0028(1)", lbl_8087F86C->GetText(288));
            } else {
                mList[i]->GetVars().SetVariableString("string0028(1)",
                                                      GetNameText(user->fn_8050F728(mFriends[index])));
            }
            mList[i]->GetVars().SetVariableFloat("showList", 1.0f);
            mList[i]->fn_801F4CB4("code_first", key % 10000, -4);
            mList[i]->fn_801F4CB4("code_second", key / 10000 % 10000, -4);
            mList[i]->fn_801F4CB4("code_third", key / 10000 / 10000 % 10000, -4);
            mList[i]->GetVars().SetVariableFloat("showError", 0.0f);
            if (lbl_8087F628->IsConnected()) {
                mList[i]->GetVars().SetVariableString("string0027(1)",
                                                      lbl_8087F86C->GetText(fn_804B988C(mFriends[index])));
            } else {
                mList[i]->GetVars().SetVariableString("string0027(1)", L"");
            }
        } else {
            mList[i]->GetVars().SetVariableFloat("showList", 0.0f);
            mList[i]->GetVars().SetVariableString("code_first", L"");
            mList[i]->GetVars().SetVariableString("code_second", L"");
            mList[i]->GetVars().SetVariableString("code_third", L"");
            mList[i]->GetVars().SetVariableString("string0028(1)", L"");
            mList[i]->GetVars().SetVariableString("string0027(1)", L"");
            mList[i]->SetTimerStep(0.0f);
            mList[i]->SetTimer(0.0f);
        }
    }
}

void D2AMpMenuFriend::fn_804B9694() {
    // Never read, but the original clears it.
    char name[64] = {0};
    atn::net::UserData* user = lbl_8087F628->GetUserData();

    for (int i = 0; i < ROW_NUM; i++) {
        int index = i + mTop;
        if (index >= mFriends.size()) {
            break;
        }
        user->fn_8050F7DC(mFriends[index]);
        int status = fn_804B988C(mFriends[index]);
        atn::D2A_Task::Play(mList[i], 0.0f, 1);
        if (lbl_8087F628->IsConnected()) {
            mList[i]->GetVars().SetVariableString("string0027(1)", lbl_8087F86C->GetText(status));
        } else {
            mList[i]->GetVars().SetVariableString("string0027(1)", L"");
        }
        if (status == 283) {
            mList[i]->SetTimer(3.0f);
        } else if (status == 284) {
            mList[i]->SetTimer(12.0f);
        } else {
            mList[i]->SetTimer(10.0f);
        }
    }
}

int D2AMpMenuFriend::fn_804B988C(int friendNo) {
    atn::net::UserData* user = lbl_8087F628->GetUserData();
    int state = user->fn_8050F7DC(friendNo);
    int status;
    if (state == 0) {
        status = 283;
    } else if (user->fn_8050F8A4(friendNo)) {
        status = 283;
    } else if (state == 4 || lbl_8087F610->fn_804DCA50(friendNo, 1) || lbl_8087F610->fn_804DCA50(friendNo, 0) ||
        lbl_8087F610->fn_804DCA50(friendNo, 2)) {
        status = 284;
    } else {
        status = 289;
    }
    return status;
}

void D2AMpMenuFriend::fn_804B9960() {
    char name[64] = {0};
    wchar_t text[64] = {0};
    atn::D2ARect rect;
    int points[DIGIT_NUM] = {3, 13, 18, 23, 28, 33, 38, 43, 48, 53, 58, 65};

    for (int i = 0; i < DIGIT_NUM; i++) {
        sprintf(name, "null_00%02d(1)", points[i]);
        rect = mInputBase->GetRect(name);
        mInputDigits[i]->fn_801F4728("pos0003(1)", rect);
        fn_8068B2A0(mDigits[i], text, 10);
        mInputDigits[i]->GetVars().SetVariableString("num", text);
        if (i == mDigit) {
            mInputCursor->fn_801F4728("pos0003(1)", rect);
            mInputCursor->GetVars().SetVariableString("num", text);
        }
    }
}

bool D2AMpMenuFriend::fn_804B9B68(wchar_t* message) {
    message[0] = 0;
    if (mFriends.empty()) {
        return false;
    }
    if (mSelected == -1) {
        return false;
    }
    int index = mSelected + mTop - 1;
    if (mFriends.size() < index) {
        return false;
    }
    atn::net::UserData* user = lbl_8087F628->GetUserData();
    u64 key = user->fn_8050F768(mFriends[index]);
    const wchar_t* name = GetFriendName(user, index);
    int isDeleted = user->fn_8050EF18(mFriends[index], 0);
    user->fn_8050EAEC();
    fn_804F7EF4(user, 0x9F0);
    {
        std::wstring code = fn_8050F474(key);
        const wchar_t* keyText = code.c_str();
        if (isDeleted) {
            atn::swprintf(message, lbl_8087F86C->GetText(239), keyText, name);
        } else {
            atn::swprintf(message, lbl_8087F86C->GetText(240), keyText, name);
        }
    }
    mSelected = -1;
    return true;
}

void D2AMpMenuFriend::fn_804B9D40() {
    DeleteTask();
}

}  // namespace MP

MP::D2AMpMenuFriend* lbl_8087F5B0;
