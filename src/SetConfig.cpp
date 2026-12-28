#include "SetConfig.h"

#include <revolution/SC.h>
#include <string.h>

#include "Config.h"
#include "MemoryTag.h"
#include "atn/RenderConfig.h"
#include "atn/SoundManager.h"

SetConfig* SetConfig::instance_;

inline void SetConfig::Unk24::SetDefault() {
    mUnk00 = 0;
    mUnk04 = 0;
    mUnk08 = 0;
    mUnk0C = 0;
    mUnk10 = 0;
    memset(mUnk14, 0, sizeof(mUnk14));
}

inline void SetConfig::Unk40::SetDefault() {
    mUnk00 = 1.0f;
    mUnk04 = 1.0f;
    mUnk08 = 0.8f;
    mUnk0C = 1.0f;
    mRotDelay = 31.0f;
    mUnk10 = FLAG_10;
}

inline void SetConfig::Unk58::SetDefault() {
    mUnk00 = 2;
    mUnk04 = 1;
    mUnk08 = 1;
    mUnk0C = 1;
    memset(mUnk10, 0, sizeof(mUnk10));
}

inline void SetConfig::Unk78::SetDefault() {
    mUnk00 = 1;
    mUnk04 = 1;
    mUnk08 = 1;
    mUnk0C = 0;
    memset(mUnk10, 0, sizeof(mUnk10));
}

SetConfig::SetConfig()
    : mSwingReplay(1), mPlayerHpBarShow(0), mAutoSave(1), mTacviewHint(1), mDrawHateLine(1), mCampVariation(0),
      mWindKey(1), mBrightness(0) {
    mShakeType = Config::instance_->mPlayer.mUnk00;
    fn_8057EF44();
}

SetConfig::~SetConfig() {
    if (instance_ != 0) {
        instance_ = 0;
    }
}

void SetConfig::fn_8057E8C8() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) SetConfig;
    }
}

void SetConfig::fn_8057EAF4() {
    atn::MindowsFolder* root = mFolder.CreateFolder("SetConfig");

    atn::MindowsFolder* folder = root->AddFolder("Controller");
    folder->AddInt("AttackType", &mUnk24.mUnk04, 0, 2, 1, 0, 0);
    folder->AddInt("DiveType", &mUnk24.mUnk08, 0, 2, 1, 0, 0);
    folder->AddInt("InTacviewType", &mUnk24.mUnk0C, 0, 2, 1, 0, 0);
    folder->AddInt("GatheringType", &mUnk24.mUnk10, 0, 2, 1, 0, 0);

    folder = root->AddFolder("Camera");
    folder->AddFloat("RollbackSpeed", &mUnk40.mUnk08, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddFloat("CameraRotSpeed", &mUnk40.mUnk0C, 0.0f, 2.0f, 0.1f, 0, 0);
    folder->AddFloat("TurnSpeed", &mUnk40.mUnk04, 0.2f, 1.5f, 0.1f, 0, 0);
    folder->AddFloat("AttackTurnSpeed", &mUnk40.mUnk00, 0.2f, 1.5f, 0.1f, 0, 0);
    folder->AddFloat("RotDelay", &mUnk40.mRotDelay, 1.0f, 60.0f, 1.0f, 0, 0);

    folder = root->AddFolder("BattleUI");
    folder->AddInt("DrawHateLine", &mUnk58.mUnk00, 0, 4, 1, 0, 0);
    folder->AddBool("DrawEnemyHP", &mUnk58.mUnk04, 0, 0);
    folder->AddBool("DrawEnemyPopup", &mUnk58.mUnk08, 0, 0);
    folder->AddBool("DrawFriendPopup", &mUnk58.mUnk0C, 0, 0);

    folder = root->AddFolder("EventUI");
    folder->AddBool("ShowDialog", &mUnk78.mUnk00, 0, 0);
    folder->AddBool("ShowTutorial", &mUnk78.mUnk04, 0, 0);
    folder->AddInt("EventSkipType", &mUnk78.mUnk08, 0, 3, 1, 0, 0);
    folder->AddBool("EventCameraControl", &mUnk78.mUnk0C, 0, 0);

    folder = root->AddFolder("Sound");
    folder->AddInt("SoundType", &mSound.mMode, 0, 3, 1, 0, 0);
    folder->AddFloat("BGM Volume", &mSound.mVolume0, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddFloat("SE Volume", &mSound.mVolume1, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddFloat("Voice Volume", &mSound.mVolume2, 0.0f, 1.0f, 0.1f, 0, 0);

    root->AddInt("WindKey", &mWindKey, 0, 2, 1, 0, 0);
    root->AddBool("PlayerHpBarShow", &mPlayerHpBarShow, 0, 0);
    root->AddBool("DrawHateLine", &mDrawHateLine, 0, 0);
    root->AddBool("autoSave", &mAutoSave, 0, 0);
    root->AddInt("CampVariation", &mCampVariation, 0, 1, 1, 0, 0);
    root->AddBool("TacviewHint", &mTacviewHint, 0, 0);
    root->AddInt("shakeType", &mShakeType, 0, 1, 1, 0, 0);
    root->AddBool("SwingReplay", &mSwingReplay, 0, 0);
}

void SetConfig::fn_8057EF44() {
    mUnk24.SetDefault();
    mUnk40.SetDefault();
    mUnk58.SetDefault();
    mUnk78.SetDefault();

    mSound.mMode = 1;
    mSound.mVolume0 = 1.0f;
    mSound.mVolume1 = 1.0f;
    mSound.mVolume2 = 1.0f;
    fn_8057F0FC();
    SetSound(mSound);
    SetBrightness(0);
}

void SetConfig::fn_8057F0FC() {
    u8 mode = SCGetSoundMode();
    if (mode == SC_SND_MONO) {
        mSound.mMode = 2;
    } else if (mode == SC_SND_SURROUND) {
        mSound.mMode = 0;
    } else {
        mSound.mMode = 1;
    }
}

void SetConfig::SetSoundMode(int mode) {
    mSound.mMode = mode;
    if (mode == 2) {
        atn::SoundManager::instance_->mOutputMode = 3;
    } else if (mode == 0) {
        atn::SoundManager::instance_->mOutputMode = 2;
    } else {
        atn::SoundManager::instance_->mOutputMode = 0;
    }
}

void SetConfig::SetBrightness(int brightness) {
    mBrightness = brightness;
    if (atn::RenderConfig::instance_ != 0) {
        atn::RenderConfig::instance_->mDebugParam.mUnk034 = mBrightness + 10;
    }
}

void SetConfig::SetSound(const Sound& sound) {
    mSound = sound;
    if (atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->SetPlayerVolume(0, mSound.mVolume0, 0);
        atn::SoundManager::instance_->SetPlayerVolume(1, mSound.mVolume1, 0);
        atn::SoundManager::instance_->SetPlayerVolume(2, mSound.mVolume2, 0);
        switch (mSound.mMode) {
        case 0:
            atn::SoundManager::instance_->mOutputMode = 2;
            break;
        case 2:
            atn::SoundManager::instance_->mOutputMode = 3;
            break;
        default:
            atn::SoundManager::instance_->mOutputMode = 0;
            break;
        }
    }
}
