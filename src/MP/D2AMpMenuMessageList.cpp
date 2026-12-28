#include "MP/D2AMpMenuMessageList.h"

#include <stdio.h>

#include "CampCommon.h"
#include "Config.h"
#include "GameTask.h"
#include "MP/D2AMpMenuLobby.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "SetConfig.h"
#include "atn/Crc.h"
#include "atn/D2ARect.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/Pad.h"

namespace MP {

static const unsigned int sCustomDataCrc = atn::crc32("CustomData");

D2AMpMenuMessageList* D2AMpMenuMessageList::CreateInstance(atn::Task* parent) {
    if (gD2AMpMenuMessageList == 0) {
        gD2AMpMenuMessageList = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuMessageList(parent);
    }
    return gD2AMpMenuMessageList;
}

D2AMpMenuMessageList::D2AMpMenuMessageList(atn::Task* parent)
    : atn::Task(parent),
      mState(STATE_NONE),
      mPrevState(STATE_NONE),
      mSkip(0),
      mUnkA4(0),
      mUnkA8(0),
      mCursor(0),
      mScrollTimer(0.0f) {
    mBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_message_base2.d2a", 0);
    mLayouts.push_back(mBase);
    mCursorMark = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_cursor.d2a", 0);
    mLayouts.push_back(mCursorMark);
    mLayouts.SetTaskPause(1);
}

D2AMpMenuMessageList::~D2AMpMenuMessageList() {
    mBase = 0;
    mLayouts.clear();
    if (gD2AMpMenuMessageList != 0) {
        gD2AMpMenuMessageList = 0;
    }
}

bool D2AMpMenuMessageList::Query() {
    if (IsChildTaskAllQueried()) {
        mLayouts.SetTaskPause(0);
        for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
            if (*it != 0) {
                (*it)->SetFlag4();
            }
        }
        for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
            if (*it != 0) {
                (*it)->SetTimer(0.0f);
            }
        }
        for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
            if (*it != 0) {
                (*it)->SetTimerStep(1.0f);
            }
        }
        mCursorMark->SetLoop(1);
        SetState(STATE_END);
        return true;
    }
    return false;
}

void D2AMpMenuMessageList::SetState(int state) {
    if (mState != state && state >= 0) {
        mPrevState = mState;
        mState = state;
        if (mPrevState == STATE_SELECT) {
            atn::D2A_Task::Play(mBase, -1.0f, 0);
        }
        switch (mState) {
        case STATE_START:
            OnOpen();
            atn::D2A_Task::Play(mBase, 1.0f, 0);
            ShowButtonHelp(1);
            mScrollTimer = 0.0f;
            break;
        case STATE_CLOSE:
            OnClose();
            break;
        }
    }
}

void D2AMpMenuMessageList::OnOpen() {
}

void D2AMpMenuMessageList::OnClose() {
}

void D2AMpMenuMessageList::ShowButtonHelp(int enable) {
    if (SetConfig::instance_->mController.mInTacviewType == 0) {
        mBase->GetVars().SetVariableString("controllerType", enable ? L"$Bu" : L"");
    } else {
        mBase->GetVars().SetVariableString("controllerType", enable ? L"$Bd" : L"");
    }
    mBase->GetVars().SetVariableString("string0017(1)", enable ? L"$Br" : L"");
    mBase->GetVars().SetVariableString("string0030(1)", enable ? L"$Bl" : L"");
    mBase->GetVars().SetVariableString("string0031(1)", enable ? gMpText->GetText(310) : L"");
    mBase->GetVars().SetVariableString("string0032(1)", enable ? gMpText->GetText(311) : L"");
    mBase->GetVars().SetVariableString("string0033(1)", enable ? gMpText->GetText(312) : L"");
    mBase->GetVars().SetVariableString("string0034(1)", enable ? gMpText->GetText(312) : L"");
}

// The lobby must not use the same input.
static inline void SkipLobby() {
    if (gD2AMpMenuLobby != 0 && !gD2AMpMenuLobby->fn_804C2C14()) {
        gD2AMpMenuLobby->SkipExecute();
    }
}

void D2AMpMenuMessageList::LoopExecute() {
    if (mSkip != 0) {
        mSkip = 0;
        return;
    }
    switch (mState) {
    case STATE_START:
        SkipLobby();
        if (mBase->GetTimer() >= 10.0f) {
            SetState(STATE_SELECT);
        }
        break;
    case STATE_SELECT:
        SkipLobby();
        UpdateList();
        break;
    case STATE_CLOSE:
        SetState(STATE_END);
        break;
    }
}

// The stick moves the player during a match, so it counts only in the lobby.
static inline bool IsStickEnabled() {
    return GameTask::instance_ == 0;
}

static inline bool IsRepeatStick(atn::Pad::Key key) {
    bool result = IsStickEnabled();
    if (result) {
        result = atn::Pad::IsRepeat(key);
    }
    return result;
}

static inline bool IsRepeatUp() {
    bool result = atn::Pad::IsRepeat(atn::Pad::KEY_0);
    if (!result) {
        result = IsRepeatStick(atn::Pad::KEY_26);
    }
    return result;
}

static inline bool IsRepeatDown() {
    bool result = atn::Pad::IsRepeat(atn::Pad::KEY_1);
    if (!result) {
        result = IsRepeatStick(atn::Pad::KEY_25);
    }
    return result;
}

static inline bool IsRepeatLeft() {
    bool result = atn::Pad::IsRepeat(atn::Pad::KEY_2);
    if (!result) {
        result = IsRepeatStick(atn::Pad::KEY_23);
    }
    return result;
}

static inline bool IsRepeatRight() {
    bool result = atn::Pad::IsRepeat(atn::Pad::KEY_3);
    if (!result) {
        result = IsRepeatStick(atn::Pad::KEY_24);
    }
    return result;
}

int D2AMpMenuMessageList::MoveCursor(int count) {
    int result = 0;
    if (atn::Pad::instance_ == 0) {
        return 0;
    }
    int cursor = mCursor;
    int page = gMessagePage;
    if (IsRepeatUp()) {
        if (--mCursor < 0) {
            mCursor += atn::net::UserSetting::PAGE_SIZE;
        }
        Config::instance_->GetKeyInput().fn_80124BFC(atn::Pad::KEY_0, 1);
    } else if (IsRepeatDown()) {
        if (++mCursor >= atn::net::UserSetting::PAGE_SIZE) {
            mCursor -= atn::net::UserSetting::PAGE_SIZE;
        }
        Config::instance_->GetKeyInput().fn_80124BFC(atn::Pad::KEY_1, 1);
    } else if (IsRepeatLeft()) {
        if (--gMessagePage < 0) {
            gMessagePage += atn::net::UserSetting::PAGE_COUNT;
        }
        Config::instance_->GetKeyInput().fn_80124BFC(atn::Pad::KEY_2, 1);
    } else if (IsRepeatRight()) {
        if (++gMessagePage >= atn::net::UserSetting::PAGE_COUNT) {
            gMessagePage -= atn::net::UserSetting::PAGE_COUNT;
        }
        Config::instance_->GetKeyInput().fn_80124BFC(atn::Pad::KEY_3, 1);
    }
    if (cursor != mCursor || page != gMessagePage) {
        PlaySystemSe(3);
        mScrollTimer = 0.0f;
    }
    if (atn::Pad::IsPress(atn::Pad::KEY_4)) {
        PlaySystemSe(1);
        Config::instance_->GetKeyInput().fn_80124BFC(atn::Pad::KEY_4, 1);
        result = 1;
    } else if (atn::Pad::IsPress(atn::Pad::KEY_5)) {
        PlaySystemSe(2);
        Config::instance_->GetKeyInput().fn_80124BFC(atn::Pad::KEY_5, 1);
        result = 2;
    }
    return result;
}

void D2AMpMenuMessageList::UpdateList() {
    // The match starts soon.
    if (gNetManager != 0 && gNetManager->GetMemberNum() > 1 && gManager2->mState != STATE_PLAY &&
        gManager2->GetLobbyTimer() < 90) {
        SetState(STATE_CLOSE);
        return;
    }
    int input = MoveCursor(atn::net::UserSetting::PAGE_SIZE);
    if (atn::Pad::instance_ == 0) {
        return;
    }
    if (input == 1 || input == 2) {
        if (input == 1) {
            if (gManager2->fn_804E82C8(mCursor)) {
                SetState(STATE_CLOSE);
            }
        } else {
            SetState(STATE_CLOSE);
        }
    }
    if (Config::instance_->GetKeyInput().Press(0x34)) {
        PlaySystemSe(2);
        SetState(STATE_CLOSE);
    }
}

void D2AMpMenuMessageList::Draw() {
    for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
        if (*it != 0) {
            (*it)->SetFlag4();
        }
    }
    switch (mState) {
    case STATE_START:
    case STATE_SELECT:
        DrawList();
        break;
    }
}

void D2AMpMenuMessageList::DrawList() {
    char name[64];
    float scroll = 0.0f;
    float fade = 0.05f;
    float speed = 1.5f;
    float width = 220.0f;

    mBase->ClearFlag4();
    mBase->SetVInt("page", gMessagePage + 1, 0);
    if (mBase->GetTimer() < 2.0f) {
        return;
    }
    sprintf(name, "message_list%02d", mCursor + 1);
    atn::D2ARect rect = mBase->GetRect(name);
    rect.mField08 = 2.56f;
    rect.mField0C = 0.24f;
    rect.mField10 = -19.0f;
    mCursorMark->SetVRect("cursor_pos", rect);
    mCursorMark->ClearFlag4();
    mScrollTimer += 1.0f;
    scroll = mScrollTimer < 50.0f ? 0.0f : (mScrollTimer - 50.0f) * speed;
    atn::net::UserSetting& setting = gNetManager->GetUserData()->mSetting;
    for (int i = 0; i < atn::net::UserSetting::PAGE_SIZE; i++) {
        sprintf(name, "message_list%02d", i + 1);
        atn::D2ARect place = mBase->GetRect(name);
        place.mField00 += 4.0f;
        place.mField04 += 6.0f;
        const atn::net::MessageSlot& slot = setting.mMessages[i + gMessagePage * atn::net::UserSetting::PAGE_SIZE];
        const PlayMessage* message = gManager2->GetMessages().Get(slot.mCategory, slot.mIndex);
        if (message != 0 && message->GetText() != 0) {
            float offset = i == mCursor ? scroll : 0.0f;
            atn::DrawHelper::instance_->DrawFontSideFade(place.mField00 - offset, place.mField04, -100.0f, 17.0f, 17.0f,
                                                         message->GetText(), 0xFFFFFFFF, true, 1, 0.0f, false, 1, 0.0f, 0.0f,
                                                         0xFF000000, place.mField00 - width * fade, width, fade);
            if (i == mCursor &&
                scroll > atn::Font::instance_->GetFontSizeUnicode(17.0f, message->GetText(), true, 1, 0.0f)) {
                mScrollTimer = 0.0f;
            }
        }
    }
}

void D2AMpMenuMessageList::End() {
    DeleteTask();
}

}  // namespace MP

MP::D2AMpMenuMessageList* gD2AMpMenuMessageList;
int gMessagePage;
