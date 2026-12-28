#include "ResetShutdown.h"

#include <revolution/GX.h>
#include <revolution/HBM.h>
#include <revolution/OS.h>
#include <revolution/VI.h>

#include "Config.h"
#include "ErrorManager.h"
#include "HomeButtonMenu.h"
#include "MemoryTag.h"
#include "atn/FadeColor.h"
#include "atn/NandManager.h"
#include "atn/Pad.h"
#include "atn/SequenceControl.h"
#include "atn/Task.h"
#include "main.h"

ResetShutdown* ResetShutdown::instance_;

inline void ResetShutdown::StopGame() {
    if (ErrorManager::instance_ != 0) {
        ErrorManager::instance_->mUnk20 = 1;
    }
    if (atn::SequenceControl::m_pSequenceControl != 0) {
        atn::SequenceControl::m_pSequenceControl->SetTaskPause(1);
    }
    if (HomeButtonMenu::instance_ != 0) {
        HomeButtonMenu::instance_->mIsEnabled = 0;
        HomeButtonMenu::instance_->mIsIconEnabled = 0;
    }
}

inline void ResetShutdown::StartFade() {
    if (lbl_8087F530 != 0 && ErrorManager::instance_ != 0 && !ErrorManager::instance_->IsLoading()) {
        mUnk18 = atn::FadeColor::fn_8006A250(lbl_8087F530, 20, 0, 0xFF000000);
        mUnk18->mHold = 300000;
        mUnk18->mDepth = -1000000.0f;
        mUnk18->mUnk78 = 1;
        mUnk18->mActive = 1;
        StopGame();
    } else {
        mUnk20 = 1;
    }
    OSSetResetCallback(0);
    OSSetPowerCallback(0);
}

inline void ResetShutdown::RequestShutdown() {
    if (mUnk24) {
        mUnk2C = 1;
        return;
    }
    mUnk04 = 1;
    StopGame();
}

// 0x80570B4C, name descriptive: the reset button was pressed
static void OnResetButton() {
    ResetShutdown::instance_->RequestRestart(0);
}

// 0x80570BD4, name descriptive: the power button was pressed
static void OnPowerButton() {
    ResetShutdown::instance_->RequestShutdown();
}

ResetShutdown::ResetShutdown()
    : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0), mUnk1C(0), mUnk20(0), mUnk24(0),
      mUnk28(0), mUnk2C(0) {
    OSSetResetCallback(OnResetButton);
    OSSetPowerCallback(OnPowerButton);
}

void ResetShutdown::CreateInstance() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) ResetShutdown;
    }
}

void ResetShutdown::Update() {
    int error;
    if (!mUnk24) {
        if (mUnk28) {
            mUnk28 = 0;
            RequestRestart(0);
        }
        if (mUnk2C) {
            mUnk2C = 0;
            RequestShutdown();
        }
    }

    if (mUnk14) {
        if (mUnk00 && mUnk08 && !atn::NandManager::instance_->IsProcessing(error)) {
            OSRestart(0);
        }
        return;
    }

    if (mUnk20 || mUnk18 != 0) {
        if (mUnk18 != 0 && HomeButtonMenu::instance_ != 0 && HomeButtonMenu::instance_->IsOpen()) {
            // The tasks do not run while the home button menu is open.
            mUnk18->SetDrawnTask();
            mUnk18->fn_8006A0F4();
        }
        if (mUnk20 || (mUnk18 != 0 && mUnk18->mTime > mUnk18->mDuration)) {
            if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsProcessing(error)) {
                return;
            }
            VISetPreRetraceCallback(0);
            VISetPostRetraceCallback(0);
            GXSetBreakPtCallback(0);
            VISetBlack(TRUE);
            VIFlush();
            VIWaitForRetrace();
            if (mUnk00) {
                OSRestart(0);
            } else if (mUnk0C) {
                OSReturnToMenu();
            } else if (mUnk10) {
                OSReturnToDataManager();
            } else {
                OSShutdownSystem();
            }
        }
        return;
    }

    if (mUnk00) {
        if (HomeButtonMenu::instance_ != 0 && (HomeButtonMenu::instance_->mState == HomeButtonMenu::STATE_OPEN ||
                                               HomeButtonMenu::instance_->mState == HomeButtonMenu::STATE_END)) {
            if (mUnk08) {
                if (!atn::NandManager::instance_->IsProcessing(error)) {
                    OSRestart(0);
                }
            } else {
                HBMStartBlackOut();
                mUnk14 = 1;
                OSSetResetCallback(0);
                OSSetPowerCallback(0);
                StopGame();
            }
        } else {
            StartFade();
        }
    } else if (mUnk0C) {
        if (mUnk08) {
            if (!atn::NandManager::instance_->IsProcessing(error)) {
                OSReturnToMenu();
            }
        } else {
            StartFade();
        }
    } else if (mUnk10) {
        StartFade();
    } else if (mUnk04) {
        StartFade();
    }

    if (atn::Pad::instance_ != 0) {
        mUnk1C++;
        if (atn::Pad::instance_->IsAnyKeyOn(atn::Pad::PORT_0, 1) ||
            atn::Pad::instance_->IsAnyStickOn(atn::Pad::PORT_0)) {
            mUnk1C = 0;
        }
        if (Config::instance_->mIsDemo && mUnk1C > 3 * 60 * 30) {
            RequestRestart(0);
        }
    }
}

void ResetShutdown::RequestRestart(int isImmediate) {
    if (mUnk24) {
        mUnk28 = 1;
        return;
    }
    mUnk00 = 1;
    mUnk08 = isImmediate;
    StopGame();
}

void ResetShutdown::RequestReturnToMenu(int isImmediate) {
    mUnk0C = 1;
    mUnk08 = isImmediate;
    StopGame();
}

void ResetShutdown::RequestReturnToDataManager(int isImmediate) {
    mUnk10 = 1;
    mUnk08 = isImmediate;
    StopGame();
}
