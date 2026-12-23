#include "MP/D2AMpMenuSetMessage.h"

#include <stdio.h>
#include <wchar.h>

#include "Config.h"
#include "GameTextList.h"
#include "MP/D2ACommonDialog.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "SetConfig.h"
#include "atn/Crc.h"
#include "atn/D2ARect.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"

extern int lbl_8087F5D8;  // shown page of the message slots, also used by D2AMpMenuMessageList

extern "C" {
int fn_804F7EF4(const atn::net::UserData* data, int size);  // writes the user data to the file

// MenuCommonTask
MenuCommonTask* fn_804A29C4(atn::Task* parent);
void fn_804A4738(atn::D2A_Task* scrollBar, int top, int count, int rows);

// MP::D2ACommonDialog
int fn_804AC79C(MP::D2ACommonDialog* dialog);
int fn_804AC7EC(MP::D2ACommonDialog* dialog);
void fn_804AC96C(MP::D2ACommonDialog* dialog, int loop, float step, int, int);
void fn_804ACAF8(MP::D2ACommonDialog* dialog);
void fn_804ACD10(MP::D2ACommonDialog* dialog);
void fn_804ACDBC(MP::D2ACommonDialog* dialog);
void fn_804AD000(MP::D2ACommonDialog* dialog, const wchar_t* text, int);
}

namespace MP {

static const unsigned int sCustomDataCrc = atn::crc32("CustomData");

// Characters of the message categories; the others have a text.
static const int sCategoryCharaIds[] = {
    1,      100101, 100201, 100301, 100401, 100501, 100601, 100701, 100801, 100901, 101001,
    200561, 200562, 300501, 101101, 201004, -1,     -1,     -1,     -1,     -1,     -1,
};

static inline const wchar_t* GetCategoryName(int category) {
    if (category < 0 || category >= sizeof(sCategoryCharaIds) / sizeof(sCategoryCharaIds[0])) {
        return 0;
    }
    int charaId = sCategoryCharaIds[category];
    if (charaId > 0) {
        const CharaIdTable* table = db::GetCharaIdTableFromCharaId(charaId);
        if (table != 0) {
            return table->mName;
        }
    } else if (lbl_8087F86C != 0) {
        return lbl_8087F86C->GetText(category + 46);
    }
    return 0;
}

static inline const wchar_t* GetCharaName(const PlayMessage* message) {
    if (message == 0 || message->mCharaId == 0) {
        return 0;
    }
    const CharaIdTable* table = db::GetCharaIdTableFromCharaId(message->mCharaId);
    if (table != 0) {
        return table->mName;
    }
    return L"";
}

static inline const wchar_t* GetCharaName(int category, int index) {
    if (category < 0) {
        return 0;
    }
    return GetCharaName(lbl_8087F610->GetMessages().Get(category, index));
}

static inline const wchar_t* GetSpeakerName(int speaker) {
    if (speaker == 19) {
        return lbl_8087F86C->GetText(68);
    }
    return GetCategoryName(speaker);
}

D2AMpMenuSetMessage* D2AMpMenuSetMessage::fn_804C8778(atn::Task* parent) {
    if (lbl_8087F5EC == 0) {
        lbl_8087F5EC = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuSetMessage(parent);
    }
    return lbl_8087F5EC;
}

D2AMpMenuSetMessage::D2AMpMenuSetMessage(atn::Task* parent)
    : atn::Task(parent),
      mState(0),
      mPrevState(0),
      mUnkE0(0),
      mCursor(0),
      mCount(0),
      mTop(0),
      mSlot(0),
      mCategory(0),
      mGroup(0),
      mMessageCursor(0),
      mScrollTimer(0.0f),
      mChanged(0) {
    mBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_base.d2a", 0);
    mLayouts.push_back(mBase);
    mLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_logo.d2a", 0);
    mLayouts.push_back(mLogo);
    mSelectBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_select_base.d2a", 0);
    mLayouts.push_back(mSelectBase);
    for (int i = 0; i < LIST_COUNT; i++) {
        mList[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_list.d2a", 0);
        mLayouts.push_back(mList[i]);
    }
    for (int i = 0; i < COLUMN_COUNT; i++) {
        mColumns[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_select1.d2a", 0);
        mLayouts.push_back(mColumns[i]);
    }
    for (int i = 0; i < 2; i++) {
        mSelected[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_select2.d2a", 0);
        mLayouts.push_back(mSelected[i]);
        mSelectedText[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_list.d2a", 0);
        mLayouts.push_back(mSelectedText[i]);
    }
    mMessageWindow = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_select3.d2a", 0);
    mLayouts.push_back(mMessageWindow);
    mScrollBar = atn::D2A_Task::SetTask(this, "/data/d2anime/scroll_bar.d2a", 0);
    mLayouts.push_back(mScrollBar);
    for (int i = 0; i < ROW_COUNT; i++) {
        mRows[i] = -1;
    }
    for (int i = 0; i < GROUP_COUNT; i++) {
        mGroupEnabled[i] = 0;
    }
    fn_804CC618();
    mLayouts.SetTaskPause(1);
    if (lbl_8087F580 == 0) {
        fn_804A29C4(this);
    }
}

D2AMpMenuSetMessage::~D2AMpMenuSetMessage() {
    atn::net::UserData* data = lbl_8087F628->GetUserData();
    if (mChanged != 0) {
        mChanged = 0;
        data->fn_8050EAEC();
        fn_804F7EF4(data, 0x9F0);
    }
    mLayouts.clear();
    if (lbl_8087F5EC != 0) {
        lbl_8087F5EC = 0;
    }
}

bool D2AMpMenuSetMessage::Query() {
    if (IsChildTaskAllQueried()) {
        mLayouts.SetTaskPause(0);
        fn_804C8D80(1);
        return true;
    }
    return false;
}

inline void D2AMpMenuSetMessage::PlaySelect() {
    atn::D2A_Task::Play(mSelectBase, 1.0f, 0);
    int i;
    for (i = 0; i < COLUMN_COUNT; i++) {
        atn::D2A_Task::Play(mColumns[i], 1.0f, 0);
    }
    for (i = 0; i < 2; i++) {
        atn::D2A_Task::Play(mSelected[i], 1.0f, 0);
        atn::D2A_Task::Play(mSelectedText[i], 1.0f, 0);
    }
    for (i = 0; i < LIST_COUNT; i++) {
        atn::D2A_Task::Play(mList[i], 1.0f, 0);
    }
}

void D2AMpMenuSetMessage::fn_804C8D80(int state) {
    if (mState != state && state >= 0) {
        mPrevState = mState;
        mState = state;
        fn_804C9360();
        switch (mState) {
        case 1:
            Slot5();
            atn::D2A_Task::Play(mBase, 1.0f, 0);
            atn::D2A_Task::Play(mLogo, 1.0f, 0);
            mSelectBase->GetVars().SetVariableString("string0037(1)", L"");
            mSelectBase->GetVars().SetVariableString("string0038(1)", L"");
            mSelectBase->GetVars().SetVariableString("string0039(1)", L"");
            mSelectBase->GetVars().SetVariableString("string0035(1)", L"");
            mSelectBase->GetVars().SetVariableString("string0029(1)", L"");
            mCursor = 0;
            break;
        case 2:
            mCursor = mSlot;
            mScrollTimer = 0.0f;
            break;
        case 3:
            fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 0);
            fn_804ACD10(lbl_8087F588);
            fn_804AD000(lbl_8087F588, lbl_8087F86C->GetText(248), 0);
            break;
        case 4:
            fn_804CC618();
            fn_804CAAE8();
            mCursor = mCategory;
            PlaySelect();
            break;
        case 5:
            fn_804CC7A4();
            fn_804CAAE8();
            mCursor = mGroup;
            PlaySelect();
            break;
        case 6:
            mCursor = mMessageCursor;
            mScrollTimer = 0.0f;
            fn_804CCB54();
            fn_804CAD90();
            atn::D2A_Task::Play(mMessageWindow, 1.0f, 0);
            atn::D2A_Task::Play(mScrollBar, 1.0f, 0);
            break;
        case 7:
            Slot6();
            atn::D2A_Task::Play(mBase, -1.0f, 0);
            atn::D2A_Task::Play(mLogo, -1.0f, 0);
            for (int i = 0; i < 10; i++) {
                atn::D2A_Task::Play(mList[i], -1.0f, 0);
            }
            break;
        }
    }
}

void D2AMpMenuSetMessage::Slot5() {
}

void D2AMpMenuSetMessage::Slot6() {
}

void D2AMpMenuSetMessage::fn_804C9360() {
    switch (mPrevState) {
    case 2:
        if (mState != 7 && mState != 3) {
            atn::D2A_Task::Stop(mBase);
        }
        mSlot = mCursor;
        break;
    case 3:
        fn_804ACAF8(lbl_8087F588);
        fn_804ACDBC(lbl_8087F588);
        break;
    case 4:
        if (mState != 5) {
            atn::D2A_Task::Stop(mSelectBase);
            for (int i = 0; i < COLUMN_COUNT; i++) {
                atn::D2A_Task::Stop(mColumns[i]);
            }
            for (int i = 0; i < LIST_COUNT; i++) {
                atn::D2A_Task::Stop(mList[i]);
            }
            for (int i = 0; i < 2; i++) {
                atn::D2A_Task::Stop(mSelected[i]);
                atn::D2A_Task::Stop(mSelectedText[i]);
            }
        }
        if (mCategory != mCursor && mState == 5) {
            mGroup = 0;
            mMessageCursor = 0;
            mTop = 0;
        }
        mCategory = mCursor;
        break;
    case 5:
        if (mState == 5) {
            for (int i = 0; i < COLUMN_COUNT; i++) {
                atn::D2A_Task::Stop(mColumns[i]);
            }
        }
        if (mGroup != mCursor && mState == 6) {
            mMessageCursor = 0;
            mTop = 0;
        }
        mGroup = mCursor;
        break;
    case 6:
        mMessageCursor = mCursor;
        atn::D2A_Task::Stop(mMessageWindow);
        atn::D2A_Task::Stop(mScrollBar);
        mSelectBase->GetVars().SetVariableString("string0037(1)", L"");
        mSelectBase->GetVars().SetVariableString("string0038(1)", L"");
        mSelectBase->GetVars().SetVariableString("string0039(1)", L"");
        mSelectBase->GetVars().SetVariableString("string0035(1)", L"");
        mSelectBase->GetVars().SetVariableString("string0029(1)", L"");
        break;
    }
}

void D2AMpMenuSetMessage::LoopExecute() {
    if (mUnkE0 != 0) {
        mUnkE0 = 0;
        return;
    }
    switch (mState) {
    case 1:
        if (mLogo->GetTimer() >= 10.0f) {
            fn_804C8D80(2);
        }
        break;
    case 2:
        fn_804C9EF8();
        break;
    case 3:
        if (lbl_8087F588->mUnk4C != 0) {
            if (fn_804AC79C(lbl_8087F588)) {
                lbl_8087F628->GetUserData()->mSetting.ResetMessages();
                fn_804C8D80(2);
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804C8D80(2);
            }
        }
        break;
    case 4: {
        fn_804CAAE8();
        if (mSelectBase->GetTimer() < 10.0f) {
            break;
        }
        int input = fn_804C9C88(COLUMN_COUNT, ROW_COUNT);
        if (input == 1) {
            if (mCursor <= 21) {
                fn_804C8D80(5);
                mSelectedText[0]->GetVars().SetVariableString("string0029(1)", GetCategoryName(mCategory));
            }
        } else if (input == 2) {
            fn_804C8D80(1);
        }
        break;
    }
    case 5: {
        fn_804CAAE8();
        int input = fn_804C9C88(COLUMN_COUNT, ROW_COUNT);
        if (input == 1) {
            if (mCursor < GROUP_COUNT && mGroupEnabled[mCursor] != 0) {
                fn_804C8D80(6);
                mSelectedText[1]->GetVars().SetVariableString("string0029(1)", lbl_8087F86C->GetText(mGroup + 69));
            }
        } else if (input == 2) {
            fn_804C8D80(4);
        }
        break;
    }
    case 6:
        fn_804CA250();
        break;
    case 7:
        if (mBase->GetTimer() <= 0.0f) {
            fn_804C8D80(8);
        }
        break;
    }
}

int D2AMpMenuSetMessage::fn_804C9C88(int columns, int rows) {
    atn::Pad* pad = atn::Pad::instance_;
    int result = 0;
    int cursor = mCursor;

    if (rows != 0) {
        if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
            if (mCursor % rows - 1 >= 0) {
                mCursor--;
            } else {
                mCursor += rows - 1;
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
            if (mCursor % rows + 1 < rows) {
                mCursor++;
            } else {
                mCursor = mCursor - rows + 1;
            }
        }
    }
    if (columns > 1) {
        if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
            mCursor -= rows;
            if (mCursor < 0) {
                mCursor += columns * rows;
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
            mCursor += rows;
            if (mCursor >= columns * rows) {
                mCursor -= columns * rows;
            }
        }
    }
    if (mCursor != cursor) {
        fn_80117228(3);
        mScrollTimer = 0.0f;
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mState != 6 || mCount != 0) {
            fn_80117228(1);
            result = 1;
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        result = 2;
    }
    return result;
}

inline void D2AMpMenuSetMessage::PlayMessageVoice(const PlayMessage* message) {
    if (message != 0) {
        unsigned int sound = message->mSound;
        mVoice.Stop(0, 0);
        if (sound != 0) {
            mVoice = atn::SE::Play(sound, 1.0f, 0, -1);
        }
    }
}

void D2AMpMenuSetMessage::fn_804C9EF8() {
    int input = fn_804C9C88(1, atn::net::UserSetting::PAGE_SIZE);
    int before = lbl_8087F5D8;
    int page = before;
    if (input == 1) {
        fn_804C8D80(4);
    } else if (input == 2) {
        fn_804C8D80(7);
    } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_12)) {
        fn_80117228(1);
        fn_804C8D80(3);
    } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_2) ||
               atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_23)) {
        page = before - 1;
        if (page < 0) {
            page += atn::net::UserSetting::PAGE_COUNT;
        }
        lbl_8087F5D8 = page;
        fn_80117228(3);
    } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_3) ||
               atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
        page = before + 1;
        if (page >= atn::net::UserSetting::PAGE_COUNT) {
            page -= atn::net::UserSetting::PAGE_COUNT;
        }
        lbl_8087F5D8 = page;
        fn_80117228(3);
    }
    if (page != before) {
        mScrollTimer = 0.0f;
    }
    if (Config::instance_->mUnk48C.fn_801231D0(0x34)) {
        const atn::net::MessageSlot& slot =
            lbl_8087F628->GetUserData()->mSetting.mMessages[mCursor + lbl_8087F5D8 * atn::net::UserSetting::PAGE_SIZE];
        PlayMessageVoice(lbl_8087F610->GetMessages().Get(slot.mCategory, slot.mIndex));
    }
}

void D2AMpMenuSetMessage::fn_804CA250() {
    atn::Pad* pad = atn::Pad::instance_;
    int cursor = mCursor;
    int top = mTop;

    fn_804CAD90();
    int input = fn_804C9C88(0, 0);
    if (input == 1) {
        atn::net::MessageSlot& slot =
            lbl_8087F628->GetUserData()->mSetting.mMessages[mSlot + lbl_8087F5D8 * atn::net::UserSetting::PAGE_SIZE];
        slot.mCategory = mCategory;
        slot.mIndex = mRows[mCursor];
        fn_804C8D80(1);
        mChanged = 1;
        return;
    }
    if (input == 2) {
        fn_804C8D80(5);
        return;
    }
    if (mCount != 0) {
        if (Config::instance_->mUnk48C.fn_801231D0(0x34)) {
            PlayMessageVoice(lbl_8087F610->GetMessages().Get(mCategory, mRows[mCursor]));
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
            if (--mCursor < 0) {
                mCursor = 0;
                if (mTop != 0) {
                    mTop--;
                } else if (mCount > ROW_COUNT) {
                    mCursor = ROW_COUNT - 1;
                    mTop = mCount - ROW_COUNT;
                }
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
            if (++mCursor > ROW_COUNT - 1) {
                if (mTop + mCursor < mCount) {
                    mTop++;
                    mCursor = ROW_COUNT - 1;
                } else {
                    mCursor = 0;
                    mTop = 0;
                }
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
            if (mTop == 0 && mCursor == 0 && mCount > ROW_COUNT) {
                mCursor = ROW_COUNT - 1;
                mTop = mCount - ROW_COUNT;
            } else {
                mTop -= ROW_COUNT;
                if (mTop < 0) {
                    mCursor = 0;
                    mTop = 0;
                }
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) ||
                   pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
            if (mCount <= ROW_COUNT) {
                mCursor = mCount - 1;
                mTop = 0;
            } else if (mTop == mCount - ROW_COUNT && mCursor == ROW_COUNT - 1) {
                mCursor = 0;
                mTop = 0;
            } else {
                mTop += ROW_COUNT;
                if (mTop > mCount - ROW_COUNT) {
                    mCursor = ROW_COUNT - 1;
                    mTop = mCount - ROW_COUNT;
                }
            }
        }
        if (mTop + mCursor >= mCount) {
            mCursor = cursor;
            mTop = top;
        }
    }
    if (cursor != mCursor || top != mTop) {
        mScrollTimer = 0.0f;
        fn_80117228(3);
        mSelectBase->fn_801F4CB4("string0038(1)", mTop + mCursor + 1, 0);
        if (top != mTop) {
            fn_804CD2F8(mTop - top);
        }
    }
    const PlayMessage* message = lbl_8087F610->GetMessages().Get(mCategory, mRows[mCursor]);
    if (message != 0 && message->mInfo.mSpeaker < PlayMessageTable::CATEGORY_COUNT) {
        mSelectBase->GetVars().SetVariableColor("col0035", 255.0f, 1);
        mSelectBase->GetVars().SetVariableColor("col0035", 255.0f, 2);
        mSelectBase->GetVars().SetVariableColor("col0035", 255.0f, 3);
        mSelectBase->GetVars().SetVariableColor("col0029", 255.0f, 1);
        mSelectBase->GetVars().SetVariableColor("col0029", 255.0f, 2);
        mSelectBase->GetVars().SetVariableColor("col0029", 255.0f, 3);
    } else {
        mSelectBase->GetVars().SetVariableColor("col0035", 127.0f, 1);
        mSelectBase->GetVars().SetVariableColor("col0035", 127.0f, 2);
        mSelectBase->GetVars().SetVariableColor("col0035", 127.0f, 3);
        mSelectBase->GetVars().SetVariableColor("col0029", 127.0f, 1);
        mSelectBase->GetVars().SetVariableColor("col0029", 127.0f, 2);
        mSelectBase->GetVars().SetVariableColor("col0029", 127.0f, 3);
    }
}

void D2AMpMenuSetMessage::fn_804CAAE8() {
    char name[64];
    atn::D2ARect rect;
    for (int i = 0; i < COLUMN_COUNT; i++) {
        sprintf(name, "online_message_select1_%02d", i + 1);
        rect = mSelectBase->GetRect(name);
        mColumns[i]->fn_801F4728("pos0114(1)", rect);
    }
    for (int i = 0; i < LIST_COUNT; i++) {
        int column = i / 8.0f;
        sprintf(name, "message_list%02d", i % ROW_COUNT + 1);
        rect = mColumns[column]->GetRect(name);
        mList[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
    }
    for (int i = 0; i < 2; i++) {
        sprintf(name, "online_message_select2_%02d", i + 1);
        rect = mSelectBase->GetRect(name);
        mSelected[i]->fn_801F4728("pos0114(1)", rect);
        rect = mSelected[i]->GetRect("message_list01");
        mSelectedText[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
    }
}

void D2AMpMenuSetMessage::fn_804CAD90() {
    char name[64];
    atn::D2ARect rect;
    for (int i = 0; i < 2; i++) {
        sprintf(name, "online_message_select2_%02d", i + 1);
        rect = mSelectBase->GetRect(name);
        mSelected[i]->fn_801F4728("pos0114(1)", rect);
        rect = mSelected[i]->GetRect("message_list01");
        mSelectedText[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
    }
    rect = mSelectBase->GetRect("online_message_select1_01");
    mMessageWindow->fn_801F4728("pos0114(1)", rect);
    rect = mMessageWindow->GetRect("sb_null_0003(1)");
    rect.mField0C = 1.0f;
    mScrollBar->fn_801F4728("basePos", rect);
    mScrollBar->GetVars().SetVariableFloat("s_hightMax", 192.0f);
}

void D2AMpMenuSetMessage::Draw() {
    mLayouts.SetFlag4();
    switch (mState) {
    case 1:
    case 2:
    case 3:
        mBase->ClearFlag4();
        mLogo->ClearFlag4();
        if (mLogo->GetTimer() < 2.0f) {
            break;
        }
        fn_804CB0B8();
        fn_804CB2F0();
        break;
    case 4:
        fn_804CB74C();
        break;
    case 5:
        fn_804CBA1C();
        break;
    case 6:
        fn_804CBBD8();
        break;
    case 7:
        Slot6();
        mBase->ClearFlag4();
        mLogo->ClearFlag4();
        break;
    }
}

void D2AMpMenuSetMessage::fn_804CB0B8() {
    if (lbl_8087F580 != 0 && lbl_8087F588->mUnk4C == 0 && (mState != 6 || mCount != 0)) {
        char name[64];
        atn::D2ARect rect;
        if (mState == 2) {
            sprintf(name, "message_list%02d", mCursor + 1);
            rect = mBase->GetRect(name);
            rect.mField08 = 2.56f;
            rect.mField0C = 0.24f;
            rect.mField10 = -10.0f;
        } else if (mState == 4 || mState == 5) {
            int column = mCursor / 8.0f;
            sprintf(name, "message_list%02d", mCursor % ROW_COUNT + 1);
            rect = mColumns[column]->GetRect(name);
            rect.mField08 = 1.28f;
            rect.mField0C = 0.24f;
            rect.mField10 = -10.0f;
        } else if (mState == 6) {
            sprintf(name, "message_list%02d", mCursor + ROW_COUNT + 1);
            rect = mMessageWindow->GetRect(name);
            rect.mField08 = 3.18f;
            rect.mField0C = 0.24f;
            rect.mField10 = -10.0f;
        }
        lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
    }
}

void D2AMpMenuSetMessage::fn_804CB2F0() {
    char name[64] = {0};
    atn::D2ARect rect;
    float scroll = 0.0f;
    float fade = 0.05f;
    float speed = 1.5f;
    float width = 220.0f;
    atn::net::UserSetting& setting = lbl_8087F628->GetUserData()->mSetting;

    if (lbl_8087F588->mUnk4C == 0) {
        mScrollTimer += 1.0f;
        scroll = mScrollTimer < 50.0f ? 0.0f : (mScrollTimer - 50.0f) * speed;
    }
    mBase->fn_801F4CB4("page", lbl_8087F5D8 + 1, 0);
    if (SetConfig::instance_->mUnk24.mUnk0C == 0) {
        mBase->GetVars().SetVariableString("controllerType", L"$Bu");
    } else {
        mBase->GetVars().SetVariableString("controllerType", L"$Bd");
    }
    for (int i = 0; i < atn::net::UserSetting::PAGE_SIZE; i++) {
        const atn::net::MessageSlot& slot = setting.mMessages[i + lbl_8087F5D8 * atn::net::UserSetting::PAGE_SIZE];
        const PlayMessage* message = lbl_8087F610->GetMessages().Get(slot.mCategory, slot.mIndex);
        const wchar_t* text = message == 0 ? 0 : message->GetText();
        sprintf(name, "message_list%02d", i + 1);
        rect = mBase->GetRect(name);
        rect.mField00 += 4.0f;
        rect.mField04 += 4.0f;
        if (text != 0) {
            float offset = i == mCursor ? scroll : 0.0f;
            atn::DrawHelper::instance_->fn_80061AE4(rect.mField00 - offset, rect.mField04, -5.0f, 17.0f, 17.0f, text,
                                                    0xFFFFFFFF, true, 1, 0.0f, false, 1, 0.0f, 0.0f, 0xFF000000,
                                                    rect.mField00 - width * fade, width, fade);
            if (i == mCursor && scroll > atn::Font::instance_->GetFontSizeUnicode(17.0f, text, true, 1, 0.0f)) {
                mScrollTimer = 0.0f;
            }
        }
    }
}

void D2AMpMenuSetMessage::fn_804CB74C() {
    char name[64] = {0};
    wchar_t text[256] = {0};
    atn::D2ARect rect;

    mLogo->ClearFlag4();
    mSelectBase->ClearFlag4();
    for (int i = 0; i < COLUMN_COUNT; i++) {
        mColumns[i]->ClearFlag4();
    }
    for (int i = 0; i < 2; i++) {
        mSelected[i]->ClearFlag4();
        mSelectedText[i]->ClearFlag4();
    }
    for (int i = 0; i < LIST_COUNT; i++) {
        mList[i]->ClearFlag4();
    }
    if (mSelectBase->GetTimer() < 10.0f) {
        return;
    }
    fn_804CB0B8();
    if (mCursor < 19) {
        const wchar_t* name = GetCategoryName(mCursor);
        atn::swprintf(text, lbl_8087F86C->GetText(259), name);
        lbl_8087F580->fn_804A3C24(text, 0);
    } else if (mCursor < 22) {
        lbl_8087F580->fn_804A3C24(lbl_8087F86C->GetText(mCursor + 241), 0);
    }
}

void D2AMpMenuSetMessage::fn_804CBA1C() {
    mLogo->ClearFlag4();
    mSelectBase->ClearFlag4();
    for (int i = 0; i < COLUMN_COUNT; i++) {
        mColumns[i]->ClearFlag4();
    }
    for (int i = 0; i < 2; i++) {
        mSelected[i]->ClearFlag4();
        mSelectedText[i]->ClearFlag4();
    }
    for (int i = 0; i < LIST_COUNT; i++) {
        mList[i]->ClearFlag4();
    }
    if (mSelectBase->GetTimer() < 10.0f) {
        return;
    }
    fn_804CB0B8();
    if (mCursor < GROUP_COUNT) {
        const wchar_t* text = lbl_8087F86C->GetText(mCursor + 263);
        if (wcscmp(text, L"") != 0) {
            lbl_8087F580->fn_804A3C24(text, 0);
        }
    }
}

void D2AMpMenuSetMessage::fn_804CBBD8() {
    // Never read, but the original clears it.
    atn::D2ARect rect;

    mLogo->ClearFlag4();
    mSelectBase->ClearFlag4();
    mMessageWindow->ClearFlag4();
    mScrollBar->ClearFlag4();
    for (int i = 0; i < 2; i++) {
        mSelected[i]->ClearFlag4();
        mSelectedText[i]->ClearFlag4();
    }
    if (mMessageWindow->GetTimer() < 2.0f) {
        return;
    }
    fn_804A4738(mScrollBar, mTop, mCount, ROW_COUNT);
    fn_804CB0B8();
    fn_804CBCD0();
}

void D2AMpMenuSetMessage::fn_804CBCD0() {
    char name[64] = {0};
    atn::D2ARect rect;
    float scroll = 0.0f;
    float fade = 0.05f;
    float speed = 1.5f;
    float textWidth = 310.0f;
    float nameWidth = 120.0f;

    if (lbl_8087F588->mUnk4C == 0) {
        mScrollTimer += 1.0f;
        scroll = mScrollTimer < 50.0f ? 0.0f : (mScrollTimer - 50.0f) * speed;
    }
    for (unsigned int i = 0; i < ROW_COUNT; i++) {
        int index = mRows[i];
        const PlayMessage* message = lbl_8087F610->GetMessages().Get(mCategory, index);
        if (message != 0) {
            sprintf(name, "message_list%02d", i + ROW_COUNT + 1);
            rect = mMessageWindow->GetRect(name);
            rect.mField00 += 15.0f;
            rect.mField04 += 4.0f;
            const wchar_t* text = message->GetText();
            if (text != 0) {
                float offset = i == mCursor ? scroll : 0.0f;
                atn::DrawHelper::instance_->fn_80061AE4(rect.mField00 - offset, rect.mField04, -10.0f, 17.0f, 17.0f,
                                                        text, 0xFFFFFFFF, true, 1, 0.0f, false, 1, 0.0f, 0.0f,
                                                        0xFF000000, rect.mField00 - textWidth * fade, textWidth, fade);
                if (i == mCursor && scroll > atn::Font::instance_->GetFontSizeUnicode(17.0f, text, true, 1, 0.0f)) {
                    mScrollTimer = 0.0f;
                }
            }

            sprintf(name, "message_list%02d", i + 1);
            rect = mMessageWindow->GetRect(name);
            rect.mField00 += 8.0f;
            rect.mField04 += 4.0f;
            const wchar_t* speaker = GetCharaName(mCategory, index) == 0 ? GetSpeakerName(message->mInfo.mSpeaker)
                                                                         : GetCharaName(mCategory, index);
            if (speaker != 0) {
                int size = atn::Font::instance_->GetFontSizeUnicode(17.0f, speaker, true, 1, 0.0f);
                if (size < 119) {
                    atn::DrawHelper::instance_->DrawFontU(rect.mField00, rect.mField04, -10.0f, 17.0f, 17.0f, speaker,
                                                          0xFFFFFFFF, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
                } else {
                    float offset = 0.0f;
                    if (i == mCursor && scroll < size) {
                        offset = scroll;
                    }
                    atn::DrawHelper::instance_->fn_80061AE4(
                        rect.mField00 - offset, rect.mField04, -10.0f, 17.0f, 17.0f, speaker, 0xFFFFFFFF, true, 1,
                        0.0f, false, 1, 0.0f, 0.0f, 0xFF000000, rect.mField00 - nameWidth * fade, nameWidth, fade);
                }
            }
        }
    }
}

void D2AMpMenuSetMessage::fn_804CC618() {
    // Never read, but the original clears it.
    atn::D2ARect rect;

    for (int i = 0; i < LIST_COUNT; i++) {
        mList[i]->SetVString("string0029(1)", "");
        mList[i]->GetVars().SetVariableColor("col0030", 255.0f, 0);
        if (i <= 21) {
            const wchar_t* name = GetCategoryName(i);
            if (name != 0) {
                mList[i]->GetVars().SetVariableString("string0029(1)", name);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        mSelectedText[i]->GetVars().SetVariableString("string0029(1)", L"");
    }
}

// Whether the category has a message of that group.
bool D2AMpMenuSetMessage::HasMessage(int category, int group) {
    bool found = false;
    int count = lbl_8087F610->GetMessages().GetCount(category);
    for (int i = 0; i < count; i++) {
        const PlayMessage* message = lbl_8087F610->GetMessages().Get(category, i);
        if (message != 0 && (message->mInfo.mGroups & (1 << group))) {
            found = true;
            break;
        }
    }
    return found;
}

void D2AMpMenuSetMessage::fn_804CC7A4() {
    // Never read, but the original clears it.
    atn::D2ARect rect;

    for (int i = 0; i < LIST_COUNT; i++) {
        mList[i]->SetVString("string0029(1)", "");
        if (i < GROUP_COUNT) {
            const wchar_t* name = lbl_8087F86C->GetText(i + 69);
            if (name != 0) {
                mList[i]->GetVars().SetVariableString("string0029(1)", name);
            }
            if (HasMessage(mCategory, i)) {
                mGroupEnabled[i] = 1;
                mList[i]->GetVars().SetVariableColor("col0030", 255.0f, 0);
            } else {
                mGroupEnabled[i] = 0;
                mList[i]->GetVars().SetVariableColor("col0030", 100.0f, 0);
            }
        }
    }
    mSelectedText[1]->GetVars().SetVariableString("string0029(1)", L"");
}

void D2AMpMenuSetMessage::fn_804CCB54() {
    // The original clears the buffer and looks the name up, but uses neither.
    unsigned int index;
    int row = 0;
    char name[64] = {0};
    GetCategoryName(mCategory);

    unsigned int count = lbl_8087F610->GetMessages().GetCount(mCategory);
    mCount = 0;
    for (unsigned int i = 0; i < count; i++) {
        const PlayMessage* message = lbl_8087F610->GetMessages().Get(mCategory, i);
        if (message != 0 && (message->mInfo.mGroups & (1 << mGroup))) {
            mCount++;
        }
    }

    // Skip the messages above the window.
    index = 0;
    unsigned int skipped = 0;
    for (unsigned int i = 0; i < count; i++) {
        if (skipped >= mTop) {
            break;
        }
        const PlayMessage* message = lbl_8087F610->GetMessages().Get(mCategory, index);
        index++;
        if (message != 0 && (message->mInfo.mGroups & (1 << mGroup))) {
            skipped++;
        }
    }

    for (; index < count; index++) {
        const PlayMessage* message = lbl_8087F610->GetMessages().Get(mCategory, index);
        if (message != 0 && (message->mInfo.mGroups & (1 << mGroup)) && row < ROW_COUNT) {
            mRows[row] = index;
            mList[row]->GetVars().SetVariableString("string0029(1)", L"");
            row++;
        }
    }
    for (; row < sizeof(mRows) / sizeof(mRows[0]); row++) {
        mRows[row] = -1;
        mList[row]->GetVars().SetVariableString("string0029(1)", L"");
    }

    mSelectBase->fn_801F4CB4("string0037(1)", mCount, 0);
    mSelectBase->fn_801F4CB4("string0038(1)", mCount == 0 ? 0 : mTop + mCursor + 1, 0);
    mSelectBase->GetVars().SetVariableString("string0039(1)", L"/");
    mSelectBase->GetVars().SetVariableString("string0035(1)", L"$B-");
    mSelectBase->GetVars().SetVariableString("string0029(1)", lbl_8087F1E4->GetText(444));
}

void D2AMpMenuSetMessage::fn_804CD2F8(int delta) {
    if (delta == 0) {
        return;
    }
    int index = delta > 0 ? mRows[ROW_COUNT - 1] : mRows[0];
    int count = lbl_8087F610->GetMessages().GetCount(mCategory);
    // The original clears the buffer and looks the names up, but uses neither.
    wchar_t text[256] = {0};

    if (delta > 0) {
        for (int i = 0; i < delta; i++) {
            int next = index + 1;
            for (int j = 0; j < ROW_COUNT - 1; j++) {
                mRows[j] = mRows[j + 1];
            }
            mRows[ROW_COUNT - 1] = -1;
            for (; next < count; next++) {
                const PlayMessage* message = lbl_8087F610->GetMessages().Get(mCategory, next);
                if (message != 0 && (message->mInfo.mGroups & (1 << mGroup))) {
                    const wchar_t* name =
                        GetCharaName(message) == 0 ? GetSpeakerName(message->mInfo.mSpeaker) : GetCharaName(message);
                    mRows[ROW_COUNT - 1] = next;
                    index = next;
                    break;
                }
            }
        }
    } else {
        for (int i = -delta; i > 0; i--) {
            int next = index - 1;
            for (int j = ROW_COUNT - 1; j > 0; j--) {
                mRows[j] = mRows[j - 1];
            }
            mRows[0] = -1;
            for (; next >= 0; next--) {
                const PlayMessage* message = lbl_8087F610->GetMessages().Get(mCategory, next);
                if (message != 0 && (message->mInfo.mGroups & (1 << mGroup))) {
                    const wchar_t* name =
                        GetCharaName(message) == 0 ? GetSpeakerName(message->mInfo.mSpeaker) : GetCharaName(message);
                    mRows[0] = next;
                    index = next;
                    break;
                }
            }
        }
    }
}

}  // namespace MP

MP::D2AMpMenuSetMessage* lbl_8087F5EC;
