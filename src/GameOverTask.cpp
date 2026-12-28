#include "GameOverTask.h"

#include <stdio.h>

#include "CampCommon.h"
#include "Config.h"
#include "GameLoadBackground.h"
#include "GameLoadTask.h"
#include "GameSaveData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "MenuLoadTask.h"
#include "Sequence.h"
#include "atn/D2A_Task.h"
#include "atn/EffectManager.h"
#include "atn/FadeColor.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"

GameOverTask* gGameOverTask;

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

GameOverTask* GameOverTask::SetTask(atn::Task* parent, int arg1) {
    if (parent != 0 && gGameOverTask == 0) {
        gGameOverTask = new (MEMORY_TAG_1, "", "", 0) GameOverTask(parent, arg1);
    }
    return gGameOverTask;
}

GameOverTask::GameOverTask(atn::Task* parent, int arg1)
    : atn::Task(parent), mDemoEndLayout(0), mLoadTask(0), mIsReadingHeaders(0), mMenuKind(arg1), mState(0), mCursor(0),
      mCamera(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0), mFrame(0), mFade(0) {
    mLayout = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_gameover.d2a", 0);
    mLayout->SetTaskPause(1);
    mCursorLayout = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_cursor.d2a", 0);
    mCursorLayout->SetTaskPause(1);
    if (Config::instance_->mIsDemo != 0) {
        mDemoEndLayout = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_demo_end.d2a", 0);
        mDemoEndLayout->SetTaskPause(1);
    }
    mEffect.LoadRequest("be010_008.efp");
    GameLoadTask::Option option("\0", 0);
    mLoadTask = GameLoadTask::SetTask(this, option);
    mLoadTask->mShowList = 0;
}

GameOverTask::~GameOverTask() {
    gGameOverTask = 0;
}

bool GameOverTask::Query() {
    if (IsChildTaskAllQueried() && !mEffect.IsLoading()) {
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mEffect, 0, 1.0f);

        StartTextLayout(mLayout, 0.0f, 1, 1.0f, 0);

        mCursorLayout->SetTaskPause(0);
        mCursorLayout->SetFlag4();
        mFrame = 0;

        if (mDemoEndLayout != 0) {
            mDemoEndLayout->SetTaskPause(0);
            mDemoEndLayout->SetLoop(0);
            mDemoEndLayout->SetTimer(0.0f);
            mDemoEndLayout->SetFlag4();
        }

        atn::RenderConfig::DamageEffect param = atn::RenderConfig::Order()->GetDamage();
        param.mZoom = -0.55f;
        param.mColor = atn::Color(0.0f, 0.0f, 0.0f, 1.0f);
        param.mEnabled = 1;
        atn::RenderConfig::Order()->SetDamage(param);

        atn::RenderConfig::Order()->SetClearColor(atn::Color(0.6f, 0.6f, 0.6f, 1.0f));
        atn::RenderConfig::Bloom bloom;
        atn::RenderConfig::Order()->SetBloom(bloom);
        atn::RenderConfig::ColorMatrix cm;
        cm.mEnabled = 0;
        atn::RenderConfig::Order()->SetColorMatrix(cm);

        MakeItems();
        return true;
    }
    return false;
}

void GameOverTask::MakeItems() {
    mItems.clear();
    if (GameTask::instance_ != 0 && gHasCheckPoint != 0) {
        if (GameTask::instance_ != 0 && GameTask::instance_->IsRevisitedDungeon()) {
            mMenuKind = 5;
            for (int i = 0; i < (int)(sizeof(sUnk8074DE88) / sizeof(sUnk8074DE88[0])); i++) {
                mItems.push_back(sUnk8074DE88[i]);
            }
        } else if (mMenuKind == 1) {
            for (int i = 0; i < (int)(sizeof(sUnk8074DE40) / sizeof(sUnk8074DE40[0])); i++) {
                mItems.push_back(sUnk8074DE40[i]);
            }
            bool flag = GameTask::instance_->GetGlobalFlag(0xD4) == 1;
            if (flag) {
                mCursor = 3;
            }
        } else if (GameTask::instance_->GetGlobalFlag(0x122) == 0) {
            mMenuKind = 0;
            for (int i = 0; i < (int)(sizeof(sUnk8074DE20) / sizeof(sUnk8074DE20[0])); i++) {
                mItems.push_back(sUnk8074DE20[i]);
            }
        } else {
            mMenuKind = 3;
            for (int i = 0; i < (int)(sizeof(sUnk8074DE60) / sizeof(sUnk8074DE60[0])); i++) {
                mItems.push_back(sUnk8074DE60[i]);
            }
        }
    } else if (GameTask::instance_->GetGlobalFlag(0x122) == 0) {
        mMenuKind = 2;
        for (int i = 0; i < (int)(sizeof(sUnk8074DE08) / sizeof(sUnk8074DE08[0])); i++) {
            mItems.push_back(sUnk8074DE08[i]);
        }
    } else {
        mMenuKind = 4;
        for (int i = 0; i < (int)(sizeof(sUnk808857F8) / sizeof(sUnk808857F8[0])); i++) {
            mItems.push_back(sUnk808857F8[i]);
        }
    }
}

void GameOverTask::SetState(int state) {
    mPreviousState = mState;
    mState = state;
    switch (mState) {
    case 1:
        mLayout->SetTimerStep(0.0f);
        mLayout->SetTimer(30.0f);
        break;
    case 2:
        if (MenuLoadTask::instance_ == 0) {
            MenuLoadTask::SetTask(this, mLoadTask, 0);
        }
        break;
    }
}

void GameOverTask::LoopExecute() {
    if (gMenuCommonTask != 0) {
        gMenuCommonTask->mTargets.clear();
    }

    if (mFade != 0) {
        if (mFade->mTime < mFade->mDuration) {
            return;
        }
        switch (mItems[mCursor]) {
        case 0:
        case 1:
            if (GameTask::instance_ != 0) {
                GameTask::instance_->ContinueGame(0, GameLoadTask::saveData_, 0);
            }
            break;
        case 2:
            GameTask::instance_->DeleteTask();
            Sequence::instance_->SetNextSequence("Title");
            break;
        case 3:
            if (GameTask::instance_ != 0) {
                GameTask::instance_->ContinueGame(1, GameLoadTask::saveData_, 0);
            }
            break;
        case 4:
            if (GameTask::instance_ != 0) {
                GameTask::instance_->SetGlobalFlag(0x1B, 1, 0);
                GameTask::instance_->ContinueGame(0, 0, 1);
            }
            break;
        }
        DeleteTask();
        return;
    }

    Config* config = Config::instance_;
    mFrame++;
    mLayout->SetFlag4();
    mCursorLayout->SetFlag4();
    if (mDemoEndLayout != 0) {
        mDemoEndLayout->SetFlag4();
    }

    bool fadeOut = false;
    if (mState == 0) {
        if (mFrame > config->mGameOver.mLogoFadeStart) {
            if (mDemoEndLayout != 0) {
                mDemoEndLayout->ClearFlag4();
                if (mDemoEndLayout->IsFinished()) {
                    if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) ||
                        atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                        fadeOut = true;
                    }
                }
            } else {
                mLayout->ClearFlag4();
                if (mLayout->IsFinished()) {
                    if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) ||
                        atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                        SetState(1);
                    }
                }
            }
        }
        mCursorLayout->GetVars().SetVariablePos("cursor_pos", -1000.0f, 0);
        mCursorLayout->GetVars().SetVariablePos("cursor_pos", -1000.0f, 1);
    } else if (mState == 1) {
        mLayout->ClearFlag4();
        mCursorLayout->ClearFlag4();
        if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) ||
            atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
            mCursor--;
            if (mCursor < 0) {
                mCursor = mItems.size() - 1;
            }
            PlaySystemSe(3);
        } else if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) ||
                   atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
            mCursor++;
            if (mCursor >= (int)mItems.size()) {
                mCursor = 0;
            }
            PlaySystemSe(3);
        } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            if (mItems[mCursor] == 0 || mItems[mCursor] == 3) {
                if (mLoadTask != 0) {
                    if (mLoadTask->mHasHeaders == 0) {
                        mLoadTask->StartReadHeaders(0);
                        mIsReadingHeaders = 1;
                    } else {
                        mLoadTask->StartLoad(0);
                    }
                    mState = 3;
                }
                PlaySystemSe(1);
                return;
            } else if (mItems[mCursor] == 1) {
                SetState(2);
                PlaySystemSe(1);
                return;
            } else {
                PlaySystemSe(1);
                fadeOut = true;
            }
        }
    } else if (mState == 2) {
        if (MenuLoadTask::instance_ != 0) {
            if (MenuLoadTask::instance_->mState == CampSaveLoad::STATE_CLOSE) {
                MenuLoadTask::instance_->DeleteTask();
                SetState(1);
            } else if (MenuLoadTask::instance_->mState == CampSaveLoad::STATE_LOADED) {
                fadeOut = true;
            }
        }
    } else if (mState == 3) {
        bool loadFailed = false;
        if (mIsReadingHeaders != 0) {
            if (mLoadTask->UpdateReadHeaders() == 0) {
                if (mLoadTask->mReadState == 7) {
                    loadFailed = true;
                } else {
                    mIsReadingHeaders = 0;
                    mLoadTask->StartLoad(0);
                }
            }
        } else if (mLoadTask != 0 && !mLoadTask->mBackground->mIsRunning) {
            if (mLoadTask->mBackground->GetLastError() != 0) {
                loadFailed = true;
            } else {
                mLoadTask->MakeSaveData(0);
                if (GameLoadTask::saveData_->IsBroken() != 0) {
                    if (GameLoadTask::saveData_ != 0) {
                        delete GameLoadTask::saveData_;
                        GameLoadTask::saveData_ = 0;
                    }
                    loadFailed = true;
                } else {
                    fadeOut = true;
                }
            }
        }
        if (loadFailed) {
            gHasCheckPoint = 0;
            gIsCheckPointBroken = 1;
            GameLoadTask* load = mLoadTask;
            if (load != 0) {
                load->mHasHeaders = 0;
                load->mReadState = 0;
            }
            MakeItems();
            gMenuCommonTask->Show();
            gMenuCommonTask->SetWarningMessage(gGameTextList->GetText(283));
            SetState(4);
            PlaySystemSe(11);
        }
    } else if (mState == 4) {
        if (gMenuCommonTask->mIsInfo6Open == 0) {
            gMenuCommonTask->HideWithoutCursor();
            gMenuCommonTask->Hide();
            SetState(1);
            PlaySystemSe(1);
        }
    }

    char varName[64];
    for (int i = 0; i < 5; i++) {
        int msgId = sUnk8074DE10[i];
        switch (mMenuKind) {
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
        const wchar_t* text = GetMenuText(0, msgId);
        float width = atn::Font::instance_->GetFontSizeUnicode(14.0f, text, true, 1, 0.0f);
        sprintf(varName, "msgLen%02d", i);
        mLayout->GetVars().SetVariableFloat(varName, width);
        sprintf(varName, "msg%02d", i);
        mLayout->GetVars().SetVariableString(varName, text);
    }

    int cursorIndex = 0;
    switch (mItems[mCursor]) {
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
    atn::D2ARect rect = mLayout->GetRect(varName);
    mCursorLayout->GetVars().SetVariablePos("cursor_pos", rect.mField00, 0);
    mCursorLayout->GetVars().SetVariablePos("cursor_pos", rect.mField04, 1);
    mCursorLayout->GetVars().SetVariablePos("cursor_pos", rect.mField10, 4);
    mCursorLayout->GetVars().SetVariableFloat("wRate", rect.mField08);
    mCursorLayout->GetVars().SetVariableFloat("hRate", rect.mField0C);
    if (gMenuCommonTask != 0) {
        sprintf(varName, "select_text%02d", cursorIndex);
        gMenuCommonTask->MarkText(mLayout, varName);
    }

    if (fadeOut) {
        mFade = atn::FadeColor::SetTask(GameTask::instance_->GetParent(), 30, 0, 0xFF000000);
        mFade->mHold = 2;
        mFade->mActive = 1;
        mFade->mDeleteAtEnd = 1;
    }
}

void GameOverTask::Draw() {
    if (mState == 1) {
        mLayout->GetVars().SetVariableFloat("selectOn", 1.0f);
    } else {
        mLayout->GetVars().SetVariableFloat("selectOn", 0.0f);
    }
    atn::Vector3 pos = mCamera.GetPosition();
    atn::Vector3 target = mCamera.GetTarget();
    pos = atn::Vector3(0.0f, -99500.0f, 0.0f);
    target = atn::Vector3(0.0f, -99500.0f, 10.0f);
    mCamera.SetPosition(pos);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView((float)M_PI / 3.0f);
    mCamera.CalcMatrix();
    atn::RenderManager::Order()->SetCamera(mCamera);
}
