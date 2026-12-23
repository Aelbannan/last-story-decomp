#include "GameMessageWindow.h"

#include "Config.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/Pad.h"
#include "atn/Vector4.h"

// The ROM has no copy of this function: its only call is inlined, and the linker removes what is not used.
GameChoiceWindow* GameChoiceWindow::SetTask(atn::Task* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) GameChoiceWindow(parent);
    }
    return 0;
}

GameChoiceWindow::GameChoiceWindow(atn::Task* parent)
    : atn::Task(parent), mMessage(0), mTime(0), mState(STATE_CLOSED), mAnswer(0), mUnk80(0) {
    mBase = Layout::SetTask(this, "/data/d2anime/ui_select_4.d2a");
    mBase->SetLoop(false);
    mBase->SetTaskPause(1);
    mChoices[0] = Layout::SetTask(this, "/data/d2anime/ui_select_4_l.d2a");
    mChoices[0]->SetTaskPause(1);
    mChoices[1] = Layout::SetTask(this, "/data/d2anime/ui_select_4_r.d2a");
    mChoices[1]->SetTaskPause(1);
    mChoices[2] = Layout::SetTask(this, "/data/d2anime/ui_select_4_u.d2a");
    mChoices[2]->SetTaskPause(1);
    mChoices[3] = Layout::SetTask(this, "/data/d2anime/ui_select_4_d.d2a");
    mChoices[3]->SetTaskPause(1);
    mSelected = 0;
}

GameChoiceWindow::~GameChoiceWindow() {}

bool GameChoiceWindow::Query() {
    if (IsChildTaskAllQueried()) {
        mBase->SetTaskPause(0);
        mBase->FreezeTask();
        mBase->SetLoop(false);
        mSelected = 0;
        for (int i = 0; i < CHOICE_MAX; i++) {
            mChoices[i]->SetTaskPause(0);
            mChoices[i]->FreezeTask();
            mChoices[i]->SetLoop(false);
            mChoices[i]->SetStep(0.0f);
        }
        return true;
    }
    return false;
}

void GameChoiceWindow::LoopExecute() {
    switch (mState) {
    case STATE_OPENING:
        mTime++;
        for (int i = 0; i < CHOICE_MAX; i++) {
            mChoices[i]->SetTimer(mTime);
        }
        if (mTime >= 15.0f) {
            mState = STATE_OPEN;
            mTime = 0;
            mStickFree = Config::instance_->mUnk48C.fn_801248DC(0) < 0.4f;
        }
        break;
    case STATE_CLOSING:
        for (int i = 0; i < CHOICE_MAX; i++) {
            mChoices[i]->SetTimer(31.0f + mTime);
        }
        if (mSelected != 0) {
            mSelected->SetTimer(16.0f + mTime);
        }
        mTime++;
        if (mSelected != 0) {
            if (mTime >= 15.0f) {
                mState = STATE_CLOSED;
                mSelected = 0;
            }
        } else {
            mState = STATE_CLOSED;
        }
        break;
    case STATE_OPEN:
        for (int i = 0; i < CHOICE_MAX; i++) {
            mChoices[i]->SetTimer(15.0f);
        }
        if (mStickFree) {
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_23)) {
                Select(0);
            } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
                Select(1);
            } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
                Select(2);
            } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
                Select(3);
            }
        } else {
            mStickFree = Config::instance_->mUnk48C.fn_801248DC(0) < 0.4f;
        }
        break;
    case STATE_ANSWERED:
        for (int i = 0; i < CHOICE_MAX; i++) {
            mChoices[i]->SetTimer(15.0f);
        }
        break;
    }

    if (mState == STATE_CLOSED) {
        mBase->FreezeTask();
        for (int i = 0; i < CHOICE_MAX; i++) {
            mChoices[i]->FreezeTask();
        }
    } else {
        mBase->MeltTask();
        for (int i = 0; i < CHOICE_MAX; i++) {
            if (mEnabled[i]) {
                mChoices[i]->MeltTask();
            } else {
                mChoices[i]->FreezeTask();
            }
        }
    }

    atn::D2ARect rect;
    rect = mBase->GetRect("select_left");
    mChoices[0]->SetVariablePosNoScale("basePoint", rect);
    mChoices[0]->SetVariableFloat("canSelect", 1.0f);
    mChoices[0]->SetVariableFloat("skipSelect", 0.0f);
    rect = mBase->GetRect("select_right");
    mChoices[1]->SetVariablePosNoScale("basePoint", rect);
    mChoices[1]->SetVariableFloat("canSelect", 1.0f);
    mChoices[1]->SetVariableFloat("skipSelect", 0.0f);
    rect = mBase->GetRect("select_up");
    mChoices[2]->SetVariablePosNoScale("basePoint", rect);
    mChoices[2]->SetVariableFloat("canSelect", 1.0f);
    mChoices[2]->SetVariableFloat("skipSelect", 0.0f);
    rect = mBase->GetRect("select_down");
    mChoices[3]->SetVariablePosNoScale("basePoint", rect);
    mChoices[3]->SetVariableFloat("canSelect", 1.0f);
    mChoices[3]->SetVariableFloat("skipSelect", 0.0f);
}

bool GameChoiceWindow::IsAnswered() const {
    return mState == STATE_ANSWERED;
}

// Not written: 0x803B4C38, which divides the text into the four choices.

static const char* const sLayout = "/data/d2anime/ui_talk.d2a";

inline GameMessageWindow::GameMessageWindow(atn::Task* parent)
    : atn::Task(parent), mMessage(0), mState(STATE_CLOSED), mTime(0) {
    mWindow = atn::D2A_TaskInstanceBase<32, 8>::SetTask(this, sLayout);
    mWindow->SetLoop(false);
    mWindow->SetTaskPause(1);
    mChoice = GameChoiceWindow::SetTask(this);
}

GameMessageWindow* GameMessageWindow::SetTask(atn::Task* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) GameMessageWindow(parent);
    }
    return 0;
}

GameMessageWindow::~GameMessageWindow() {}

bool GameMessageWindow::Query() {
    if (IsChildTaskAllQueried()) {
        mWindow->SetTaskPause(0);
        mWindow->FreezeTask();
        return true;
    }
    return false;
}

void GameMessageWindow::LoopExecute() {
    switch (mState) {
    case STATE_OPENING:
        if (mWindow->GetTimer() >= mWindow->GetLastFrame()) {
            mState = STATE_OPEN;
        }
        break;
    case STATE_CLOSING:
        if (mWindow->IsFreezeTask() || mWindow->GetTimer() <= 1.0f) {
            mState = STATE_CLOSED;
            mWindow->FreezeTask();
        }
        break;
    case STATE_OPEN:
        if (mTime > 0) {
            if (--mTime == 0) {
                mState = STATE_CLOSING;
                mWindow->SetStep(-1.5f);
            }
        }
        break;
    }

    atn::Vector4 uv = Config::instance_->mUnk48C.fn_80124C6C(0);
    mWindow->SetVariableUv("btnUv", uv);
    mWindow->SetVariableUv("btnUvMask", uv);
}

void GameMessageWindow::Open(GameMessage* message, int time) {
    mMessage = message;
    mState = STATE_OPENING;
    mWindow->SetTimer(0.0f);
    mWindow->SetStep(1.5f);
    mWindow->MeltTask();
    mTime = time;
    SetMessage();
}

void GameMessageWindow::Close(int now) {
    if (now == 0) {
        mState = STATE_CLOSING;
        mWindow->SetStep(-1.5f);
    } else {
        mState = STATE_CLOSED;
        mWindow->FreezeTask();
    }
}

void GameMessageWindow::CloseChoice() {
    mChoice->Close();
    if (IsOpen()) {
        mState = STATE_OPEN;
    }
}

void GameMessageWindow::ChangeMessage(GameMessage* message, int time) {
    mMessage = message;
    mTime = time;
    SetMessage();
}

void GameMessageWindow::OpenChoice(int id) {
    if (GameTask::instance_ != 0 && GameTask::instance_->GetScene() != 0) {
        GameMessage* message = GameTask::instance_->GetScene()->fn_803CC6B4(id);
        if (message != 0) {
            OpenChoice(message);
        }
    }
}

void GameMessageWindow::OpenChoice(GameMessage* message) {
    mChoice->Open(message);
    if (IsOpen()) {
        mState = STATE_CHOICE;
    }
}

int GameMessageWindow::IsDecided() const {
    if (mState == STATE_OPEN) {
        return atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4);
    }
    return 0;
}
