#include "MP/D2ACommonDialog.h"

#include <stdio.h>

#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/D2ARect.h"
#include "atn/D2A_Task.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SoundHandle.h"
#include "atn/WordWrap.h"
#include "std/basic_string.h"
#include "std/vector.h"

MP::D2ACommonDialog* lbl_8087F588;

namespace MP {

D2ACommonDialog* D2ACommonDialog::fn_804AC430(atn::Task* parent) {
    lbl_8087F588 = new (MEMORY_TAG_1, "", "", 0) D2ACommonDialog(parent);
    return lbl_8087F588;
}

D2ACommonDialog::D2ACommonDialog(atn::Task* parent) : atn::Task(parent), mUnk48(0), mUnk4C(0) {
    mUnk54[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info.d2a", 0);
    mUnk54[0]->SetTaskPause(1);
    mUnk54[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info3.d2a", 0);
    mUnk54[1]->SetTaskPause(1);
    mUnk54[2] = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info4.d2a", 0);
    mUnk54[2]->SetTaskPause(1);
    mUnk54[3] = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info2.d2a", 0);
    mUnk54[3]->SetTaskPause(1);
    mUnk54[4] = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info7.d2a", 0);
    mUnk54[4]->SetTaskPause(1);
    mUnk54[5] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_info_check.d2a", 0);
    mUnk54[5]->SetTaskPause(1);
}

D2ACommonDialog::~D2ACommonDialog() {
}

bool D2ACommonDialog::Query() {
    if (IsChildTaskAllQueried()) {
        mUnk54[0]->GetVars().SetVariablePos("pos0001(1)", -500.0f, 4);
        mUnk54[1]->GetVars().SetVariablePos("pos0001(1)", -800.0f, 4);
        mUnk54[2]->GetVars().SetVariablePos("pos0001(1)", -1200.0f, 4);
        mUnk54[3]->GetVars().SetVariablePos("pos0001(1)", -300.0f, 4);
        mUnk54[4]->GetVars().SetVariablePos("pos0001(1)", -300.0f, 4);
        mUnk54[5]->GetVars().SetVariablePos("pos0017", -200.0f, 4);
        mUnk54[5]->GetVars().SetVariablePos("pos0007", -200.0f, 4);
        return true;
    }
    return false;
}

bool D2ACommonDialog::fn_804AC734() const {
    if (mUnk54[5]->GetTimer() != 0.0f || mUnk54[3]->GetTimer() != 0.0f || mUnk54[4]->GetTimer() != 0.0f) {
        return false;
    }
    return mUnk4C == 2 || mUnk4C == 4 || mUnk4C == 5;
}

bool D2ACommonDialog::fn_804AC79C() const {
    if (mUnk54[5]->GetTimer() != 0.0f || mUnk54[3]->GetTimer() != 0.0f || mUnk54[4]->GetTimer() != 0.0f) {
        return false;
    }
    return mUnk4C == 4;
}

bool D2ACommonDialog::fn_804AC7EC() const {
    if (mUnk54[5]->GetTimer() != 0.0f || mUnk54[3]->GetTimer() != 0.0f || mUnk54[4]->GetTimer() != 0.0f) {
        return false;
    }
    return mUnk4C == 5;
}

void D2ACommonDialog::fn_804AC83C(int loop, float step, int type) {
    if (type == 0) {
        atn::D2A_Task::Play(mUnk54[0], step, loop);
    } else if (type == 1) {
        atn::D2A_Task::Play(mUnk54[1], step, loop);
    } else if (type == 2) {
        atn::D2A_Task::Play(mUnk54[2], step, loop);
    }
    atn::D2A_Task::Play(mUnk54[5], step, loop);
    mUnk4C = 1;
    mUnk50 = type;
    mUnk70 = 1;
    mUnk6C = 1;
    mUnk48 = 0;
}

void D2ACommonDialog::fn_804AC96C(int loop, float step, int cursor, int type) {
    if (type == 0) {
        atn::D2A_Task::Play(mUnk54[3], step, loop);
    } else if (type == 1) {
        mUnk54[4]->GetVars().SetVariablePos("cursor_pos(1)", 9.0f, 1);
        mUnk54[4]->GetVars().SetVariablePos("pos0009(1)", 27.5f, 1);
        mUnk54[4]->GetVars().SetVariablePos("pos0002", 9.0f, 1);
        mUnk54[4]->GetVars().SetVariablePos("pos0004", 30.0f, 1);
        mUnk54[4]->GetVars().SetVariablePos("pos0003", -40.0f, 1);
        atn::D2A_Task::Play(mUnk54[4], step, loop);
    }
    mUnk4C = 3;
    mUnk48 = cursor;
    mUnk50 = type;
    mUnk70 = 2;
    mUnk6C = 2;
}

void D2ACommonDialog::fn_804ACAF8() {
    atn::D2A_Task::Stop(mUnk54[0]);
    atn::D2A_Task::Stop(mUnk54[1]);
    atn::D2A_Task::Stop(mUnk54[2]);
    atn::D2A_Task::Stop(mUnk54[3]);
    atn::D2A_Task::Stop(mUnk54[4]);
    atn::D2A_Task::Stop(mUnk54[5]);
    mUnk54[1]->GetVars().SetVariableString("select00_text", L"");
    mUnk54[1]->GetVars().SetVariableString("select01_text", L"");
    mUnk54[1]->GetVars().SetVariableString("select02_text", L"");
    mUnk54[2]->GetVars().SetVariableString("select00_text", L"");
    mUnk54[2]->GetVars().SetVariableString("select01_text", L"");
    mUnk54[2]->GetVars().SetVariableString("select02_text", L"");
    mUnk4C = 0;
}

void D2ACommonDialog::fn_804ACD10() {
    if (mUnk4C == 1 || mUnk4C == 2) {
        if (mUnk50 == 0) {
            mUnk54[0]->ClearFlag4();
        } else if (mUnk50 == 1) {
            mUnk54[1]->ClearFlag4();
        } else {
            mUnk54[2]->ClearFlag4();
        }
        mUnk54[5]->ClearFlag4();
    } else if (mUnk4C != 0) {
        if (mUnk50 == 0) {
            mUnk54[3]->ClearFlag4();
        } else {
            mUnk54[4]->ClearFlag4();
        }
    }
}

void D2ACommonDialog::fn_804ACDBC() {
    if (mUnk4C == 1 || mUnk4C == 2) {
        if (mUnk50 == 0) {
            mUnk54[0]->SetFlag4();
        } else if (mUnk50 == 1) {
            mUnk54[1]->SetFlag4();
        } else {
            mUnk54[2]->SetFlag4();
        }
        mUnk54[5]->SetFlag4();
    } else if (mUnk4C != 0) {
        if (mUnk50 == 0) {
            mUnk54[3]->SetFlag4();
        } else {
            mUnk54[4]->SetFlag4();
        }
    }
}

void D2ACommonDialog::fn_804ACE68() {
    mUnk54[0]->GetVars().SetVariableString("warning_msg", L"");
    mUnk54[3]->GetVars().SetVariableString("check_msg", L"");
    mUnk54[4]->GetVars().SetVariableString("select00_text", L"");
    for (int i = 0; i < 3; i++) {
        char name[256] = {0};
        sprintf(name, "select%02d_text", i);
        mUnk54[1]->GetVars().SetVariableString(name, L"");
        mUnk54[2]->GetVars().SetVariableString(name, L"");
    }
    mUnk54[2]->GetVars().SetVariableString("string0007(1)", L"");
    mUnk54[2]->GetVars().SetVariableString("string0009(1)", L"");
    mUnk54[2]->GetVars().SetVariableString("string0010(1)", L"");
}

void D2ACommonDialog::fn_804AD000(const wchar_t* text, int line) {
    char name[256] = {0};
    if (mUnk4C == 1 || mUnk4C == 2) {
        if (mUnk50 == 0) {
            mUnk54[0]->GetVars().SetVariableString("warning_msg", text);
        } else if (mUnk50 == 1) {
            sprintf(name, "select%02d_text", line);
            mUnk54[1]->GetVars().SetVariableString(name, text);
        } else {
            if (line == 3) {
                sprintf(name, "string0007(1)");
            } else if (line == 4) {
                sprintf(name, "string0009(1)");
            } else if (line == 5) {
                sprintf(name, "string0010(1)");
            } else {
                sprintf(name, "select%02d_text", line);
            }
            mUnk54[2]->GetVars().SetVariableString(name, text);
        }
    } else if (mUnk4C != 0) {
        if (mUnk50 == 0) {
            mUnk54[3]->GetVars().SetVariableString("check_msg", text);
        } else {
            mUnk54[4]->GetVars().SetVariableString("select00_text", text);
        }
    }
}

void D2ACommonDialog::fn_804AD1EC(const wchar_t* text) {
    std::vector<std::wstring> lines;
    fn_800E0000(lines, text, 100000.0f, 16.0f, true, 1, 0.0f, 0);
    while (lines.size() < 6) {
        lines.push_back(L"\0");
    }
    for (int i = 0; i < 6; i++) {
        fn_804AD000(lines[i].c_str(), i);
    }
}

void D2ACommonDialog::fn_804AD738() {
    if (mUnk4C != 1 && mUnk4C != 3) {
        return;
    }
    if (mUnk4C == 1) {
        mUnk4C = 2;
        fn_80117228(1);
    } else if (mUnk4C == 3) {
        mUnk4C = 5;
        fn_80117228(2);
    }
    atn::D2A_Task::Play(mUnk54[0], -1.0f, 0);
    atn::D2A_Task::Play(mUnk54[1], -1.0f, 0);
    atn::D2A_Task::Play(mUnk54[2], -1.0f, 0);
    atn::D2A_Task::Play(mUnk54[3], -1.0f, 0);
    atn::D2A_Task::Play(mUnk54[5], -1.0f, 0);
    atn::D2A_Task::Play(mUnk54[4], -1.0f, 0);
}

void D2ACommonDialog::LoopExecute() {
    if (mUnk4C != 1 && mUnk4C != 3) {
        return;
    }
    if (mUnk4C == 1 && mUnk54[5]->GetTimer() < 5.0f) {
        return;
    }
    if ((mUnk4C == 3 && mUnk54[3]->GetTimer() < 5.0f) && (mUnk4C == 3 && mUnk54[4]->GetTimer() < 5.0f)) {
        return;
    }
    atn::Pad* pad = atn::Pad::instance_;
    fn_804A436C(&mUnk48, mUnk6C, mUnk70, 1, 3);
    bool decided = false;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnk4C == 1) {
            mUnk4C = 2;
        } else if (mUnk4C == 3) {
            mUnk4C = mUnk48 + 4;
        }
        decided = true;
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        if (mUnk4C == 1) {
            mUnk4C = 2;
        } else if (mUnk4C == 3) {
            mUnk4C = 5;
        }
        decided = true;
    }
    if (decided) {
        if (mUnk4C == 5) {
            fn_80117228(2);
        } else {
            fn_80117228(1);
        }
        atn::D2A_Task::Play(mUnk54[0], -1.0f, 0);
        atn::D2A_Task::Play(mUnk54[1], -1.0f, 0);
        atn::D2A_Task::Play(mUnk54[2], -1.0f, 0);
        atn::D2A_Task::Play(mUnk54[3], -1.0f, 0);
        atn::D2A_Task::Play(mUnk54[4], -1.0f, 0);
        atn::D2A_Task::Play(mUnk54[5], -1.0f, 0);
    }
}

void D2ACommonDialog::Draw() {
    if (lbl_8087F580 != 0 && mUnk4C == 3) {
        char name[64];
        atn::D2ARect rect;
        if (mUnk50 == 0) {
            sprintf(name, "cursor_point%d", mUnk48 + 1);
            rect = mUnk54[3]->GetRect(name);
        } else if (mUnk50 == 1) {
            sprintf(name, "cursor_point%d", mUnk48);
            rect = mUnk54[4]->GetRect(name);
        }
        lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
    }
}

}  // namespace MP
