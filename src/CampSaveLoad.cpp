#include "CampSaveLoad.h"

#include <revolution/OS.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "Config.h"
#include "GameLoadBackground.h"
#include "GameSaveBackground.h"
#include "GameSaveData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "MenuCommonTask.h"
#include "MenuSaveTask.h"
#include "MenuLoadTask.h"
#include "TutorialPopup.h"
#include "atn/Csv.h"
#include "atn/D2A_Common.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

extern GameSaveData* lbl_8087F460;  // save data for the next GameTask

int lbl_8087D990 = -1;
MenuSaveTask* MenuSaveTask::instance_;
MenuLoadTask* MenuLoadTask::instance_;

// Keys of the menu, 0 without a pad. Inlined everywhere; the names are descriptive.
static inline int IsPress(atn::Pad::Key key) {
    return atn::Pad::instance_ != 0 ? atn::Pad::instance_->Press(atn::Pad::PORT_0, key) : 0;
}

static inline bool IsRepeat(atn::Pad::Key key) {
    return atn::Pad::instance_ != 0 ? atn::Pad::instance_->Repeat(atn::Pad::PORT_0, key) : 0;
}

static inline bool IsOn(atn::Pad::Key key) {
    return atn::Pad::instance_ != 0 ? atn::Pad::instance_->On(atn::Pad::PORT_0, key) : 0;
}

// The key depends on the controller.
static inline int IsPressDelete() {
    if (atn::Pad::instance_ == 0) {
        return 0;
    }
    return atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0) ? IsPress(atn::Pad::KEY_14) : IsPress(atn::Pad::KEY_15);
}

static inline bool IsRepeatUp() {
    bool result = IsRepeat(atn::Pad::KEY_0);
    if (!result) {
        result = IsRepeat(atn::Pad::KEY_26);
    }
    return result;
}

static inline bool IsRepeatDown() {
    bool result = IsRepeat(atn::Pad::KEY_1);
    if (!result) {
        result = IsRepeat(atn::Pad::KEY_25);
    }
    return result;
}

static inline bool IsRepeatRight() {
    bool result = IsRepeat(atn::Pad::KEY_3);
    if (!result) {
        result = IsRepeat(atn::Pad::KEY_24);
    }
    return result;
}

static inline bool IsRepeatLeft() {
    bool result = IsRepeat(atn::Pad::KEY_2);
    if (!result) {
        result = IsRepeat(atn::Pad::KEY_23);
    }
    return result;
}

// 0x8011770C
MenuSaveTask* MenuSaveTask::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) MenuSaveTask(parent);
    }
    return instance_;
}

// Inlined in SetTask.
MenuSaveTask::MenuSaveTask(atn::Task* parent) : CampSaveLoad(parent) {
    mUnk48 = 0;
    mUnk70 = atn::D2A_Task::SetTask(this, "/data/d2anime/save_select.d2a", 0);
    mUnk70->SetTaskPause(1);
    mUnk4C = GameSaveTask::SetTask(this, GameTask::instance_ != 0 ? GameTask::instance_->mGameSaveBackground : 0);
    mUnk4C->mUnkD64 = 0;
}

// 0x801177E8
MenuSaveTask::~MenuSaveTask() {
    if (instance_ != 0) {
        instance_ = 0;
    }
}

// 0x801178F4
void MenuSaveTask::VFunc06() {
    lbl_8087D990 = mUnk150 != 0 ? mUnk128 : -1;
}

// 0x80117914
MenuLoadTask* MenuLoadTask::SetTask(atn::Task* parent, GameLoadTask* loadTask, GameLoadBackground* background) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) MenuLoadTask(parent, loadTask, background);
    }
    return instance_;
}

// Inlined in SetTask.
MenuLoadTask::MenuLoadTask(atn::Task* parent, GameLoadTask* loadTask, GameLoadBackground* background)
    : CampSaveLoad(parent) {
    mUnk48 = 1;
    mUnk70 = atn::D2A_Task::SetTask(this, "/data/d2anime/load_select.d2a", 0);
    mUnk70->SetTaskPause(1);
    mUnk50 = loadTask;
    if (loadTask == 0) {
        GameLoadTask::Option option("\0", 1);
        mUnk50 = GameLoadTask::SetTask(this, option);
    } else if (loadTask->mUnkD60 == 0) {
        loadTask->fn_803B8758(-1);
    }
    mUnk50->mUnkD64 = 0;
}

// 0x80117A48
MenuLoadTask::~MenuLoadTask() {
    if (instance_ != 0) {
        instance_ = 0;
    }
}

// 0x80117B54
CampSaveLoad::CampSaveLoad(atn::Task* parent)
    : atn::Task(parent),
      mUnk4C(0),
      mUnk50(0),
      mUnk54(0),
      mUnk128(1),
      mUnk138(0),
      mUnk13C(STATE_OPEN),
      mUnk148(0),
      mUnk150(0),
      mUnk154(0),
      mUnk158(0),
      mUnk15C(0),
      mUnk160(0),
      mUnk164(0),
      mUnk168(0),
      mUnk16C(0),
      mUnk170(0),
      mUnk174(0),
      mUnk4B0(0),
      mUnk4B4(0) {
    mUnk4AC.fn_80470364("/preload/saveload.pk", 0, 0, 1);
    mUnk130 = 0;
    mUnk12C = 0;
    mUnk134 = 0;
    if (Config::instance_ != 0) {
        mUnk174 = Config::instance_->mUnk1140;
        mUnk128 = Config::instance_->mUnk113C - 1;
    }
    mUnk178 = 0;
    mUnk58 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_event_icon_new_map_loop.d2a", 0);
    mUnk58->SetTaskPause(1);
    mUnk5C = atn::D2A_Task::SetTask(this, "/data/d2anime/save_info_bar.d2a", 0);
    mUnk5C->SetTaskPause(1);
    mUnk60 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info.d2a", 0);
    mUnk60->SetTaskPause(1);
    mUnk64 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info2.d2a", 0);
    mUnk64->SetTaskPause(1);
    mUnk68 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info5.d2a", 0);
    mUnk68->SetTaskPause(1);
    mUnk118[0].mUnk00 = atn::D2A_Task::SetTask(this, "/data/d2anime/save_arrow_l.d2a", 0);
    mUnk118[0].mUnk00->SetTaskPause(1);
    mUnk118[0].mUnk04 = 0;
    mUnk118[1].mUnk00 = atn::D2A_Task::SetTask(this, "/data/d2anime/save_arrow_r.d2a", 0);
    mUnk118[1].mUnk00->SetTaskPause(1);
    mUnk118[1].mUnk04 = 0;
    mUnk6C = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_cursor.d2a", 0);
    mUnk6C->SetTaskPause(1);
    for (int i = 0; i < PAGE_SLOT_NUM; i++) {
        mUnk74[i] = 0;
        mUnk94[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/save_select_icon.d2a", 0);
        mUnk94[i]->SetTaskPause(1);
        mUnkB4[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/save_select_nodata.d2a", 0);
        mUnkB4[i]->SetTaskPause(1);
        mUnkF4[i] = Layout::SetTask(this, "/data/d2anime/save_select_clear.d2a");
        mUnkF4[i]->SetTaskPause(1);
        mUnkD4[i] = 0;
    }
    mUnk114 = atn::D2A_Task::SetTask(this, "/data/d2anime/save_select_icon2.d2a", 0);
    mUnk114->SetTaskPause(1);
    mUnk4B8.VFunc01("database/saveload/story_log_message_xx.u16");
    mUnk4C8 = 0.0f;
}

// 0x80117EF4
CampSaveLoad::~CampSaveLoad() {
    mUnk4C0.Destroy();
}

// 0x80117FE4
bool CampSaveLoad::Query() {
    if (mUnk54 == 0) {
        mUnk54 = 1;
    } else if (mUnk54 == 1) {
        if (mUnk50 == 0 || !mUnk50->IsQueriedTask() || mUnk50->fn_803B87A8() == 0) {
            for (int i = 0; i < SLOT_NUM; i++) {
                const GameSaveDataHeader& header = GetHeader(i);
                if (header.IsEnable()) {
                    const MapIdTable* map = db::GetMapIdTableFromId(header.mMapNo.mType, header.mMapNo.mId, header.mMapNo.mSubId);
                    if (map != 0 && strcmp(map->mUnk70, "\0") != 0) {
                        std::string name = "data/texture/";
                        name += map->mUnk70;
                        name += ".texture";
                        mUnk17C[i].LoadRequest(name.c_str());
                    }
                }
            }
            mUnk54 = 2;
        }
    } else if (IsChildTaskAllQueried() && !mUnk4B8.IsLoading()) {
        fn_8011B8D4((const wchar_t*)mUnk4B8.GetBuffer(), mUnk4B8.GetSize() / sizeof(wchar_t));
        fn_804A3AF0(mUnk70, 0.0f, 1, 1.0f, 0);
        mUnk70->GetVars().SetVariableFloat("arrowR", 0.0f);
        mUnk70->GetVars().SetVariableFloat("arrowL", 0.0f);
        mUnk70->GetVars().SetVariableFloat("frameOn", 0.0f);
        for (int i = 0; i < 2; i++) {
            fn_804A3AF0(mUnk118[i].mUnk00, 0.0f, 1, 1.0f, 0);
        }
        fn_804A3AF0(mUnk58, 0.0f, 1, 1.0f, 1);
        fn_804A3AF0(mUnk5C, 0.0f, 1, -2.0f, 0);
        fn_804A3AF0(mUnk60, 0.0f, 1, -2.0f, 0);
        fn_804A3AF0(mUnk64, 0.0f, 1, -2.0f, 0);
        fn_804A3AF0(mUnk68, 0.0f, 1, -2.0f, 0);
        mUnk64->GetVars().SetVariableFloat("frameOn", 0.0f);
        mUnk68->GetVars().SetVariableFloat("frameOn", 0.0f);
        fn_804A3AF0(mUnk6C, 0.0f, 1, 1.0f, 1);
        for (int i = 0; i < PAGE_SLOT_NUM; i++) {
            fn_804A3AF0(mUnk94[i], 0.0f, 1, 0.0f, 0);
            fn_804A3AF0(mUnkB4[i], 0.0f, 1, 0.0f, 0);
            fn_804A3B60(mUnkF4[i], 0.0f, 1, 0.0f, 0);
            mUnk94[i]->FreezeTask();
            mUnkB4[i]->FreezeTask();
            mUnkF4[i]->FreezeTask();
        }
        fn_804A3AF0(mUnk114, 0.0f, 1, 0.0f, 0);
        fn_80119030(STATE_OPEN, 0);
        mUnk138 = 1;
        mUnk4C8 = 0.0f;
        if (mUnk128 < 0) {
            mUnk134 = 0;
            mUnk12C = 0;
            mUnk130 = 0;
        } else {
            mUnk134 = mUnk128 / PAGE_SLOT_NUM;
            mUnk12C = mUnk128 % PAGE_SLOT_NUM % COLUMN_NUM;
            mUnk130 = mUnk128 % PAGE_SLOT_NUM / COLUMN_NUM;
        }
        for (int i = 1; i < PAGE_SLOT_NUM + 1; i++) {
            int slot = i + mUnk134 * PAGE_SLOT_NUM;
            fn_8011B018(slot, GetHeader(slot));
        }
        mUnk4AC.fn_80470528();
        return true;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0x391) > 0) {
        atn::GraphicsDevice* device = atn::GraphicsDevice::instance_;
        atn::DrawHelper::instance_->DrawD2Rect(0.0f, 0.0f, 100.0f, device->GetWidth(), device->GetHeight(), 0xFF000000);
    }
    return false;
}

// The slot under the cursor. Inlined in 0x801185E0 and 0x801191A8.
inline void CampSaveLoad::UpdateSlot() {
    int old = mUnk128;
    mUnk128 = mUnk134 * PAGE_SLOT_NUM + mUnk130 * COLUMN_NUM + mUnk12C + 1;
    if (mUnk134 == 2) {
        mUnk128 = 0;
    }
    if (old != mUnk128) {
        mUnk4C8 = 0.0f;
    }
}

// 0x801185E0
void CampSaveLoad::LoopExecute() {
    UpdateSlot();
    if (atn::Pad::instance_ == 0) {
        return;
    }
    float warning = 0.0f;
    if (mUnk164 > 0) {
        if (mUnk164 != 45) {
            warning = 1.0f;
        }
        mUnk164--;
    }
    if (mUnk70 != 0) {
        mUnk70->SetVariableFloat("dispWarning", warning);
    }
    for (int i = 0; i < 2; i++) {
        atn::D2A_Task* arrow = mUnk118[i].mUnk00;
        if (arrow->GetTimer() >= 15.0f) {
            if (mUnk118[i].mUnk04 != 0) {
                arrow->SetTimerStep(1.0f);
                if (arrow->IsFinished()) {
                    mUnk118[i].mUnk04 = 0;
                }
            } else {
                arrow->SetTimer(15.0f);
                arrow->SetTimerStep(0.0f);
            }
        }
    }
    switch (mUnk13C) {
    case STATE_OPEN:
        if (mUnk70->GetTimer() >= 15.0f) {
            fn_80119030(STATE_SELECT, 0);
        }
        break;
    case STATE_SELECT:
        fn_801191A8();
        break;
    case STATE_CONFIRM:
        fn_8011979C();
        break;
    case STATE_WARNING:
        fn_8011968C();
        break;
    case STATE_ACCESS:
        fn_8011999C();
        break;
    case STATE_SAVED:
        if (IsPress(atn::Pad::KEY_4) || IsPress(atn::Pad::KEY_5)) {
            fn_80119030(STATE_CLOSE, 0);
        }
        break;
    case STATE_DELETED:
        if (IsPress(atn::Pad::KEY_4) || IsPress(atn::Pad::KEY_5)) {
            fn_80117228(1);
            fn_80119030(STATE_SELECT, 0);
        }
        break;
    }
    if (mUnk70 != 0) {
        if (mUnk48 == 0) {
            mUnk70->SetVariableString("titleName", L"SAVE DATA");
        } else {
            mUnk70->SetVariableString("titleName", L"LOAD DATA");
        }
    }
    fn_8011AD38();
    if (mUnk178 != 0 && mUnk178->IsQueriedTask()) {
        mUnk178->SetTaskPause(0);
        if (mUnk178->mState == TutorialPopup::STATE_END) {
            mUnk178->DeleteTask();
            mUnk178 = 0;
        }
    }
}

// The text for the place in the story, 0 if there is none. Inlined in 0x801189B4, the name is descriptive.
inline const wchar_t* CampSaveLoad::FindStoryLog(int type, int story) {
    const wchar_t* text = 0;
    for (unsigned int i = 0; i < mUnk4C0.size(); i++) {
        const StoryLog& log = mUnk4C0[i];
        if (log.mStart <= story && story < log.mEnd) {
            if (log.mUnk08 <= 0 && text == 0) {
                text = log.mText.c_str();
            } else if (log.mUnk08 == type) {
                text = log.mText.c_str();
            }
        }
    }
    return text;
}

// The same for a saved game. Inlined in 0x801189B4.
inline const wchar_t* CampSaveLoad::GetStoryLog(const GameSaveDataHeader& header) {
    bool isValid = header.IsEnable();
    if (isValid) {
        isValid = !header.fn_803BEB54();
    }
    if (isValid) {
        return FindStoryLog(header.mUnk7C, header.mSceneNo);
    }
    return 0;
}

// 0x801189B4
void CampSaveLoad::Draw() {
    fn_80119F0C();
    fn_8011A4D0();
    if (mUnk60 != 0) {
        if (mUnk13C == STATE_WARNING && mUnk170 != 2) {
            mUnk60->SetTimerStep(2.0f);
        } else {
            mUnk60->SetTimerStep(-2.0f);
        }
    }
    mUnk4C8 += IsOn(atn::Pad::KEY_9) ? 3.0f : 1.5f;
    float scroll = mUnk4C8 < 50.0f ? 0.0f : mUnk4C8 - 50.0f;
    const wchar_t* text = GetStoryLog(GetHeader(mUnk128));
    if (text != 0) {
        atn::D2ARect rect;
        atn::Color color;
        atn::D2AParam param;
        atn::D2AOutTransform transform;
        mUnk5C->GetPlacement("StoryLog", &rect, &color, &param, &transform);
        float fade = 0.05f;
        float width = atn::Font::instance_->GetFontSizeUnicode(
            rect.mField08, mUnk5C->GetVars().GetVariableString("logText")->GetValue(0, 0).c_str(), true, 1, 0.0f);
        mUnk5C->GetVars().SetVariableColor("logColor", 0.0f, 0);
        atn::DrawHelper::instance_->fn_80061AE4(
            rect.mField00 - scroll, rect.mField04, rect.mField10, rect.mField08, rect.mField0C, text, color.ToArgb(),
            true, 1, 0.0f, false, 1, transform.mField00, transform.mField04, transform.mColor.ToArgb(),
            rect.mField00 - width * fade, width, fade);
        if (scroll > atn::Font::instance_->GetFontSizeUnicode(rect.mField08, text, true, 1, 0.0f)) {
            mUnk4C8 = 0.0f;
        }
    } else {
        mUnk5C->GetVars().SetVariableColor("logColor", 0.0f, 0);
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0x391) > 0) {
        atn::GraphicsDevice* device = atn::GraphicsDevice::instance_;
        atn::DrawHelper::instance_->DrawD2Rect(0.0f, 0.0f, 100.0f, device->GetWidth(), device->GetHeight(), 0xFF000000);
    }
}

// 0x80119030
void CampSaveLoad::fn_80119030(int state, int arg) {
    mUnk140 = mUnk13C;
    mUnk13C = state;
    mUnk144 = arg;
    switch (state) {
    case STATE_OPEN:
        fn_80117228(31);
        VFunc05();
        break;
    case STATE_CONFIRM:
        if (mUnk16C == 0) {
            mUnk148 = 0;
            if (mUnk48 == 1 && mUnk174 == 0 && fn_8011BBD0(mUnk128)) {
                mUnk178 = TutorialPopup::SetTask(this, 437, 0);
                mUnk178->SetTaskPause(1);
                if (Config::instance_ != 0) {
                    Config::instance_->mUnk1140 = true;
                }
                mUnk174 = 1;
            }
        } else {
            mUnk148 = 1;
        }
        break;
    case STATE_ACCESS:
        mUnk14C = 0;
        break;
    case STATE_CLOSE:
        VFunc06();
        if (mUnk48 == 0 && GameTask::instance_ != 0 && mUnk4B0 == 0) {
            GameTask::instance_->fn_8036E964();
        }
        break;
    case STATE_SAVED:
    case STATE_LOADED:
        mUnk150 = 1;
        break;
    }
}

// 0x801191A0
void CampSaveLoad::VFunc05() {}

// 0x801191A4
void CampSaveLoad::VFunc06() {}

// 0x801191A8
void CampSaveLoad::fn_801191A8() {
    if (IsPress(atn::Pad::KEY_4)) {
        if (mUnk48 == 1) {
            if (!mUnk50->mUnk4C[mUnk128].IsEnable()) {
                fn_80117228(11);
            } else {
                mUnk16C = 0;
                fn_80117228(1);
                fn_80119030(STATE_CONFIRM, 0);
            }
        } else {
            mUnk16C = 0;
            fn_80117228(1);
            fn_80119030(STATE_CONFIRM, 0);
        }
    } else if (IsPress(atn::Pad::KEY_5)) {
        if (GameTask::instance_ != 0) {
            if (GameTask::instance_->GetGlobalFlag(0x391) > 0) {
                mUnk16C = 2;
                fn_80117228(2);
                fn_80119030(STATE_CONFIRM, 0);
            } else {
                fn_80117228(32);
                fn_80119030(STATE_CLOSE, 0);
            }
        } else {
            fn_80117228(32);
            fn_80119030(STATE_CLOSE, 0);
        }
    } else if (IsPressDelete()) {
        if (!GetHeader(mUnk128).IsEnable()) {
            fn_80117228(11);
        } else if (mUnk128 == 0) {
            fn_80119030(STATE_WARNING, 1);
            fn_80117228(11);
            if (mUnk60 != 0) {
                mUnk60->GetVars().SetVariableString("warning_msg", fn_80116FC0(1, 282));
            }
            mUnk170 = 1;
        } else {
            mUnk16C = 1;
            fn_80117228(1);
            fn_80119030(STATE_CONFIRM, 0);
        }
    } else {
        int oldPage = mUnk134;
        fn_8011B570();
        if (oldPage != mUnk134) {
            UpdateSlot();
            int move = mUnk134 - oldPage;
            if ((move < 0 ? -move : move) > 1) {
                move = -move;
            }
            if (move > 0) {
                mUnk118[1].mUnk00->SetTimer(15.0f);
                mUnk118[1].mUnk04 = 1;
            } else {
                mUnk118[0].mUnk00->SetTimer(15.0f);
                mUnk118[0].mUnk04 = 1;
            }
            if (mUnk134 == 2) {
                fn_8011B018(0, GetHeader(0));
                GameSaveDataHeader header;
                for (int i = 2; i < PAGE_SLOT_NUM + 1; i++) {
                    fn_8011B018(i + mUnk134 * PAGE_SLOT_NUM, header);
                }
            } else {
                for (int i = 1; i < PAGE_SLOT_NUM + 1; i++) {
                    int slot = i + mUnk134 * PAGE_SLOT_NUM;
                    fn_8011B018(slot, GetHeader(slot));
                    mUnk74[i - 1]->SetTimer(15.0f);
                }
            }
        }
    }
}

// 0x8011968C
void CampSaveLoad::fn_8011968C() {
    if (IsPress(atn::Pad::KEY_4) || IsPress(atn::Pad::KEY_5)) {
        if (mUnk128 == 0 || mUnk48 != 1 || mUnk16C != 0 || mUnk170 != 2) {
            fn_80119030(STATE_SELECT, 0);
            fn_80117228(2);
        } else {
            mUnk16C = 1;
            fn_80117228(1);
            fn_80119030(STATE_CONFIRM, 0);
        }
        mUnk170 = 0;
    }
}

// 0x8011979C
void CampSaveLoad::fn_8011979C() {
    if (IsPress(atn::Pad::KEY_4)) {
        if (mUnk148 == 0) {
            if (mUnk16C == 0) {
                if (Config::instance_ != 0) {
                    Config::instance_->mUnk113C = mUnk128;
                }
                if (mUnk48 == 0) {
                    mUnk4C->fn_803B7FC8(mUnk128);
                } else {
                    mUnk50->fn_803B3270(mUnk128);
                }
                fn_80119030(STATE_ACCESS, 0);
                fn_80117228(1);
            } else if (mUnk16C == 2) {
                fn_80119030(STATE_CLOSE, 0);
                fn_80117228(1);
            } else {
                if (mUnk48 == 0) {
                    mUnk4C->fn_803B807C(mUnk128);
                } else {
                    mUnk50->fn_803B3310(mUnk128);
                }
                fn_80119030(STATE_ACCESS, 0);
                fn_80117228(1);
            }
        } else {
            fn_80119030(STATE_SELECT, 0);
            fn_80117228(2);
        }
    } else if (IsPress(atn::Pad::KEY_5)) {
        fn_80119030(STATE_SELECT, 0);
        fn_80117228(2);
    } else {
        mUnk154 = mUnk148;
        mUnk158 = 2;
        fn_8011B3D8(1);
        mUnk148 = mUnk154;
    }
}

// 0x8011999C
void CampSaveLoad::fn_8011999C() {
    mUnk14C++;
    if (mUnk16C == 0) {
        if (mUnk48 == 0) {
            GameSaveBackground* background = mUnk4C->mUnkD70;
            if (!background->mUnk154) {
                if (background->GetLastError() == 0) {
                    fn_8011B018(mUnk128, mUnk4C->mUnk4C[mUnk128]);
                    fn_80119030(STATE_SAVED, 0);
                    fn_80117228(12);
                } else {
                    fn_80119030(STATE_WARNING, 1);
                    fn_80117228(11);
                    if (mUnk60 != 0) {
                        mUnk60->GetVars().SetVariableString("warning_msg", fn_80116FC0(1, 284));
                    }
                    mUnk170 = 1;
                }
            }
        } else {
            GameLoadBackground* background = mUnk50->mUnk14F60;
            if (!background->mUnk154) {
                if (background->GetLastError() != 0) {
                    fn_80119030(STATE_WARNING, 1);
                    fn_80117228(11);
                    if (mUnk60 != 0) {
                        mUnk60->GetVars().SetVariableString("warning_msg", fn_80116FC0(1, 286));
                    }
                    mUnk170 = 1;
                } else {
                    mUnk50->fn_803B2FBC(mUnk128);
                    if (GetHeader(mUnk128).fn_803BEB54() || lbl_8087F460->fn_803BE854()) {
                        fn_80119030(STATE_WARNING, 1);
                        fn_80117228(11);
                        if (mUnk64 != 0) {
                            mUnk64->GetVars().SetVariableFloat("ynOn", 0.0f);
                            mUnk64->GetVars().SetVariableFloat("checkSubType", 0.0f);
                            mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 283));
                        }
                        if (lbl_8087F460 != 0) {
                            delete lbl_8087F460;
                            lbl_8087F460 = 0;
                        }
                        mUnk170 = 2;
                    } else {
                        fn_80119030(STATE_LOADED, 0);
                        fn_80117228(12);
                    }
                }
            }
        }
    } else {
        if (mUnk48 == 0) {
            GameSaveBackground* background = mUnk4C->mUnkD70;
            if (!background->mUnk154) {
                if (background->GetLastError() == 0) {
                    fn_8011B018(mUnk128, mUnk4C->mUnk4C[mUnk128]);
                    fn_80119030(STATE_DELETED, 0);
                    fn_80117228(12);
                } else {
                    fn_80119030(STATE_WARNING, 1);
                    fn_80117228(11);
                    if (mUnk60 != 0) {
                        mUnk60->GetVars().SetVariableString("warning_msg", fn_80116FC0(1, 288));
                    }
                    mUnk170 = 1;
                }
            }
        } else {
            GameLoadBackground* background = mUnk50->mUnk14F60;
            if (!background->mUnk154) {
                if (background->GetLastError() == 0) {
                    fn_8011B018(mUnk128, mUnk50->mUnk4C[mUnk128]);
                    fn_80119030(STATE_DELETED, 0);
                    fn_80117228(12);
                } else {
                    fn_80119030(STATE_WARNING, 1);
                    fn_80117228(11);
                    if (mUnk60 != 0) {
                        mUnk60->GetVars().SetVariableString("warning_msg", fn_80116FC0(1, 288));
                    }
                    mUnk170 = 1;
                }
            }
        }
    }
}

// 0x80119F0C
void CampSaveLoad::fn_80119F0C() {
    if (mUnk5C == 0) {
        return;
    }
    const GameSaveDataHeader& header = GetHeader(mUnk128);
    if (header.IsEnable()) {
        if (!header.fn_803BEB54()) {
            mUnk5C->SetTimerStep(2.0f);
            const MapIdTable* map = db::GetMapIdTableFromId(header.mMapNo.mType, header.mMapNo.mId, header.mMapNo.mSubId);
            if (map != 0) {
                mUnk5C->GetVars().SetVariableString("mapName", map->mName);
                mUnk5C->fn_801F4CB4("act", header.mSceneNo / 100000, 0);
                atn::d2a::VarString* text = mUnk5C->GetVars().GetVariableString("string0017_01(1)");
                if (text != 0) {
                    float width = atn::Font::instance_->GetFontSizeUnicode(16.0f, text->GetValue(0, 0).c_str(), true, 4,
                                                                           0.0f);
                    mUnk5C->GetVars().SetVariablePos("pos0007", -100.0f + width, 0);
                }
            }
            int level = header.mMembers.mMembers[0].mLevel;
            for (int i = 0; i < 7; i++) {
                if (header.mMembers.mMembers[i].mCharaId == 1) {
                    level = header.mMembers.mMembers[i].mLevel;
                    break;
                }
            }
            mUnk5C->fn_801F4CB4("level", level, 0);
            if (mUnk48 == 1) {
                mUnk5C->GetVars().SetVariableString("saveloadType", fn_80116FC0(0, 10103));
            } else {
                mUnk5C->GetVars().SetVariableString("saveloadType", fn_80116FC0(0, 10102));
            }
            wchar_t text[0x100];
            wchar_t date[0x100];
            switch (atn::fn_8006BA30()) {
            case 2:
                atn::swprintf(date, L"%d.%d.%d", header.mTime.mday, header.mTime.month + 1, header.mTime.year);
                break;
            case 4:
                atn::swprintf(date, L"%d-%d-%d", header.mTime.mday, header.mTime.month + 1, header.mTime.year);
                break;
            default:
                atn::swprintf(date, L"%d/%d/%d", header.mTime.mday, header.mTime.month + 1, header.mTime.year);
                break;
            }
            atn::swprintf(text, L"%s %2d:%02d", date, header.mTime.hour, header.mTime.min);
            mUnk5C->GetVars().SetVariableString("day", text);
            mUnk5C->SetVString("time", "");
            // Not used, but the function converts it.
            float hour = header.mTime.hour;
            mUnk5C->SetVString("ampm", "");
            int seconds = header.mUnk70 / 30;
            int minutes = seconds / 60;
            atn::swprintf(text, L"%d:%02d:%02d", minutes / 60, minutes % 60, seconds % 60);
            mUnk5C->GetVars().SetVariableString("playTime", text);
        } else {
            mUnk5C->SetTimerStep(2.0f);
            mUnk5C->GetVars().SetVariableString("mapName", L"");
            mUnk5C->fn_801F4CB4("act", 0, 0);
            mUnk5C->fn_801F4CB4("level", 0, 0);
            if (mUnk48 == 1) {
                mUnk5C->GetVars().SetVariableString("saveloadType", fn_80116FC0(0, 10103));
            } else {
                mUnk5C->GetVars().SetVariableString("saveloadType", fn_80116FC0(0, 10102));
            }
            mUnk5C->GetVars().SetVariableString("day", L"");
            mUnk5C->GetVars().SetVariableString("time", L"0:00");
            mUnk5C->GetVars().SetVariableString("ampm", GameTextList::GetInstance()->GetText(454));
            mUnk5C->SetVString("playTime", "0:00:00");
        }
    } else {
        mUnk5C->SetTimerStep(-2.0f);
    }
}

// 0x8011A4D0
void CampSaveLoad::fn_8011A4D0() {
    if (mUnk64 == 0 || mUnk58 == 0) {
        return;
    }
    int isOlder = 0;
    mUnk58->FreezeTask();
    mUnk6C->FreezeTask();
    mUnk58->GetVars().SetVariableString("string0001(1)", L"");
    mUnk58->GetVars().SetVariableString("string0002(1)", L"");
    mUnk58->SetVariableUv("btnUv", Config::instance_->mUnk48C.fn_80124C6C(0));
    mUnk58->SetVariableUv("btnUvMask", Config::instance_->mUnk48C.fn_80124C6C(0));
    mUnk58->GetVars().SetVariablePos("pos0001(2)", 12.0f, 2);
    mUnk58->GetVars().SetVariablePos("pos0007(2)", -101.0f, 4);
    mUnk58->GetVars().SetVariablePos("pos0007(2)", 320.0f, 0);
    mUnk58->GetVars().SetVariablePos("pos0007(2)", 230.0f, 1);
    if (mUnk13C == STATE_CONFIRM) {
        const GameSaveDataHeader& header = GetHeader(mUnk128);
        if (mUnk16C == 0) {
            if (mUnk48 == 1) {
                isOlder = fn_8011BBD0(mUnk128);
                if (!isOlder) {
                    mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 285));
                }
            } else if (header.IsEnable()) {
                mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 276));
            } else {
                mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 277));
            }
        } else if (mUnk16C == 2) {
            mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 281));
        } else {
            mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 278));
        }
        atn::D2A_Task* task = mUnk64;
        if (isOlder) {
            task = mUnk68;
        }
        task->SetVariableFloat("ynOn", 1.0f);
        task->SetVariableFloat("checkSubType", 0.0f);
        task->SetTimerStep(2.0f);
        if (task->IsFinished()) {
            mUnk6C->MeltTask();
            char name[0x40];
            sprintf(name, "cursor_point%d", mUnk148 + 1);
            atn::D2ARect rect = task->GetRect(name);
            mUnk6C->GetVars().SetVariablePos("cursor_pos", rect.mField00, 0);
            mUnk6C->GetVars().SetVariablePos("cursor_pos", rect.mField04, 1);
            mUnk6C->GetVars().SetVariablePos("cursor_pos", rect.mField10, 4);
            mUnk6C->GetVars().SetVariableFloat("wRate", rect.mField08);
            mUnk6C->GetVars().SetVariableFloat("hRate", rect.mField0C);
        }
    } else if (mUnk13C == STATE_WARNING) {
        if (mUnk170 != 2) {
            mUnk64->SetTimerStep(-2.0f);
            mUnk68->SetTimerStep(-2.0f);
        } else {
            mUnk64->SetTimerStep(2.0f);
            mUnk68->SetTimerStep(-2.0f);
        }
    } else if (mUnk13C == STATE_ACCESS) {
        std::wstring text;
        if (mUnk16C == 0) {
            if (mUnk48 == 0) {
                text = fn_80116FC0(0, 200);
            } else {
                text = fn_80116FC0(0, 201);
            }
        } else {
            text = fn_80116FC0(0, 202);
        }
        mUnk64->GetVars().SetVariableFloat("ynOn", 0.0f);
        mUnk64->GetVars().SetVariableFloat("checkSubType", 0.0f);
        mUnk64->GetVars().SetVariableString("check_msg", text.c_str());
    } else if (mUnk13C == STATE_SAVED) {
        mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 280));
        mUnk64->SetTimerStep(2.0f);
        mUnk64->GetVars().SetVariableFloat("ynOn", 0.0f);
        mUnk64->GetVars().SetVariableFloat("checkSubType", 0.0f);
        if (mUnk64->IsFinished()) {
            mUnk58->MeltTask();
        }
    } else if (mUnk13C == STATE_DELETED) {
        mUnk64->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 287));
        mUnk64->SetTimerStep(2.0f);
        mUnk64->GetVars().SetVariableFloat("ynOn", 0.0f);
        mUnk64->GetVars().SetVariableFloat("checkSubType", 0.0f);
        if (mUnk64->IsFinished()) {
            mUnk58->MeltTask();
        }
    } else {
        mUnk64->SetTimerStep(-2.0f);
        mUnk68->SetTimerStep(-2.0f);
    }
}

// 0x8011AD38
void CampSaveLoad::fn_8011AD38() {
    atn::D2A_Task* base = mUnk70;
    for (int i = 0; i < PAGE_SLOT_NUM; i++) {
        char name[0x40];
        sprintf(name, "save_data%02d", i);
        atn::D2ARect rect = base->GetRect(name);
        rect.mField08 = 1.0f;
        rect.mField0C = 1.0f;
        mUnk74[i]->fn_801F4728("basePoint", rect);
        mUnkF4[i]->SetVariableRect("basePoint", rect);
        float last = mUnk74[i]->GetLastFrame();
        float timer = mUnk74[i]->GetTimer();
        if (mUnk13C == STATE_OPEN) {
            mUnk74[i]->SetTimer(MIN(15.0f, timer + 1.0f));
        } else if ((mUnk128 - 1) % PAGE_SLOT_NUM == i) {
            mUnk74[i]->SetTimer(MAX(15.0f, MIN(last, timer + 1.0f)));
        } else if (mUnk128 == 0 && i == 0) {
            mUnk74[i]->SetTimer(MAX(15.0f, MIN(last, timer + 1.0f)));
            mUnk74[i]->GetVars().SetVariablePos("basePoint", 270.0f, 0);
            mUnk74[i]->GetVars().SetVariablePos("basePoint", 160.0f, 1);
            mUnk74[i]->GetVars().SetVariablePos("basePoint", 1.5f, 2);
            mUnk74[i]->GetVars().SetVariablePos("basePoint", 1.5f, 3);
            mUnkF4[i]->SetVariablePos("basePoint", 270.0f, 0);
            mUnkF4[i]->SetVariablePos("basePoint", 160.0f, 1);
            mUnkF4[i]->SetVariablePos("basePoint", 1.5f, 2);
            mUnkF4[i]->SetVariablePos("basePoint", 1.5f, 3);
        } else {
            mUnk74[i]->SetTimer(MAX(15.0f, timer - 1.0f));
        }
        mUnkF4[i]->FreezeTask();
        if (mUnkD4[i] != 0 && mUnk74[i]->GetTimer() >= 15.0f) {
            mUnkF4[i]->MeltTask();
        }
    }
}

// 0x8011B018
void CampSaveLoad::fn_8011B018(int slot, const GameSaveDataHeader& header) {
    int index = slot == 0 ? 0 : (slot - 1) % PAGE_SLOT_NUM;
    if (header.IsEnable()) {
        atn::D2A_Task* task = slot == 0 ? mUnk114 : mUnk94[index];
        task->fn_801F4CB4("indexStr", slot, -2);
        wchar_t text[0x100];
        int seconds = header.mUnk70 / 30;
        int minutes = seconds / 60;
        atn::swprintf(text, L"%d:%02d:%02d", minutes / 60, minutes % 60, seconds % 60);
        task->SetVariableString("dayStr", text);
        const MapIdTable* map = db::GetMapIdTableFromId(header.mMapNo.mType, header.mMapNo.mId, header.mMapNo.mSubId);
        if (map != 0 && strcmp(map->mUnk70, "\0") != 0) {
            std::string name = "data/texture/";
            name += map->mUnk70;
            name += ".texture";
            task->fn_801F4D80("thumbnail", name.c_str());
        }
        mUnk74[index] = task;
        task->MeltTask();
        mUnkB4[index]->FreezeTask();
        mUnkD4[index] = header.mUnk78 != 0;
        if (index == 0) {
            if (slot == 0) {
                mUnk94[index]->FreezeTask();
            } else {
                mUnk114->FreezeTask();
            }
        }
    } else {
        mUnkB4[index]->fn_801F4CB4("indexStr", slot, -2);
        mUnk74[index] = mUnkB4[index];
        mUnk94[index]->FreezeTask();
        mUnkB4[index]->MeltTask();
        mUnkD4[index] = 0;
        if (index == 0) {
            mUnk114->FreezeTask();
        }
    }
    if (slot >= SLOT_NUM) {
        mUnk74[index]->FreezeTask();
    } else {
        mUnk74[index]->MeltTask();
    }
}

// 0x8011B3D8
void CampSaveLoad::fn_8011B3D8(int loop) {
    if (IsRepeatUp()) {
        mUnk154--;
        if (mUnk154 < 0) {
            if (loop) {
                mUnk154 = mUnk158 - 1;
            } else {
                mUnk154 = 0;
            }
        }
        fn_80117228(3);
    } else if (IsRepeatDown()) {
        mUnk154++;
        if (mUnk154 >= mUnk158) {
            if (loop) {
                mUnk154 = 0;
            } else {
                mUnk154 = mUnk158 - 1;
            }
        }
        fn_80117228(3);
    }
}

// Page with the automatic save only. Inlined in 0x8011B570.
inline bool CampSaveLoad::IsLastPage() const {
    return mUnk48 == 1 && mUnk134 == 2;
}

// 0x8011B570
void CampSaveLoad::fn_8011B570() {
    if (IsRepeatUp()) {
        mUnk130--;
        if (mUnk130 < 0) {
            mUnk130 += 2;
        }
        fn_80117228(3);
    } else if (IsRepeatDown()) {
        mUnk130++;
        if (mUnk130 >= 2) {
            mUnk130 -= 2;
        }
        fn_80117228(3);
    } else if (IsRepeatRight()) {
        mUnk12C++;
        int columns = IsLastPage() ? 1 : COLUMN_NUM;
        if (columns <= mUnk12C) {
            mUnk134 = (mUnk134 + 1) % GetPageNum();
            mUnk12C = 0;
        }
        fn_80117228(3);
    } else if (IsRepeatLeft()) {
        mUnk12C--;
        if (mUnk12C < 0) {
            int page = (mUnk48 == 1) + 1;
            if (mUnk134 > 0) {
                page = mUnk134 - 1;
            }
            mUnk134 = page;
            mUnk12C = IsLastPage() ? 0 : COLUMN_NUM - 1;
        }
        fn_80117228(3);
    }
    if (mUnk48 == 1 && mUnk134 == 2) {
        mUnk12C = 0;
        mUnk130 = 0;
    }
}

// 0x8011B8D4
void CampSaveLoad::fn_8011B8D4(const wchar_t* text, unsigned int length) {
    atn::CsvU csv(text, length);
    int count = 0;
    while (csv.NextLine()) {
        if (wcscmp(csv.GetNextCell(), L"") == 0) {
            int start = atn::atoi(csv.GetNextCell());
            int end = atn::atoi(csv.GetNextCell());
            if (start > 0 && end > 0) {
                count++;
            }
        }
    }
    mUnk4C0.Create(count);
    int index = 0;
    csv.SetData(text, length);
    while (csv.NextLine()) {
        if (wcscmp(csv.GetNextCell(), L"") == 0) {
            int start = atn::atoi(csv.GetNextCell());
            int end = atn::atoi(csv.GetNextCell());
            int type = atn::atoi(csv.GetNextCell());
            if (start > 0 && end > 0) {
                StoryLog& log = mUnk4C0[index];
                log.mStart = start;
                log.mEnd = end;
                log.mUnk08 = type;
                log.mText = csv.GetNextCell();
                index++;
            }
        }
    }
}

// 0x8011BBD0
int CampSaveLoad::fn_8011BBD0(int slot) {
    if (mUnk4B4 != 0) {
        return 0;
    }
    int isOlder = 0;
    const GameSaveDataHeader& header = GetHeader(slot);
    const GameSaveDataHeader& first = GetHeader(0);
    const OSCalendarTime& time = header.mTime;
    if (first.fn_803BEB54()) {
        isOlder = 0;
    } else if (slot == 0) {
        isOlder = 0;
    } else if (time.year < first.mTime.year) {
        isOlder = 1;
    } else if (first.mTime.year == time.year) {
        int seconds = (((time.yday + 1) * 24 + time.hour) * 60 + time.min) * 60 + time.sec;
        int firstSeconds =
            (((first.mTime.yday + 1) * 24 + first.mTime.hour) * 60 + first.mTime.min) * 60 + first.mTime.sec;
        if (seconds <= firstSeconds) {
            isOlder = 1;
        }
    }
    return isOlder;
}
