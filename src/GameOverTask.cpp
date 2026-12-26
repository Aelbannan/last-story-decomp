#include "GameOverTask.h"

#include <stdio.h>

#include "Config.h"
#include "GameLoadBackground.h"
#include "GameLoadTask.h"
#include "GameSaveData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "MenuLoadTask.h"
#include "SequenceRegister.h"
#include "atn/D2A_Task.h"
#include "atn/EffectManager.h"
#include "atn/FadeColor.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"

extern int lbl_8087DCCC;
extern int lbl_8087F434;
extern GameSaveData* lbl_8087F460;

GameOverTask* lbl_8087F440;

namespace {

const int sUnk8074DDF8[4] = { 0x2762, 0x2766, 0x2765, 0x2762 };
const int sUnk8074DE08[2] = { 1, 2 };
const int sUnk8074DE10[4] = { 0x2764, 0x2766, 0x2765, 0x2762 };
const int sUnk8074DE20[3] = { 0, 1, 2 };
const int sUnk8074DE30[4] = { 0x2764, 0x2766, 0x2765, 0x2763 };
const int sUnk8074DE40[4] = { 0, 1, 2, 3 };
const int sUnk8074DE50[4] = { 0x2764, 0x2762, 0x2765, 0x2762 };
const int sUnk8074DE60[2] = { 0, 2 };
const int sUnk8074DE68[4] = { 0x2762, 0x2762, 0x2765, 0x2762 };
const int sUnk808857F8[1] = { 2 };
const int sUnk8074DE78[4] = { 0x2767, 0x2766, 0x2765, 0x2762 };
const int sUnk8074DE88[3] = { 4, 1, 2 };

}  // namespace

GameOverTask* GameOverTask::fn_80376B68(atn::Task* parent, int arg1) {
    if (parent != 0 && lbl_8087F440 == 0) {
        lbl_8087F440 = new (MEMORY_TAG_1, "", "", 0) GameOverTask(parent, arg1);
    }
    return lbl_8087F440;
}

GameOverTask::GameOverTask(atn::Task* parent, int arg1)
    : atn::Task(parent), mUnk50(0), mUnk64(0), mUnk68(0), mUnk6C(arg1), mUnk70(0), mUnk78(0),
      mUnk94(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0), mUnk288(0), mUnk28C(0) {
    mUnk48 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_gameover.d2a", 0);
    mUnk48->SetTaskPause(1);
    mUnk4C = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_cursor.d2a", 0);
    mUnk4C->SetTaskPause(1);
    if (Config::instance_->mUnk194 != 0) {
        mUnk50 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_demo_end.d2a", 0);
        mUnk50->SetTaskPause(1);
    }
    mUnk54.LoadRequest("be010_008.efp");
    GameLoadTask::Option option("\0", 0);
    mUnk64 = GameLoadTask::SetTask(this, option);
    mUnk64->mUnkD64 = 0;
}

GameOverTask::~GameOverTask() {
    lbl_8087F440 = 0;
}

bool GameOverTask::Query() {
    if (IsChildTaskAllQueried() && !mUnk54.IsLoading()) {
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk54, (const atn::ModelBase*)0, 1.0f);

        fn_804A39EC(mUnk48, 0.0f, 1, 1.0f, 0);

        mUnk4C->SetTaskPause(0);
        mUnk4C->SetFlag4();
        mUnk288 = 0;

        if (mUnk50 != 0) {
            mUnk50->SetTaskPause(0);
            mUnk50->SetLoop(0);
            mUnk50->SetTimer(0.0f);
            mUnk50->SetFlag4();
        }

        atn::RenderConfig::Unk374 param = atn::RenderConfig::GetInstance()->GetUnk374();
        param.mZoom = -0.55f;
        param.mColor = atn::Color(0.0f, 0.0f, 0.0f, 1.0f);
        param.mEnabled = 1;
        atn::RenderConfig::GetInstance()->SetUnk374(param);

        atn::RenderConfig::GetInstance()->SetClearColor(atn::Color(0.6f, 0.6f, 0.6f, 1.0f));
        atn::RenderConfig::Bloom bloom;
        atn::RenderConfig::GetInstance()->SetBloom(bloom);
        atn::RenderConfig::ColorMatrix cm;
        cm.mEnabled = 0;
        atn::RenderConfig::GetInstance()->SetColorMatrix(cm);

        fn_80377298();
        return true;
    }
    return false;
}

void GameOverTask::fn_80377298() {
    mUnk7C.clear();
    if (GameTask::instance_ != 0 && lbl_8087DCCC != 0) {
        if (GameTask::instance_ != 0 && GameTask::instance_->fn_803754F0()) {
            mUnk6C = 5;
            for (int i = 0; i < (int)(sizeof(sUnk8074DE88) / sizeof(sUnk8074DE88[0])); i++) {
                mUnk7C.push_back(sUnk8074DE88[i]);
            }
        } else if (mUnk6C == 1) {
            for (int i = 0; i < (int)(sizeof(sUnk8074DE40) / sizeof(sUnk8074DE40[0])); i++) {
                mUnk7C.push_back(sUnk8074DE40[i]);
            }
            bool flag = GameTask::instance_->GetGlobalFlag(0xD4) == 1;
            if (flag) {
                mUnk78 = 3;
            }
        } else if (GameTask::instance_->GetGlobalFlag(0x122) == 0) {
            mUnk6C = 0;
            for (int i = 0; i < (int)(sizeof(sUnk8074DE20) / sizeof(sUnk8074DE20[0])); i++) {
                mUnk7C.push_back(sUnk8074DE20[i]);
            }
        } else {
            mUnk6C = 3;
            for (int i = 0; i < (int)(sizeof(sUnk8074DE60) / sizeof(sUnk8074DE60[0])); i++) {
                mUnk7C.push_back(sUnk8074DE60[i]);
            }
        }
    } else if (GameTask::instance_->GetGlobalFlag(0x122) == 0) {
        mUnk6C = 2;
        for (int i = 0; i < (int)(sizeof(sUnk8074DE08) / sizeof(sUnk8074DE08[0])); i++) {
            mUnk7C.push_back(sUnk8074DE08[i]);
        }
    } else {
        mUnk6C = 4;
        for (int i = 0; i < (int)(sizeof(sUnk808857F8) / sizeof(sUnk808857F8[0])); i++) {
            mUnk7C.push_back(sUnk808857F8[i]);
        }
    }
}

void GameOverTask::SetState(int state) {
    mUnk74 = mUnk70;
    mUnk70 = state;
    switch (mUnk70) {
    case 1:
        mUnk48->SetTimerStep(0.0f);
        mUnk48->SetTimer(30.0f);
        break;
    case 2:
        if (MenuLoadTask::instance_ == 0) {
            MenuLoadTask::SetTask(this, mUnk64, 0);
        }
        break;
    }
}

void GameOverTask::LoopExecute() {
    if (lbl_8087F580 != 0) {
        lbl_8087F580->mUnk9C.clear();
    }

    if (mUnk28C != 0) {
        if (mUnk28C->mTime < mUnk28C->mDuration) {
            return;
        }
        switch (mUnk7C[mUnk78]) {
        case 0:
        case 1:
            if (GameTask::instance_ != 0) {
                GameTask::instance_->fn_80370F8C(0, lbl_8087F460, 0);
            }
            break;
        case 2:
            GameTask::instance_->DeleteTask();
            SequenceRegister::instance_->SetNext("Title");
            break;
        case 3:
            if (GameTask::instance_ != 0) {
                GameTask::instance_->fn_80370F8C(1, lbl_8087F460, 0);
            }
            break;
        case 4:
            if (GameTask::instance_ != 0) {
                GameTask::instance_->SetGlobalFlag(0x1B, 1, 0);
                GameTask::instance_->fn_80370F8C(0, 0, 1);
            }
            break;
        }
        DeleteTask();
        return;
    }

    Config* config = Config::instance_;
    mUnk288++;
    mUnk48->SetFlag4();
    mUnk4C->SetFlag4();
    if (mUnk50 != 0) {
        mUnk50->SetFlag4();
    }

    bool fadeOut = false;
    if (mUnk70 == 0) {
        if (mUnk288 > config->mGameOver.mLogoFadeStart) {
            if (mUnk50 != 0) {
                mUnk50->ClearFlag4();
                if (mUnk50->IsFinished()) {
                    if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) ||
                        atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                        fadeOut = true;
                    }
                }
            } else {
                mUnk48->ClearFlag4();
                if (mUnk48->IsFinished()) {
                    if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) ||
                        atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                        SetState(1);
                    }
                }
            }
        }
        mUnk4C->GetVars().SetVariablePos("cursor_pos", -1000.0f, 0);
        mUnk4C->GetVars().SetVariablePos("cursor_pos", -1000.0f, 1);
    } else if (mUnk70 == 1) {
        mUnk48->ClearFlag4();
        mUnk4C->ClearFlag4();
        if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) ||
            atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
            mUnk78--;
            if (mUnk78 < 0) {
                mUnk78 = mUnk7C.size() - 1;
            }
            fn_80117228(3);
        } else if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) ||
                   atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
            mUnk78++;
            if (mUnk78 >= (int)mUnk7C.size()) {
                mUnk78 = 0;
            }
            fn_80117228(3);
        } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            if (mUnk7C[mUnk78] == 0 || mUnk7C[mUnk78] == 3) {
                if (mUnk64 != 0) {
                    if (mUnk64->mUnkD60 == 0) {
                        mUnk64->fn_803B8758(0);
                        mUnk68 = 1;
                    } else {
                        mUnk64->fn_803B3270(0);
                    }
                    mUnk70 = 3;
                }
                fn_80117228(1);
                return;
            } else if (mUnk7C[mUnk78] == 1) {
                SetState(2);
                fn_80117228(1);
                return;
            } else {
                fn_80117228(1);
                fadeOut = true;
            }
        }
    } else if (mUnk70 == 2) {
        if (MenuLoadTask::instance_ != 0) {
            if (MenuLoadTask::instance_->mUnk13C == CampSaveLoad::STATE_CLOSE) {
                MenuLoadTask::instance_->DeleteTask();
                SetState(1);
            } else if (MenuLoadTask::instance_->mUnk13C == CampSaveLoad::STATE_LOADED) {
                fadeOut = true;
            }
        }
    } else if (mUnk70 == 3) {
        bool loadFailed = false;
        if (mUnk68 != 0) {
            if (mUnk64->fn_803B87A8() == 0) {
                if (mUnk64->mUnkC84 == 7) {
                    loadFailed = true;
                } else {
                    mUnk68 = 0;
                    mUnk64->fn_803B3270(0);
                }
            }
        } else if (mUnk64 != 0 && !mUnk64->mUnk14F60->mUnk154) {
            if (mUnk64->mUnk14F60->GetLastError() != 0) {
                loadFailed = true;
            } else {
                mUnk64->fn_803B2FBC(0);
                if (lbl_8087F460->fn_803BE854() != 0) {
                    if (lbl_8087F460 != 0) {
                        delete lbl_8087F460;
                        lbl_8087F460 = 0;
                    }
                    loadFailed = true;
                } else {
                    fadeOut = true;
                }
            }
        }
        if (loadFailed) {
            lbl_8087DCCC = 0;
            lbl_8087F434 = 1;
            GameLoadTask* load = mUnk64;
            if (load != 0) {
                load->mUnkD60 = 0;
                load->mUnkC84 = 0;
            }
            fn_80377298();
            lbl_8087F580->fn_804A2F98();
            lbl_8087F580->fn_804A4300(lbl_8087F1E4->GetText(283));
            SetState(4);
            fn_80117228(11);
        }
    } else if (mUnk70 == 4) {
        if (lbl_8087F580->mUnk54 == 0) {
            lbl_8087F580->fn_804A313C();
            lbl_8087F580->fn_804A2FBC();
            SetState(1);
            fn_80117228(1);
        }
    }

    char varName[64];
    for (int i = 0; i < 5; i++) {
        int msgId = sUnk8074DE10[i];
        switch (mUnk6C) {
        case 0:
            msgId = sUnk8074DE10[i];
            break;
        case 1:
            msgId = sUnk8074DE30[i];
            break;
        case 2:
            msgId = sUnk8074DDF8[i];
            break;
        case 3:
            msgId = sUnk8074DE50[i];
            break;
        case 4:
            msgId = sUnk8074DE68[i];
            break;
        case 5:
            msgId = sUnk8074DE78[i];
            break;
        }
        const wchar_t* text = fn_80116FC0(0, msgId);
        float width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
        sprintf(varName, "msgLen%02d", i);
        mUnk48->GetVars().SetVariableFloat(varName, width);
        sprintf(varName, "msg%02d", i);
        mUnk48->GetVars().SetVariableString(varName, text);
    }

    int cursorIndex = 0;
    switch (mUnk7C[mUnk78]) {
    case 0:
        cursorIndex = 0;
        break;
    case 1:
        cursorIndex = 1;
        break;
    case 2:
        cursorIndex = 2;
        break;
    case 3:
        cursorIndex = 3;
        break;
    case 4:
        cursorIndex = 0;
        break;
    }

    sprintf(varName, "cursor_point%02d", cursorIndex);
    atn::D2ARect rect = mUnk48->GetRect(varName);
    mUnk4C->GetVars().SetVariablePos("cursor_pos", rect.mField00, 0);
    mUnk4C->GetVars().SetVariablePos("cursor_pos", rect.mField04, 1);
    mUnk4C->GetVars().SetVariablePos("cursor_pos", rect.mField10, 4);
    mUnk4C->GetVars().SetVariableFloat("wRate", rect.mField08);
    mUnk4C->GetVars().SetVariableFloat("hRate", rect.mField0C);
    if (lbl_8087F580 != 0) {
        sprintf(varName, "select_text%02d", cursorIndex);
        lbl_8087F580->fn_804A5B9C(mUnk48, varName);
    }

    if (fadeOut) {
        mUnk28C = atn::FadeColor::fn_8006A250(GameTask::instance_->GetParent(), 30, 0, 0xFF000000);
        mUnk28C->mHold = 2;
        mUnk28C->mActive = 1;
        mUnk28C->mDeleteAtEnd = 1;
    }
}

void GameOverTask::Draw() {
    if (mUnk70 == 1) {
        mUnk48->GetVars().SetVariableFloat("selectOn", 1.0f);
    } else {
        mUnk48->GetVars().SetVariableFloat("selectOn", 0.0f);
    }
    atn::Vector3 pos = mUnk94.GetPosition();
    atn::Vector3 target = mUnk94.GetTarget();
    pos = atn::Vector3(0.0f, -99500.0f, 0.0f);
    target = atn::Vector3(0.0f, -99500.0f, 10.0f);
    mUnk94.SetPosition(pos);
    mUnk94.SetTarget(target);
    mUnk94.SetAngleOfView((float)M_PI / 3.0f);
    mUnk94.CalcMatrix();
    atn::RenderManager::GetInstance()->SetCamera(mUnk94);
}
