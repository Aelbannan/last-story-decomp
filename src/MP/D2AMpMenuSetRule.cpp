#include "MP/D2AMpMenuSetRule.h"

#include <stdio.h>

#include "MP/D2ACommonDialog.h"
#include "MP/D2AMpMenu.h"
#include "MP/Manager2.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/D2ARect.h"
#include "atn/SoundHandle.h"
#include "std/basic_string.h"

// The real names of these two classes are unknown; these are descriptive.
class MenuPad;       // the one-byte object made by 0x800A5508
class GameTextList;  // text table made by 0x8020C028

namespace atn {
class Font;
}  // namespace atn

extern MenuPad* lbl_8087EF70;
extern atn::Font* lbl_8087EEC8;

inline MenuPad* GetMenuPad() {
    return lbl_8087EF70;
}

extern "C" {
// Task and layout helpers
int CheckCommonTask__13GimmickCommonFv(atn::Task* task);  // IsChildTaskAllQueried__Q23atn4TaskFv
void fn_800D2338(atn::Task* task);                        // DeleteTask__Q23atn4TaskFv
atn::D2A_Task* D3CreateModel__3atnFPQ23atn7D3AnimePci(    // SetTask__Q23atn8D2A_TaskFPQ23atn4TaskPCci
    atn::Task* parent, const char* name, int flag);
void fn_801F4728(atn::D2A_Task* task, const char* name, const atn::D2ARect* rect);
std::wstring fn_800A4450(atn::d2a::VarString* var, int frame, int index);
// GetFontSizeUnicode__Q23atn4FontFfPCwbif
float fn_8006EF48(atn::Font* font, float size, const wchar_t* text, bool proportional, int, float);
void fn_800DD3FC(wchar_t* buffer, const wchar_t* format, ...);

// Input (repeat and press) and menu sounds
int fn_800A55AC(MenuPad* pad, int port, int key);
int fn_800A555C(MenuPad* pad, int port, int key);
atn::SoundHandle fn_80117228(int sound);

// MenuCommonTask
void fn_804A3C24(MenuCommonTask* menu, const wchar_t* text, int);
void fn_804A53D4(MenuCommonTask* menu, int, int, const atn::D2ARect* rect, int);
void fn_804A5CD8(MenuCommonTask* menu, float offset);

// MP::D2ACommonDialog
int fn_804AC79C(MP::D2ACommonDialog* dialog);
int fn_804AC7EC(MP::D2ACommonDialog* dialog);
void fn_804AC96C(MP::D2ACommonDialog* dialog, int loop, float step, int, int);
void fn_804ACAF8(MP::D2ACommonDialog* dialog);
void fn_804ACD10(MP::D2ACommonDialog* dialog);
void fn_804ACDBC(MP::D2ACommonDialog* dialog);
void fn_804AD000(MP::D2ACommonDialog* dialog, const wchar_t* text, int);
}

struct GameTextEntry {
    int mUnk0;
    const wchar_t* mText;
};

// sizeof 0x1018
class GameTextList {
public:
    const wchar_t* GetText(int index) const {
        const wchar_t* text = mEntries[index].mText;
        if (text != 0) {
            return text;
        }
        return lbl_808813D0;
    }

private:
    GameTextEntry mEntries[515];
};

extern GameTextList* lbl_8087F1E4;

namespace MP {

static const int sTimeLimits[4] = {1, 3, 5, 10};  // minutes

D2AMpMenuSetRule* D2AMpMenuSetRule::fn_804CD97C(atn::Task* parent) {
    if (lbl_8087F5F0 == 0) {
        lbl_8087F5F0 = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuSetRule(parent);
    }
    return lbl_8087F5F0;
}

D2AMpMenuSetRule::D2AMpMenuSetRule(atn::Task* parent)
    : atn::Task(parent), mState(0), mPrevState(0), mUnk64(0), mCursor(0), mMode(0) {
    mRuleBase = D3CreateModel__3atnFPQ23atn7D3AnimePci(this, "/data/d2anime/online_rule_base.d2a", 0);
    mLayouts.push_back(mRuleBase);
    mInfoBack = D3CreateModel__3atnFPQ23atn7D3AnimePci(this, "/data/d2anime/online_info_back.d2a", 0);
    mLayouts.push_back(mInfoBack);
    for (int i = 0; i < ITEM_COUNT; i++) {
        mRuleList[i] = D3CreateModel__3atnFPQ23atn7D3AnimePci(this, "/data/d2anime/option_rule_list.d2a", 0);
        mLayouts.push_back(mRuleList[i]);
        mValues[i] = 0;
    }
    mLayouts.SetTaskPause(1);
}

D2AMpMenuSetRule::~D2AMpMenuSetRule() {
    mLayouts.clear();
    if (lbl_8087F5F0 != 0) {
        lbl_8087F5F0 = 0;
    }
}

// Moves the three rule lists onto their markers in the base layout.
void D2AMpMenuSetRule::PlaceRuleLists() {
    char name[64];
    atn::D2ARect rect;
    for (int i = 0; i < ITEM_COUNT; i++) {
        sprintf(name, "message_list%02d", i + 1);
        atn::D2A_Task* base = mRuleBase;
        rect = base->GetRect(name);
        rect.mField10 = -5.0f;
        fn_801F4728(mRuleList[i], "base_pos(1)", &rect);
    }
}

bool D2AMpMenuSetRule::Query() {
    if (CheckCommonTask__13GimmickCommonFv(this)) {
        mLayouts.SetTimerStep(0.0f);
        mLayouts.SetTaskPause(0);
        fn_804CECEC();
        PlaceRuleLists();
        atn::d2a::VarString* var = mInfoBack->mData.mVars.GetVariableString("string0007(1)");
        if (var != 0) {
            float width = fn_8006EF48(lbl_8087EEC8, 16.0f, fn_800A4450(var, 0, 0).c_str(), true, 1, 0.0f);
            mInfoBack->mData.mVars.SetVariablePos("pos0017", 590.0f - width, 0);
        }
        mState = 5;
        mPrevState = 5;
        return true;
    }
    return false;
}

void D2AMpMenuSetRule::fn_804CDE1C(int state) {
    if (mState != state && state >= 0) {
        int cursor = mCursor;
        mPrevState = mState;
        mCursor = 0;
        mState = state;
        if (mPrevState == 3) {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
        }
        switch (mState) {
        case 1:
            Slot5();
            atn::D2A_Task::Play(mRuleBase, 1.0f, 0);
            atn::D2A_Task::Play(mInfoBack, 1.0f, 0);
            fn_804CECEC();
            PlaceRuleLists();
            mCursor = 0;
            mInfoBack->mData.mVars.SetVariablePos("pos0007", -200.0f, 4);
            mInfoBack->mData.mVars.SetVariablePos("pos0017", -200.0f, 4);
            fn_804A5CD8(lbl_8087F580, -100.0f);
            break;
        case 2:
            mCursor = cursor;
            break;
        case 3:
            fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 0);
            fn_804ACD10(lbl_8087F588);
            fn_804AD000(lbl_8087F588, lbl_8087F1E4->GetText(446), 0);
            mCursor = cursor;
            break;
        case 4:
            Slot6();
            atn::D2A_Task::Play(mRuleBase, -1.0f, 0);
            atn::D2A_Task::Play(mInfoBack, -1.0f, 0);
            break;
        case 5:
            fn_804CF078(0);
            break;
        }
    }
}

void D2AMpMenuSetRule::Slot5() {
}

void D2AMpMenuSetRule::Slot6() {
}

void D2AMpMenuSetRule::LoopExecute() {
    if (mUnk64 != 0) {
        mUnk64 = 0;
        return;
    }
    switch (mState) {
    case 1:
        if (mRuleBase->GetTimer() >= 10.0f) {
            fn_804CDE1C(2);
        }
        PlaceRuleLists();
        break;
    case 2:
        fn_804CE61C();
        break;
    case 6:
        fn_804CE61C();
        break;
    case 3:
        if (lbl_8087F588->mUnk4C != 0) {
            if (fn_804AC79C(lbl_8087F588)) {
                fn_804CEF84();
                fn_804CDE1C(2);
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804CDE1C(2);
            }
        }
        break;
    case 4:
        if (mRuleBase->GetTimer() == 0.0f) {
            fn_804CDE1C(5);
        }
        break;
    }
}

inline int D2AMpMenuSetRule::GetPlayerCountMax() {
    return fn_804FB624(lbl_8087F610, lbl_8087F610->mMode540 == 2 ? 2 : mValues[1] != 0);
}

int D2AMpMenuSetRule::fn_804CE2EC(int count) {
    MenuPad* pad = GetMenuPad();
    int result = 0;
    int cursor = mCursor;
    int value = mValues[mCursor];

    if (fn_800A55AC(pad, 0, 26) || fn_800A55AC(pad, 0, 0)) {
        if (--mCursor < 0) {
            mCursor = ITEM_COUNT - 1;
        }
    } else if (fn_800A55AC(pad, 0, 25) || fn_800A55AC(pad, 0, 1)) {
        if (++mCursor >= ITEM_COUNT) {
            mCursor = 0;
        }
    } else if (fn_800A55AC(pad, 0, 23) || fn_800A55AC(pad, 0, 2)) {
        mValues[mCursor]--;
        if (mValues[mCursor] < 0) {
            mValues[mCursor] = count - 1;
        }
        fn_804CE82C(mCursor, mValues[mCursor], value, -1);
    } else if (fn_800A55AC(pad, 0, 24) || fn_800A55AC(pad, 0, 3)) {
        mValues[mCursor]++;
        if (mValues[mCursor] >= count) {
            mValues[mCursor] = 0;
        }
        fn_804CE82C(mCursor, value, mValues[mCursor], 1);
    }

    if (lbl_8087F610->mMode540 != 2 && mCursor == 1) {
        if (mValues[0] >= GetPlayerCountMax() + 1) {
            mValues[0] = GetPlayerCountMax();
            fn_804CE82C(0, value, mValues[0], 1);
        }
    }

    if (mCursor != cursor || value != mValues[mCursor]) {
        fn_80117228(3);
    }
    if (fn_800A555C(pad, 0, 4)) {
        fn_80117228(1);
        result = 1;
    } else if (fn_800A555C(pad, 0, 5)) {
        fn_80117228(2);
        result = 2;
    }
    return result;
}

void D2AMpMenuSetRule::fn_804CE61C() {
    MenuPad* pad = GetMenuPad();
    if (mState == 6) {
        if (!fn_804EB1B0(lbl_8087F610) || lbl_8087F610->CheckLocalPlayer(0) == 1) {
            fn_804CDE1C(4);
        }
    } else {
        int count;
        if (mCursor == 1) {
            count = 2;
        } else if (mCursor == 2) {
            count = 4;
        } else {
            count = GetPlayerCountMax() + 1;
        }
        if (fn_804CE2EC(count) == 2) {
            if (fn_804EB1B0(lbl_8087F610) == 1) {
                lbl_8087F610->SendLocalPlayer(0);
            }
            fn_804CDE1C(6);
        } else if (fn_800A555C(pad, 0, 12)) {
            fn_80117228(1);
            fn_804CDE1C(3);
        }
    }
    PlaceRuleLists();
}

void D2AMpMenuSetRule::fn_804CE82C(int item, int before, int after, int direction) {
    wchar_t beforeText[256] = {0};
    wchar_t afterText[256] = {0};

    if (item == 0) {
        fn_800DD3FC(beforeText, L"%d", before);
        fn_800DD3FC(afterText, L"%d", after);
    } else if (item == 1) {
        fn_800DD3FC(beforeText, before == 0 ? lbl_8087F86C->GetText(217) : lbl_8087F86C->GetText(216));
        fn_800DD3FC(afterText, after == 0 ? lbl_8087F86C->GetText(217) : lbl_8087F86C->GetText(216));
    } else if (mMode != 2) {
        fn_800DD3FC(beforeText, lbl_8087F86C->GetText(218), sTimeLimits[before]);
        fn_800DD3FC(afterText, lbl_8087F86C->GetText(218), sTimeLimits[after]);
    }

    atn::D2A_Task::Play(mRuleList[item], direction, 0);
    mRuleList[item]->mData.mVars.SetVariableString("conf_before(1)", beforeText);
    mRuleList[item]->mData.mVars.SetVariableString("conf_after(1)", afterText);
    if (direction > 0) {
        mRuleList[item]->SetTimer(0.0f);
    } else {
        mRuleList[item]->SetTimer(10.0f);
    }
}

void D2AMpMenuSetRule::Draw() {
    mLayouts.SetFlag4();
    switch (mState) {
    case 1:
    case 2:
    case 3:
    case 6:
        mRuleBase->ClearFlag4();
        mInfoBack->ClearFlag4();
        for (int i = 0; i < ITEM_COUNT; i++) {
            mRuleList[i]->ClearFlag4();
        }
        if (lbl_8087F580 != 0 && lbl_8087F588->mUnk4C == 0 && mState == 2) {
            atn::D2ARect rect;
            rect = mRuleList[mCursor]->GetRect("cursor_point(1)");
            rect.mField10 = -10.0f;
            fn_804A53D4(lbl_8087F580, 0, 0, &rect, 0);
        }
        if (mMode == 2) {
            fn_804A3C24(lbl_8087F580, lbl_8087F86C->GetText(mCursor + 214), 0);
        } else {
            fn_804A3C24(lbl_8087F580, lbl_8087F86C->GetText(mCursor + 211), 0);
        }
        break;
    case 4:
        Slot6();
        mLayouts.ClearFlag4();
        break;
    }
}

void D2AMpMenuSetRule::fn_804CECEC() {
    // Never read, but the original clears both.
    char name[64] = {0};
    atn::D2ARect rect;

    mMode = lbl_8087F610->mMode540;
    mRuleList[0]->mData.mVars.SetVariableString("name(1)", lbl_8087F86C->GetText(219));
    mValues[0] = lbl_8087F610->mUnk5A4;
    if (mMode == 2) {
        mRuleList[1]->mData.mVars.SetVariableString("name(1)", lbl_8087F86C->GetText(220));
        mValues[1] = lbl_8087F610->mUnk5B0 != 0;
    } else {
        mRuleList[1]->mData.mVars.SetVariableString("name(1)", lbl_8087F86C->GetText(221));
        mValues[1] = mMode != 0;
        mRuleList[2]->mData.mVars.SetVariableString("name(1)", lbl_8087F86C->GetText(222));
        mValues[2] = 1;
        int minutes = lbl_8087F610->mUnk564 / 60;
        for (int i = 0; i < 4; i++) {
            if (minutes == sTimeLimits[i]) {
                mValues[2] = i;
            }
        }
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        fn_804CE82C(i, mValues[i], mValues[i], 0);
    }
}

void D2AMpMenuSetRule::fn_804CEF84() {
    mValues[0] = 0;
    mValues[1] = 0;
    mValues[2] = 1;
    int minutes = lbl_8087F610->mUnk564 / 60;
    for (int i = 0; i < 4; i++) {
        if (minutes == sTimeLimits[i]) {
            mValues[2] = i;
        }
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        fn_804CE82C(i, mValues[i], mValues[i], 0);
    }
}

void D2AMpMenuSetRule::fn_804CF078(int arg) {
    int seconds = sTimeLimits[mValues[2]] * 60;
    if (mMode == 2) {
        seconds = -1;
    }
    if (seconds != lbl_8087F610->mUnk564) {
        fn_804EA60C(lbl_8087F610, seconds, 0);
    }
    lbl_8087F610->SetUnk5A4(mValues[0]);
    if (mMode == 2) {
        lbl_8087F610->mUnk5B0 = mValues[1] == 1;
    } else if (arg == 0) {
        if (mMode == 0 && mValues[1] == 1) {
            lbl_8087F610->mMode540 = 1;
            lbl_8087F59C->mUnkC4 = 1;
        } else if (mMode == 1 && mValues[1] == 0) {
            lbl_8087F610->mMode540 = 0;
            lbl_8087F59C->mUnkC4 = 3;
        }
    }
}

void D2AMpMenuSetRule::fn_804CF190() {
    fn_800D2338(this);
}

}  // namespace MP

MP::D2AMpMenuSetRule* lbl_8087F5F0;
