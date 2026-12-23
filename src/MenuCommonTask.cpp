#include "MenuCommonTask.h"

#include <stdio.h>
#include <string.h>

#include <macros.h>

#include "Config.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "MemoryTag.h"
#include "atn/Color.h"
#include "atn/D2A_Manager.h"
#include "atn/D2A_Message.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3AnimeInstance.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Item.h"
#include "std/vector.h"

extern "C" {
float fn_80076FF8(atn::GraphicsDevice* device);  // screen width / height, corrected for 4:3 and 16:9
std::wstring fn_800A4450(const atn::D2AMessageHolder* message, int frame, int index);  // text of a layout part
// Breaks a text into lines that are not wider than the given width.
void fn_800E0000(std::vector<std::wstring>& lines, const wchar_t* text, float width, bool arg3, float size, bool arg5,
                 bool arg6, float arg7);
float fn_801F0544(atn::d2a::VarCurve* const* curve, int frame);
// Start an animation. The arguments are visible, first frame, loop and speed.
void fn_805114D8(atn::D3AnimeInstance* anime, int visible, float timer, int loop, float step);
void fn_805115D4(atn::D2A_Task* task, int visible, float timer, int loop, float step);
}

MenuCommonTask* MenuCommonTask::fn_804A29C4(atn::Task* parent) {
    if (parent != 0 && lbl_8087F580 == 0) {
        lbl_8087F580 = new (MEMORY_TAG_1, "", "", 0) MenuCommonTask(parent);
    }
    return lbl_8087F580;
}

MenuCommonTask::MenuCommonTask(atn::Task* parent)
    : atn::Task(parent), mEquipFaceOfs(0.0f, -15.0f), mEquipFaceScl(0.9f, 0.9f), mDescOfs(-7.0f) {
    mUnk4C = 0;
    mUnk50 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info.d2a", 0);
    mUnk50->SetTaskPause(1);
    mUnk54 = 0;
    mUnk58 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info6.d2a", 0);
    mUnk58->SetTaskPause(1);
    mUnk5C = 0;
    mUnk60 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info.d2a", 0);
    mUnk60->SetTaskPause(1);
    mUnk64 = 0;
    mUnk6C = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info2.d2a", 1);
    mUnk6C->SetTaskPause(1);
    mUnk70 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_cursor.d2a", 1);
    mUnk70->SetTaskPause(1);
    mUnk68 = 0;
    mUnk74 = -1;
    for (int i = 0; i < CURSOR_MAX; i++) {
        mUnk78[i] = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/camp_cursor.d2a", 1);
        mUnk78[i]->SetTaskPause(1);
    }
    for (int i = 0; i < CURSOR_MAX; i++) {
        mUnk8C[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/camp_cursor.d2a");
        mUnk8C[i]->SetTaskPause(1);
    }
    mUnk88 = -1;
    mUnk1C0 = -1;
    mUnk1C4 = 0;
    mUnk1C8 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info_bar.d2a", 1);
    mUnk1C8->SetTaskPause(1);
    mUnk9C.clear();
    mUnk1CC = 0;
    for (int i = 0; i < BUTTON_MAX; i++) {
        mUnk1D0[i] = 0;
        mUnk1D8[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction_opcl.d2a", 0);
        mUnk1D8[i]->SetTaskPause(1);
        mUnk1E0[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction_loop.d2a", 0);
        mUnk1E0[i]->SetTaskPause(1);
    }
}

MenuCommonTask::~MenuCommonTask() {
    if (lbl_8087F580 != 0) {
        lbl_8087F580 = 0;
    }
}

bool MenuCommonTask::Query() {
    if (IsChildTaskAllQueried()) {
        fn_805115D4(mUnk50, 1, 0.0f, 0, -3.0f);
        fn_805115D4(mUnk58, 1, 0.0f, 0, -3.0f);
        fn_805115D4(mUnk60, 1, 0.0f, 0, -3.0f);
        fn_805115D4(mUnk6C, 0, 0.0f, 0, 0.0f);
        fn_805115D4(mUnk70, 0, 0.0f, 1, 1.0f);
        for (int i = 0; i < CURSOR_MAX; i++) {
            fn_805114D8(mUnk78[i], 0, 0.0f, 1, 1.0f);
        }
        for (int i = 0; i < CURSOR_MAX; i++) {
            mUnk8C[i]->SetTaskPause(0);
            mUnk8C[i]->FreezeTask();
        }
        fn_805115D4(mUnk1C8, 1, 0.0f, 0, -1.0f);
        for (int i = 0; i < BUTTON_MAX; i++) {
            fn_805115D4(mUnk1D8[i], 1, 0.0f, 0, 1.0f);
            fn_805115D4(mUnk1E0[i], 0, 0.0f, 1, 1.0f);
            mUnk1D8[i]->FreezeTask();
            mUnk1E0[i]->FreezeTask();
            mUnk1D0[i] = 0;
        }

        atn::MindowsFolder* folder = mUnk1E8.CreateFolder("MenuCommon");
        folder->AddVector2("EquipFace Ofs", &mEquipFaceOfs, -1000.0f, 1000.0f, 1.0f, 0, 0);
        folder->AddVector2("EquipFace Scl", &mEquipFaceScl, -1000.0f, 1000.0f, 1.0f, 0, 0);
        folder->AddFloat("4:3 Desc Ofs", &mDescOfs, -1000.0f, 1000.0f, 1.0f, 0, 0);
        return true;
    }
    return false;
}

void MenuCommonTask::fn_804A2F98() {
    mUnk4C = 0;
    mUnk54 = 0;
    mUnk64 = 0;
    mUnk68 = 0;
    MeltTask();
}

void MenuCommonTask::fn_804A2FBC() {
    for (int i = 0; i < CURSOR_MAX; i++) {
        mUnk78[i]->SetVisible(0);
    }
    mUnk74 = -1;
    for (int i = 0; i < CURSOR_MAX; i++) {
        mUnk8C[i]->FreezeTask();
    }
    mUnk88 = -1;
    mUnk4C = 0;
    mUnk54 = 0;
    mUnk50->SetTimer(0.0f);
    mUnk50->SetTimerStep(-6.0f);
    mUnk58->SetTimer(0.0f);
    mUnk58->SetTimerStep(-6.0f);
    mUnk5C = 0;
    mUnk60->SetTimer(0.0f);
    mUnk60->SetTimerStep(-6.0f);
    mUnk64 = 0;
    mUnk68 = 0;
    mUnk6C->SetTimer(0.0f);
    mUnk6C->SetTimerStep(-1.0f);
    mUnk1C0 = -1;
    mUnk1C4 = 0;
    mUnk1C8->SetTimer(0.0f);
    mUnk1C8->SetTimerStep(-1.0f);
    for (int i = 0; i < BUTTON_MAX; i++) {
        mUnk1D8[i]->SetTimer(0.0f);
        mUnk1D8[i]->FreezeTask();
        mUnk1E0[i]->SetTimer(0.0f);
        mUnk1E0[i]->FreezeTask();
        mUnk1D0[i] = 0;
    }
    FreezeTask();
}

void MenuCommonTask::fn_804A313C() {
    mUnk4C = 0;
    mUnk54 = 0;
    mUnk50->SetTimer(0.0f);
    mUnk50->SetTimerStep(-6.0f);
    mUnk58->SetTimer(0.0f);
    mUnk58->SetTimerStep(-6.0f);
    mUnk5C = 0;
    mUnk60->SetTimer(0.0f);
    mUnk60->SetTimerStep(-6.0f);
    mUnk64 = 0;
    mUnk68 = 0;
    mUnk6C->SetTimer(0.0f);
    mUnk6C->SetTimerStep(-1.0f);
    mUnk1C0 = -1;
    mUnk1C4 = 0;
    mUnk1C8->SetTimer(0.0f);
    mUnk1C8->SetTimerStep(-1.0f);
    for (int i = 0; i < BUTTON_MAX; i++) {
        mUnk1D8[i]->SetTimer(0.0f);
        mUnk1D8[i]->FreezeTask();
        mUnk1E0[i]->SetTimer(0.0f);
        mUnk1E0[i]->FreezeTask();
        mUnk1D0[i] = 0;
    }
}

void MenuCommonTask::LoopExecute() {
    mUnk9C.clear();
    mUnk48 = 0;
    const atn::Pad* pad = atn::Pad::instance_;
    if (mUnk4C != 0) {
        if (mUnk50->IsFinished()) {
            if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                mUnk48 = 1;
            }
        }
    } else if (mUnk54 != 0) {
        if (mUnk58->IsFinished()) {
            if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                mUnk48 = 1;
            }
        }
    } else if (mUnk64 != 0) {
        if (mUnk6C->IsFinished()) {
            if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                mUnk48 = 1;
            } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                mUnk68 = 1;
                mUnk48 = 1;
            } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) ||
                       pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
                mUnk68 = !mUnk68;
                fn_80117228(3);
            }
        }
    }
}

void MenuCommonTask::Draw() {
    char name[64];

    if (mUnk48 != 0) {
        mUnk64 = 0;
        mUnk4C = 0;
        mUnk54 = 0;
    }
    if (mUnk4C != 0) {
        mUnk50->SetTimerStep(3.0f);
    } else {
        mUnk50->SetTimerStep(-3.0f);
    }
    if (mUnk54 != 0) {
        mUnk58->SetTimerStep(3.0f);
    } else {
        mUnk58->SetTimerStep(-3.0f);
    }
    if (mUnk5C != 0) {
        mUnk60->SetTimerStep(3.0f);
    } else {
        mUnk60->SetTimerStep(-3.0f);
    }
    mUnk5C = 0;

    mUnk70->FreezeTask();
    if (mUnk64 != 0) {
        mUnk6C->SetTimerStep(1.0f);
        if (mUnk6C->IsFinished() && mUnk70 != 0) {
            mUnk70->MeltTask();
            sprintf(name, "cursor_point%d", mUnk68 + 1);
            atn::D2ARect rect = mUnk6C->GetRect(name);
            mUnk70->GetVars().SetVariablePos("cursor_pos", rect.mField00, 0);
            mUnk70->GetVars().SetVariablePos("cursor_pos", rect.mField04, 1);
            mUnk70->GetVars().SetVariablePos("cursor_pos", rect.mField10, 4);
            mUnk70->GetVars().SetVariableFloat("wRate", rect.mField08);
            mUnk70->GetVars().SetVariableFloat("hRate", rect.mField0C);
        }
    } else {
        mUnk6C->SetTimerStep(-1.0f);
    }

    for (int i = 0; i < CURSOR_MAX; i++) {
        mUnk78[i]->SetVisible(i <= mUnk74);
    }
    mUnk74 = -1;
    for (int i = 0; i < CURSOR_MAX; i++) {
        if (i <= mUnk88) {
            mUnk8C[i]->MeltTask();
        } else {
            mUnk8C[i]->FreezeTask();
        }
    }
    mUnk88 = -1;

    mUnk1C8->SetTimerStep(-1.0f);
    if (mUnk1C0 >= 0) {
        mUnk1C8->SetTimerStep(1.0f);
    }
    if (mUnk1C4 != 0) {
        if (mUnk1C8->GetTimer() >= 9.0f) {
            mUnk1C8->SetTimer(9.0f);
        }
    } else {
        if (mUnk1C8->GetTimer() >= 10.0f) {
            mUnk1C8->SetTimer(10.0f);
        }
    }
    mUnk1C0 = -1;
    mUnk1C4 = 0;
    if (fn_80076FF8(atn::GraphicsDevice::instance_) < 1.5f) {
        mUnk1C8->GetVars().SetVariableFloat("ofs", mDescOfs);
    } else {
        mUnk1C8->GetVars().SetVariableFloat("ofs", 0.0f);
    }

    for (int i = 0; i < BUTTON_MAX; i++) {
        bool isShown = i < mUnk1CC;
        mUnk1D8[i]->FreezeTask();
        mUnk1E0[i]->FreezeTask();
        if (isShown) {
            if (mUnk1D8[i]->GetTimer() >= 8.0f) {
                mUnk1D8[i]->SetTimer(8.0f);
                if (mUnk1D0[i] != 0) {
                    mUnk1D8[i]->MeltTask();
                } else {
                    mUnk1E0[i]->MeltTask();
                }
            } else {
                mUnk1D8[i]->MeltTask();
            }
        } else if (mUnk1D8[i]->IsFinished() || mUnk1D8[i]->GetTimer() <= 0.0f) {
            mUnk1D8[i]->SetTimer(0.0f);
            mUnk1E0[i]->SetTimer(0.0f);
        } else {
            mUnk1D8[i]->MeltTask();
        }
        mUnk1D0[i] = 0;
    }
    mUnk1CC = 0;
}

void fn_804A39EC(atn::D2A_Task* task, float timer, int, float step, int loop) {
    if (task != 0) {
        task->SetTaskPause(0);
        task->SetLoop(loop);
        task->SetTimerStep(step);
        task->SetTimer(timer);
        task->mData.mCallback9C = fn_804A3BD4;
    }
}

void fn_804A3A68(MenuCommonTask::Layout* task, float timer, int, float step, int loop) {
    if (task != 0) {
        task->SetTaskPause(0);
        task->SetLoop(loop);
        task->SetStep(step);
        task->SetTimer(timer);
        atn::D2A_Data* data = task->GetData();
        data->mCallback9C = fn_804A3BD4;
    }
}

void fn_804A3AF0(atn::D2A_Task* task, float timer, int, float step, int loop) {
    if (task != 0) {
        task->SetTaskPause(0);
        task->SetLoop(loop);
        task->SetTimerStep(step);
        task->SetTimer(timer);
    }
}

void fn_804A3B60(MenuCommonTask::Layout* task, float timer, int, float step, int loop) {
    if (task != 0) {
        task->SetTaskPause(0);
        task->SetLoop(loop);
        task->SetStep(step);
        task->SetTimer(timer);
    }
}

void fn_804A3BD4(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor) {
    atn::D2A_Manager* manager = atn::D2A_Manager::instance_;
    if (manager != 0 && lbl_8087F580 != 0) {
        if (manager->mUnk1AC != 0) {
            lbl_8087F580->fn_804A71F0(manager->mUnk1AC, part, color, optColor);
        } else if (manager->mUnk1A8 != 0) {
            lbl_8087F580->fn_804A660C(manager->mUnk1A8, part, color, optColor);
        }
    }
}

void MenuCommonTask::fn_804A3C24(const wchar_t* text, int keepOpen) {
    if (text != 0) {
        std::vector<std::wstring> lines;
        fn_800E0000(lines, text, 100000.0f, true, 16.0f, true, false, 0.0f);
        while (lines.size() < HELP_LINE_MAX) {
            lines.push_back(L"");
        }
        fn_804A5D34(0, lines[0].c_str(), lines[1].c_str(), lines[2].c_str());
        mUnk1C4 = keepOpen;
    }
}

float MenuCommonTask::fn_804A4264() {
    return -10.4f * (10.0f - mUnk1C8->GetTimer());
}

float MenuCommonTask::fn_804A4280() {
    return mUnk1C8->GetTimer() / 10.0f;
}

void MenuCommonTask::fn_804A4294(const wchar_t* text) {
    mUnk50->GetVars().SetVariableString("warning_msg", text);
    mUnk4C = 1;
}

void MenuCommonTask::fn_804A4300(const wchar_t* text) {
    mUnk58->GetVars().SetVariableString("warning_msg", text);
    mUnk54 = 1;
}

void fn_804A436C(int* cursor, int num, int, int isLoop, int sound) {
    if (num > 0) {
        const atn::Pad* pad = atn::Pad::instance_;
        int old = *cursor;
        if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
            if (--*cursor < 0) {
                if (isLoop) {
                    *cursor = num - 1;
                } else {
                    *cursor = 0;
                }
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
            if (++*cursor >= num) {
                if (isLoop) {
                    *cursor = 0;
                } else {
                    *cursor = num - 1;
                }
            }
        }
        if (*cursor != old) {
            fn_80117228(sound);
        }
    }
}

void fn_804A4494(int* cursor, int* scroll, int num, int rowNum, int, int sound) {
    if (num > 0) {
        const atn::Pad* pad;
        int old = *cursor;
        int scrollMax = num - rowNum < 0 ? 0 : num - rowNum;
        int isTop = old == *scroll;
        int isBottom;
        if (rowNum >= num) {
            isBottom = old == *scroll + num - 1;
        } else {
            isBottom = old == *scroll + rowNum - 1;
        }
        pad = atn::Pad::instance_;
        if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
            --*cursor;
            if (isTop) {
                --*scroll;
            }
            if (*cursor < 0) {
                *cursor = num - 1;
                *scroll = scrollMax;
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
            ++*cursor;
            if (isBottom) {
                ++*scroll;
            }
            if (*cursor >= num) {
                *cursor = 0;
                *scroll = 0;
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23)) {
            if (*cursor == 0) {
                *cursor = num - 1;
                *scroll = scrollMax;
            } else {
                *cursor -= rowNum;
                *scroll -= rowNum;
                if (*scroll < 0) {
                    *scroll = 0;
                }
                if (*cursor < 0) {
                    *cursor = 0;
                    *scroll = 0;
                }
            }
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
            if (*cursor == num - 1) {
                *cursor = 0;
                *scroll = 0;
            } else {
                *cursor += rowNum;
                *scroll += rowNum;
                if (*scroll > scrollMax) {
                    *scroll = scrollMax;
                }
                if (*cursor >= num) {
                    *cursor = num - 1;
                    *scroll = scrollMax;
                }
            }
        }
        if (*cursor != old) {
            fn_80117228(sound);
        }
    }
}

void fn_804A4738(atn::D2A_Task* task, int index, int num, int rowNum) {
    fn_804A473C(task, index, num, rowNum);
}

void fn_804A473C(atn::D2A_Task* task, int index, int num, int rowNum) {
    if (task != 0) {
        task->GetVars().SetVariableColor("col0001", 0.0f, 0);
        if (num > rowNum) {
            task->GetVars().SetVariableColor("col0001", 255.0f, 0);
            atn::d2a::VarFloat* var = task->GetVariableFloat("s_hightMax");
            if (var != 0) {
                float heightMax = fn_801F0544(&var->mKeys, 0);
                float unit = heightMax / num;
                float pages = MIN(heightMax, (float)num / rowNum);
                float height = MIN(heightMax, heightMax / pages);
                if (height < 12.0f) {
                    heightMax -= 12.0f - height;
                    height = 12.0f;
                    unit = heightMax / num;
                }
                task->GetVars().SetVariableFloat("hight", height);
                task->GetVars().SetVariableFloat("hightUnit", unit);
                task->GetVars().SetVariableFloat("index", index);
            }
        }
    }
}

void fn_804A4930(MenuCommonTask::Layout* task, int index, int num, int rowNum) {
    fn_804A4934(task, index, num, rowNum);
}

void fn_804A4934(MenuCommonTask::Layout* task, int index, int num, int rowNum) {
    if (task != 0) {
        task->SetVariableColor("col0001", 0.0f, 0);
        if (num > rowNum) {
            task->SetVariableColor("col0001", 255.0f, 0);
            atn::d2a::VarFloat* var = task->GetVariableFloat("s_hightMax");
            if (var != 0) {
                float heightMax = fn_801F0544(&var->mKeys, 0);
                float unit = heightMax / num;
                float pages = MIN(heightMax, (float)num / rowNum);
                float height = MIN(heightMax, heightMax / pages);
                if (height < 12.0f) {
                    heightMax -= 12.0f - height;
                    height = 12.0f;
                    unit = heightMax / num;
                }
                task->SetVariableFloat("hight", height);
                task->SetVariableFloat("hightUnit", unit);
                task->SetVariableFloat("index", index);
            }
        }
    }
}

static void SetFaceUv(atn::D2A_Task* task, const CharaIdTable* chara, int columnNum, int rowNum) {
    atn::Vector4 uv(0.0f, 0.0f, 0.0f, 0.0f);
    if (chara != 0 && chara->mUnk2C > 0 && chara->mUnk2C < columnNum * rowNum) {
        int x;
        int y;
        int no = chara->mUnk2C - 1;
        x = no % 4;
        y = no / 4;
        uv = atn::Vector4(1.0f / columnNum * x, 1.0f / rowNum * y, 1.0f / columnNum * (x + 1), 1.0f / rowNum * (y + 1));
    }
    task->fn_801F48C8("faceUV", uv);
    task->fn_801F48C8("faceMUV", uv);
    task->fn_801F48C8("faceSubUV", uv);
    task->fn_801F48C8("faceSubMUV", uv);
}

void fn_804A4AEC(atn::D2A_Task* task, const CharaIdTable* chara, int columnNum, int rowNum) {
    SetFaceUv(task, chara, columnNum, rowNum);
}

void fn_804A4CE4(MenuCommonTask::Layout* task, int playerType, int columnNum, int rowNum) {
    const CharaIdTable* chara = fn_802091E8(playerType);
    atn::Vector4 uv(0.0f, 0.0f, 0.0f, 0.0f);
    if (chara != 0 && chara->mUnk2C > 0 && chara->mUnk2C < columnNum * rowNum) {
        int no = chara->mUnk2C - 1;
        int x = no % 4;
        int y = no / 4;
        uv = atn::Vector4(1.0f / columnNum * x, 1.0f / rowNum * y, 1.0f / columnNum * (x + 1), 1.0f / rowNum * (y + 1));
    }
    task->SetVariableUv("faceUV", uv);
    task->SetVariableUv("faceMUV", uv);
    task->SetVariableUv("faceSubUV", uv);
    task->SetVariableUv("faceSubMUV", uv);
}

void MenuCommonTask::fn_804A4EEC(atn::D2A_Task* task, const char* name, const atn::Matrix3x4& matrix, float x, float y,
                                 float width, float height, float z, int isDecided) {
    mUnk74++;
    if (0 <= mUnk74 && mUnk74 < CURSOR_MAX) {
        atn::D3AnimeInstance*& cursor = mUnk78[mUnk74];
        if (cursor != 0) {
            cursor->fn_8020303C(matrix);
            cursor->fn_80203260();
            cursor->GetModel()->SetVariablePos("cursor_pos", x, 0);
            cursor->GetModel()->SetVariablePos("cursor_pos", y, 1);
            cursor->GetModel()->SetVariablePos("cursor_pos", z, 4);
            cursor->GetModel()->SetVariableFloat("wRate", width);
            cursor->GetModel()->SetVariableFloat("hRate", height);
            if (isDecided) {
                float timer = cursor->GetModel()->GetLastFrame() - 2.0f;
                cursor->GetModel()->SetTimer(timer);
            }
        }
    }
    fn_804A5B9C(task, name);
}

void MenuCommonTask::fn_804A5160(Layout* task, const char* name, const atn::Matrix3x4& matrix, float x, float y,
                                 float width, float height, float z, int isDecided) {
    mUnk74++;
    if (0 <= mUnk74 && mUnk74 < CURSOR_MAX) {
        atn::D3AnimeInstance*& cursor = mUnk78[mUnk74];
        if (cursor != 0) {
            cursor->fn_8020303C(matrix);
            cursor->fn_80203260();
            cursor->GetModel()->SetVariablePos("cursor_pos", x, 0);
            cursor->GetModel()->SetVariablePos("cursor_pos", y, 1);
            cursor->GetModel()->SetVariablePos("cursor_pos", z, 4);
            cursor->GetModel()->SetVariableFloat("wRate", width);
            cursor->GetModel()->SetVariableFloat("hRate", height);
            if (isDecided) {
                float timer = cursor->GetModel()->GetLastFrame() - 2.0f;
                cursor->GetModel()->SetTimer(timer);
            }
        }
    }
    fn_804A5B9C(task, name);
}

void MenuCommonTask::fn_804A53D4(atn::D2A_Task* task, const char* name, const atn::D2ARect* rect, int isDecided) {
    if (mUnk88 + 1 < CURSOR_MAX) {
        mUnk88++;
        if (mUnk8C[mUnk88] != 0) {
            mUnk8C[mUnk88]->SetVariablePos("cursor_pos", rect->mField00, 0);
            mUnk8C[mUnk88]->SetVariablePos("cursor_pos", rect->mField04, 1);
            mUnk8C[mUnk88]->SetVariablePos("cursor_pos", rect->mField10, 4);
            mUnk8C[mUnk88]->SetVariableFloat("wRate", rect->mField08);
            mUnk8C[mUnk88]->SetVariableFloat("hRate", rect->mField0C);
            if (isDecided) {
                mUnk8C[mUnk88]->SetTimer(mUnk8C[mUnk88]->GetLastFrame() - 2.0f);
            }
        }
    }
    fn_804A5B9C(task, name);
}

void MenuCommonTask::fn_804A55FC(Layout* task, const char* name, const atn::D2ARect* rect, int isDecided) {
    if (mUnk88 + 1 < CURSOR_MAX) {
        mUnk88++;
        if (mUnk8C[mUnk88] != 0) {
            mUnk8C[mUnk88]->SetVariablePos("cursor_pos", rect->mField00, 0);
            mUnk8C[mUnk88]->SetVariablePos("cursor_pos", rect->mField04, 1);
            mUnk8C[mUnk88]->SetVariablePos("cursor_pos", rect->mField10, 4);
            mUnk8C[mUnk88]->SetVariableFloat("wRate", rect->mField08);
            mUnk8C[mUnk88]->SetVariableFloat("hRate", rect->mField0C);
            if (isDecided) {
                mUnk8C[mUnk88]->SetTimer(mUnk8C[mUnk88]->GetLastFrame() - 2.0f);
            }
        }
    }
    fn_804A5B9C(task, name);
}

void MenuCommonTask::fn_804A5824(atn::D2A_Task* task, const char* name, int isDecided) {
    if (task == 0 || name == 0) {
        return;
    }
    atn::D2A_Common* part = task->mData.GetPart(atn::crc32(name));
    if (part == 0 || part->mField08 != 1) {
        return;
    }
    atn::D2A_Message* message = static_cast<atn::D2A_Message*>(part);
    atn::D2ARect rect = task->GetRect(name);
    float width = atn::Font::instance_->GetFontSizeUnicode(rect.mField08, fn_800A4450(&message->mHolder, 0, 0).c_str(),
                                                           true, message->mField12C, 0.0f);
    if (message->mField12E == 1) {
        rect.mField00 -= width * 0.5f + 1.0f;
    } else if (message->mField12E == 2) {
        rect.mField00 -= width + 1.0f;
    } else {
        rect.mField00 -= 1.0f;
    }
    rect.mField08 = 0.01f * (width + 1.0f + 1.0f);
    rect.mField0C = 0.01f * rect.mField0C;
    rect.mField10 -= 10.0f;
    lbl_8087F580->fn_804A53D4(task, name, &rect, isDecided);
}

void MenuCommonTask::fn_804A5B9C(atn::D2A_Task* task, const char* name) {
    if (task == 0 || mUnk9C.full()) {
        return;
    }
    Target target;
    target.mTask = task;
    if (name != 0) {
        strcpy(target.mName, name);
    }
    mUnk9C.push_back(target);
}

void MenuCommonTask::fn_804A5CD8(float offset) {
    mUnk1C8->GetVars().SetVariablePos("pos0015", offset, 4);
}

void MenuCommonTask::fn_804A5D34(int id, const wchar_t* line0, const wchar_t* line1, const wchar_t* line2) {
    mUnk1C0 = id;
    mUnk1C8->GetVars().SetVariableString("desc0", line0 != 0 ? line0 : L"");
    mUnk1C8->GetVars().SetVariableString("desc1", line1 != 0 ? line1 : L"");
    mUnk1C8->GetVars().SetVariableString("desc2", line2 != 0 ? line2 : L"");
    mUnk1C8->GetVars().SetVariableString("desc3", L"");
}

// Button hint, sizeof 0x28. The names are descriptive.
struct ButtonHint {
    float mWideX;        // +0x00, position on a 16:9 screen
    float mWideY;        // +0x04
    float mX;            // +0x08, position on a 4:3 screen
    float mY;            // +0x0C
    float mZ;            // +0x10
    float mIsCross;      // +0x14
    wchar_t mButton[4];  // +0x18, letter of the button in the font
    int mKey;            // +0x20, for ConfigKeyInput::fn_80124C6C
    int mText;           // +0x24, for fn_80116FC0
};

static const ButtonHint sButtonHints[17] = {
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10070},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10071},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10072},
    {70.0f, 407.0f, 80.0f, 395.0f, 0.0f, 0.0f, L"c", 50, 10073},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10076},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"b", 1, 10074},
    {570.0f, 407.0f, 560.0f, 395.0f, -1000.0f, 0.0f, L"a", 0, 107},
    {570.0f, 407.0f, 560.0f, 395.0f, -1000.0f, 0.0f, L"+", 40, 107},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10036},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10075},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 107},
    {70.0f, 407.0f, 80.0f, 395.0f, 0.0f, 0.0f, L"b", 1, 10074},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10077},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 10078},
    {570.0f, 407.0f, 560.0f, 395.0f, -1000.0f, 0.0f, L"a", 0, 107},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 0, 23},
    {570.0f, 407.0f, 560.0f, 395.0f, 0.0f, 0.0f, L"a", 51, 10079},
};

void MenuCommonTask::fn_804A5E40(int no, atn::Vector3 offset, int isPressed) {
    if (no < 0 || 17 <= no) {
        return;
    }
    if (mUnk1CC < BUTTON_MAX) {
        int isWide = atn::GraphicsDevice::instance_->mUnk44;
        const ButtonHint& hint = sButtonHints[no];
        float x = isWide != 0 ? hint.mWideX : hint.mX;
        float y = isWide != 0 ? hint.mWideY : hint.mY;
        mUnk1D0[mUnk1CC] = isPressed;

        mUnk1D8[mUnk1CC]->GetVars().SetVariablePos("basePos", x + offset.x, 0);
        mUnk1D8[mUnk1CC]->GetVars().SetVariablePos("basePos", y + offset.y, 1);
        mUnk1D8[mUnk1CC]->GetVars().SetVariablePos("basePos", hint.mZ, 4);
        mUnk1D8[mUnk1CC]->GetVars().SetVariableFloat("crossOn", hint.mIsCross);
        mUnk1D8[mUnk1CC]->fn_801F48C8("btnUv", Config::instance_->mUnk48C.fn_80124C6C(hint.mKey));
        mUnk1D8[mUnk1CC]->fn_801F48C8("btnUvMask", Config::instance_->mUnk48C.fn_80124C6C(hint.mKey));
        mUnk1D8[mUnk1CC]->GetVars().SetVariableString("buttonStr", hint.mButton);
        mUnk1D8[mUnk1CC]->GetVars().SetVariableString("action_name", fn_80116FC0(0, hint.mText));

        mUnk1E0[mUnk1CC]->GetVars().SetVariablePos("basePos", x + offset.x, 0);
        mUnk1E0[mUnk1CC]->GetVars().SetVariablePos("basePos", y + offset.y, 1);
        mUnk1E0[mUnk1CC]->GetVars().SetVariablePos("basePos", hint.mZ, 4);
        mUnk1E0[mUnk1CC]->GetVars().SetVariableFloat("crossOn", hint.mIsCross);
        mUnk1E0[mUnk1CC]->fn_801F48C8("btnUv", Config::instance_->mUnk48C.fn_80124C6C(hint.mKey));
        mUnk1E0[mUnk1CC]->fn_801F48C8("btnUvMask", Config::instance_->mUnk48C.fn_80124C6C(hint.mKey));
        mUnk1E0[mUnk1CC]->GetVars().SetVariableString("buttonStr", hint.mButton);
        mUnk1E0[mUnk1CC]->GetVars().SetVariableString("action_name", fn_80116FC0(0, hint.mText));

        if (no == 6 || no == 7) {
            mUnk1D8[mUnk1CC]->SetField108(19);
            mUnk1E0[mUnk1CC]->SetField108(19);
        } else {
            mUnk1D8[mUnk1CC]->SetField108(18);
            mUnk1E0[mUnk1CC]->SetField108(18);
        }
        mUnk1CC++;
    }
}

void MenuCommonTask::fn_804A62C8(int no, int isYes) {
    if (mUnk6C != 0) {
        switch (no) {
        case 0:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 260));
            break;
        case 1:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 264));
            break;
        case 2:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 265));
            break;
        case 3:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 266));
            break;
        case 4:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 267));
            break;
        case 7:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 268));
            break;
        case 8:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 270));
            break;
        case 9:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 271));
            break;
        case 10:
            mUnk6C->GetVars().SetVariableString("check_msg", fn_80116FC0(1, 272));
            break;
        default:
            mUnk6C->GetVars().SetVariableString("check_msg", lbl_8087F1E4->GetText(438));
            break;
        }
        mUnk64 = 1;
        mUnk68 = isYes ? 0 : 1;
    }
}

void MenuCommonTask::fn_804A65A0(const wchar_t* text) {
    mUnk60->GetVars().SetVariableString("warning_msg", text);
    mUnk5C = 1;
}

// Gives a text in one of the four usual colors the color of a selected text.
static void SetMarkedColor(atn::Color* color, atn::Color* optColor) {
    if (color != 0) {
        unsigned int alpha = color->ToArgb() & 0xFF000000;
        unsigned int rgb = color->ToArgb() & 0x00FFFFFF;
        if (rgb == atn::Color(30.0f / 255.0f, 30.0f / 255.0f, 30.0f / 255.0f, 0.0f).ToArgb() ||
            rgb == atn::Color(200.0f / 255.0f, 200.0f / 255.0f, 200.0f / 255.0f, 0.0f).ToArgb() ||
            rgb == atn::Color(1.0f, 1.0f, 1.0f, 0.0f).ToArgb() ||
            rgb == atn::Color(215.0f / 255.0f, 224.0f / 255.0f, 234.0f / 255.0f, 0.0f).ToArgb()) {
            if (GameUI::instance_ != 0) {
                color->Set(alpha | GameUI::instance_->mUnk288C.ToArgb());
            }
            if (optColor != 0 && GameUI::instance_ != 0) {
                optColor->Set(GameUI::instance_->mUnk289C.ToArgb());
            }
        }
    }
}

void MenuCommonTask::fn_804A660C(atn::Task* task, atn::D2A_Common* part, atn::Color* color, atn::Color* optColor) {
    if (task == 0 || part == 0) {
        return;
    }
    bool isMarked = false;
    for (unsigned int i = 0; i < mUnk9C.size(); i++) {
        const Target& target = mUnk9C[i];
        if (target.mTask == task) {
            if (target.mName[0] == '\0') {
                if ((part->mField10 & 2) == 2) {
                    isMarked = true;
                }
            } else if (part->GetCrc() == atn::crc32(target.mName)) {
                isMarked = true;
            }
        }
    }
    if (isMarked) {
        SetMarkedColor(color, optColor);
    }
}

void MenuCommonTask::fn_804A71F0(atn::Task* task, atn::D2A_Common* part, atn::Color* color, atn::Color* optColor) {
    if (task == 0 || part == 0) {
        return;
    }
    bool isMarked = false;
    for (unsigned int i = 0; i < mUnk9C.size(); i++) {
        const Target& target = mUnk9C[i];
        if (target.mInstance == task) {
            if (target.mName[0] == '\0') {
                if ((part->mField10 & 2) == 2) {
                    isMarked = true;
                }
            } else if (part->GetCrc() == atn::crc32(target.mName)) {
                isMarked = true;
            }
        }
    }
    if (isMarked) {
        SetMarkedColor(color, optColor);
    }
}

void MenuCommonTask::fn_804A7DD4(int itemId) {
    const db::Item* item = db::GetItem(itemId);
    if (item != 0) {
        wchar_t text[128];
        float y = 120.0f;
        atn::swprintf(text, lbl_8087F1E4->GetText(439), item->mName);
        float width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
        atn::DrawHelper::instance_->DrawFontU(590.0f - width, y, 0.0f, 14.0f, 14.0f, text, 0xFFFFFFFF, true, 1, 0.0f, false,
                                              0, 0.0f, 0.0f, 0xFF000000);
    }
}
