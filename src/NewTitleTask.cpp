#include "NewTitleTask.h"

#include <stdio.h>
#include <string.h>

#include "Config.h"
#include "GameLoadBackground.h"
#include "GameLoadTask.h"
#include "GameSaveBackground.h"
#include "GameSaveBanner.h"
#include "GameSaveLoadCommon.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MapManager.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "MenuLoadTask.h"
#include "SequenceRegister.h"
#include "atn/AudioDevice.h"
#include "atn/Csv.h"
#include "atn/D2A_Common.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/ErrorMessage.h"
#include "atn/FadeCapture.h"
#include "atn/FadeColor.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/IRenderLayer.h"
#include "atn/Loader.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/NandManager.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundHandle.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "atn/WiiPad.h"
#include "gmk/ScriptParam.h"

// Unknown class with the instance pointer 0x8087F420. It shows the messages of the save data functions: 0x80364E7C
// opens a message, 0x8036503C reads the buttons and 0x80365320 closes it.
struct Unk8087F420 {
    // Also inlined in the constructor of the GameScene; the name is descriptive.
    void SetLoading(int loading) {
        mUnk18 = loading;
        mUnk1C = loading;
    }

    unsigned char mUnk00[0x0C];  // +0x00, unknown
    int mUnk0C;                  // +0x0C, 1 while the title exists
    unsigned char mUnk10[0x08];  // +0x10, unknown
    int mUnk18;                  // +0x18, 1 while the .pk files of a scene are requested
    int mUnk1C;                  // +0x1C, the same
    unsigned char mUnk20[0x20];  // +0x20, unknown
    int mUnk40;                  // +0x40, choice in the message, 0 is yes
};
extern Unk8087F420* lbl_8087F420;

// Unknown class with the instance pointer 0x8087F9A0, used by the home button menu.
struct HomeButtonMenuHandle {
    unsigned char mUnk00[0x24];  // +0x00, unknown
    int mUnk24;                  // +0x24, 1 while the save file is written
};
extern "C" HomeButtonMenuHandle* lbl_8087F9A0;

extern MenuLoadTask* lbl_8087F06C;    // set by MenuLoadTask
extern GameSaveBanner* lbl_8087F470;  // set by GameSaveBanner

// Functions that are not decompiled yet. Methods get the object as first argument.
extern "C" {
void fn_8004829C(atn::AudioDevice* device, const char* const* groups, int num);
void fn_8004895C(atn::AudioDevice* device);
void fn_8004BF64(atn::Camera* camera, float a, float b);  // moves the camera with the pad
void fn_8006144C(atn::DrawHelper* helper, unsigned int color, float x0, float y0, float x1, float y1, float z);
int fn_8006A204(atn::FadeCommon* fade);  // is it over
float fn_80076FF8(atn::GraphicsDevice* device);
int fn_800A45D0(atn::NandManager* nand, const char* name, int* error, int a, int b);  // does the file exist
int fn_800A472C(atn::NandManager* nand, unsigned int* length, int* error);            // length of the open file
void fn_800A4794(atn::NandManager* nand, const char* name, int size, int* error);     // creates a file
void fn_800A4AD4(atn::NandManager* nand, int size, int fileNum, int* error);          // looks for free space
void fn_800A4BE4(atn::NandManager* nand, const char* name, int* error);               // opens a file
void fn_800A4E08(atn::NandManager* nand, int* error);                                 // closes it
void fn_800A4F0C(atn::NandManager* nand, const char* name, int* error);               // deletes a file
int fn_800C310C(int a);
void fn_800CDF84(atn::SoundManager* manager);
void fn_800CE368(atn::SoundManager* manager);
void fn_800CF45C(atn::SoundManager* manager, int frame, int a);
float fn_801F0544(atn::d2a::VarCurve* const* curve, int frame);
void fn_80239798(atn::Task* parent, int a, int b, int c, int d);  // creates the EffectManager
void fn_80364E7C(Unk8087F420* message, int no);
void fn_8036503C(Unk8087F420* message);
void fn_80365320(Unk8087F420* message);
void fn_803B84DC(char* name);             // path of the banner
void fn_803B854C(char* name, int* size);  // path and size of the save file
int fn_803B8AC4(const char* name);        // does the file exist
void fn_803B9638(GameSaveBanner* banner);
int fn_803B97C8(GameSaveBanner* banner);  // size of the file
int fn_803BEAB4(const GameSaveDataHeader* header);
GimmickCommon* fn_803EEE10(GimmickManager* manager, int id, int no);
void fn_8046ECDC(atn::Loader* loader, int arg);
void fn_8047043C(atn::MotionSetRefHolder* holder, const char* name, int a, int b);
void fn_805715C8(HomeButtonMenuHandle* menu, int a);
}

// Missing in the string.h of libs/.
extern "C" char* strtok(char* str, const char* delim);

struct VoiceLanguage {
    const char* mName;  // +0x00
    int mLang;          // +0x04
};
static VoiceLanguage sVoiceLanguages[] = {
    {"Japanese", 0},
    {"English", 1},
};

// Sounds of the menu.
static const char* const sSoundNames[] = {
    "SE_UICOM_001",
    "SE_UICOM_002",
    "SE_UICOM_003",
    "SE_UICOM_018",
};
enum { SOUND_DECIDE, SOUND_CANCEL, SOUND_CURSOR };

// Lines of the menu: 0 loads a game, 1 is a new game, 2 the multiplayer mode.
static const int sMenu[] = {0, 1, 2};
static const int sMenuNoMultiPlay[] = {0, 1};
static const int sMenuNewGame[] = {1};

NewTitleTask* NewTitleTask::SetTask(atn::Task* parent, int arg1) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewTitleTask(parent, arg1);
    }
    return 0;
}

NewTitleTask::NewTitleTask(atn::Task* parent, int arg1)
    : Task(parent), mUnk5C(0), mUnk64(atn::Camera::CAM_TYPE_0, atn::Camera::CAM_PROJECTION_0), mUnk258(0),
      mUnk260(arg1), mUnk264(0), mUnk2A8(0), mState(0), mUnk2B0(0), mUnk2B8(0), mUnk2BC(0), mUnk2C4(1), mUnk2C8(0),
      mFreeCamera(0), mCameraPos(13.7977f, 19.7862f, 33.8753f), mCameraTarget(-73.4619f, 21.8608f, -115.7171f),
      mUnk334(-17.5f, -3.0f, -47.0f), mCameraAngle(atn::math::DegreeToRadian(60.0f)), mAspectOfs(0.22f), mUnk6E0(0), mUnk6E8(0), mUnkBAC(0),
      mUnkBB0(0) {
    mUnk2D0.clear();
    mUnk2DC = 0;
    mUnk2E0 = 0;
    mUnk2E4.clear();
    mUnk2C8 = atn::FadeColor::fn_8006A250(parent, 30, 0xFF000000, 0);
    mUnk2C8->mStart = 0;
    mUnk2C8->mDuration = 1;
    mUnk2C8->mHold = 999999999;
    mUnk2C8->mColorStart = 0xFF000000;
    mUnk2C8->mColorEnd = 0xFF000000;
    mUnk2C8->mDepth = -100.0f;
    mUnk2C8->mActive = 1;
    mUnk2CC = atn::FadeCapture::SetTask(this, 10, 0xFFFFFFFF, 0x00FFFFFF, 1);
    mUnk2CC->SetTaskPause(1);
    mUnk2CC->SetUnk78(18);
    fn_800CDF84(atn::SoundManager::instance_);
    const char* groups[] = {"GROUP_SYSTEM"};
    fn_8004829C(atn::AudioDevice::GetInstance(), groups, 1);
    fn_80239798(parent, 0x240, 0x480, 8, 0x180);
    MapManager::SetTask(this);
    GimmickManager::SetTask(this);

    atn::RenderConfig::MotionBlur blur = atn::RenderConfig::GetInstance()->GetMotionBlur();
    blur.mUnk00 = 0;
    blur.mUnk18 = 1;
    blur.mUnk20 = 0.02f;
    atn::RenderConfig::GetInstance()->SetMotionBlur(blur);
    mUnk3EC = atn::RenderConfig::GetInstance()->mUnk374;
    mUnk3EC.mZoom = -0.55f;
    mUnk3EC.mColor = atn::Color(0.0f, 0.0f, 0.0f, 1.0f);
    mUnk3EC.mEnabled = 1;
    mUnk410 = mUnk3EC;
    mUnk434 = &mUnk3EC;

    if (Config::instance_->mUnk15C != 0) {
        mStopTime = 60;
    } else {
        mStopTime = 0;
    }
    memset(mUnk6C0, 0, sizeof(mUnk6C0));
    mUnk6E0 = GameLoadBackground::SetTask(this);
    char name[0x100];
    int offset;
    GameSaveLoadCommon::GetSaveFilename(name, offset, -1);
    if (fn_803B8AC4(name)) {
        mUnk6E0->Start(name, mUnk6C0, sizeof(mUnk6C0), offset);
    }

    mUnk348.mPos = atn::Vector3(0.0f, -99500.0f, 0.0f);
    mUnk348.mTgt = atn::Vector3(0.0f, -99500.0f, 10.0f);
    mUnk348.mAng = atn::math::DegreeToRadian(60.0f);
    mUnk348.mLerpRate = 1.0f;
    if (lbl_8087F420 != 0) {
        lbl_8087F420->mUnk0C = 1;
    }
    if (atn::WiiPad::instance_ != 0) {
        atn::WiiPad::instance_->mUnk40E0 = 1;
    }
}

NewTitleTask::~NewTitleTask() {
    if (mState != STATE_END) {
        mUnk2C8->DeleteTask();
    }
    atn::RenderConfig::MotionBlur blur = atn::RenderConfig::GetInstance()->GetMotionBlur();
    blur.mUnk00 = 0;
    blur.mUnk18 = 0;
    atn::RenderConfig::GetInstance()->SetMotionBlur(blur);
    atn::RenderConfig::Unk374 effect = atn::RenderConfig::GetInstance()->mUnk374;
    effect.mEnabled = 0;
    atn::RenderConfig::GetInstance()->SetUnk374(effect);
    fn_8004895C(atn::AudioDevice::GetInstance());
    fn_800CE368(atn::SoundManager::instance_);
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->DeleteTask();
    }
    if (lbl_8087F420 != 0) {
        lbl_8087F420->mUnk0C = 0;
    }
    if (atn::WiiPad::instance_ != 0) {
        atn::WiiPad::instance_->mUnk40E0 = 0;
    }
    if (lbl_8087F9A0 != 0 && lbl_8087F9A0->mUnk24 != 0) {
        lbl_8087F9A0->mUnk24 = 0;
    }
}

inline void NewTitleTask::Unk6EC::Save() {
    mScene = *atn::RenderManager::instance_->fn_800C16B4();
    mShadow = atn::RenderConfig::GetInstance()->mShadow;
    mClearColor = atn::RenderConfig::instance_->GetClearColor();
    mBloom = atn::RenderConfig::instance_->GetBloom();
    mDof = atn::RenderConfig::instance_->GetDof();
    mColorMatrix = atn::RenderConfig::instance_->GetColorMatrix();
    mGamma = atn::RenderConfig::instance_->GetGamma();
    if (atn::RenderManager::instance_->mLayers[4] != 0) {
        mUnk4BC = atn::RenderManager::instance_->mLayers[4]->IsEnabled();
    } else {
        mUnk4BC = 0;
    }
}

inline void NewTitleTask::Unk6EC::Restore() {
    *atn::RenderManager::instance_->fn_800C16B4() = mScene;
    atn::RenderConfig::instance_->SetClearColor(mClearColor);
    atn::RenderConfig::instance_->SetDof(mDof);
    atn::RenderConfig::instance_->SetBloom(mBloom);
    atn::RenderConfig::instance_->SetShadowParams(mShadow);
    atn::RenderConfig::instance_->SetColorMatrix(mColorMatrix);
    atn::RenderConfig::instance_->SetGamma(mGamma);
    if (atn::RenderManager::instance_->mLayers[4] != 0) {
        atn::RenderManager::instance_->mLayers[4]->SetEnabled(mUnk4BC);
    }
}

bool NewTitleTask::Query() {
    fn_8046ECDC(atn::Loader::sInstance, 0);
    if (mUnk2A8 == 0) {
        if (!mUnk6E0->mUnk154) {
            mUnk2A8++;
            mUnk6E4 = GameLoadTask::SetTask(this, GameLoadTask::Option("\0", 1));
            mUnk6E4->mUnkD64 = 0;
            GameSaveFileInfo* info = (GameSaveFileInfo*)mUnk6C0;
            info->fn_803CE448();
            if (!info->fn_803CE44C() && Config::instance_ != 0) {
                Config::instance_->mUnk1140 = info->mUnk0A & 1;
                Config::instance_->mUnk113C = info->mUnk08;
            }
            // The title changes with the progress of the last game.
            if (mUnk260 == -1) {
                int scene = !info->fn_803CE44C() ? info->mUnk00 : 0;
                if (scene < 106000) {
                    mUnk260 = 0;
                } else if (scene < 201000) {
                    mUnk260 = 3;
                } else if (scene < 301000) {
                    mUnk260 = 4;
                } else if (scene < 401000) {
                    mUnk260 = 5;
                } else if (scene < 409000) {
                    mUnk260 = 6;
                } else if (scene < 501000) {
                    mUnk260 = 7;
                } else if (scene < 600000) {
                    mUnk260 = 8;
                } else {
                    mUnk260 = 2;
                }
            }
            if (Config::instance_->mUnk194 != 0) {
                mUnk260 = 0;
            }
            char name[0x100];
            sprintf(name, "preload/title%02d.pk", mUnk260);
            if (lbl_8087F420 != 0) {
                lbl_8087F420->SetLoading(1);
            }
            fn_8047043C(&mUnk6A0, name, 0, 0);
            if (lbl_8087F420 != 0) {
                lbl_8087F420->SetLoading(0);
            }
            mUnk290.LoadRequest("be010_006.efp");
            mUnk29C.LoadRequest("be010_005.efp");
            mUnk48 = atn::D2A_Task::SetTask(this, "/data/d2anime/title_logo_laststory.d2a", 0);
            mUnk48->SetTaskPause(1);
            mUnk4C = atn::D2A_Task::SetTask(this, "/data/d2anime/title_logo_laststory_cl.d2a", 0);
            mUnk4C->SetTaskPause(1);
            mUnk50 = atn::D2A_Task::SetTask(this, "/data/d2anime/title_logo_nm.d2a", 0);
            mUnk50->SetTaskPause(1);
            mUnk54 = atn::D2A_Task::SetTask(this, "/data/d2anime/title_logo_laststory_push_op.d2a", 0);
            mUnk54->SetTaskPause(1);
            mUnk58 = atn::D2A_Task::SetTask(this, "/data/d2anime/title_logo_laststory_push_loop.d2a", 0);
            mUnk58->SetTaskPause(1);
            mUnk60 = atn::D2A_Task::SetTask(this, "/data/d2anime/title_cursor.d2a", 0);
            mUnk60->SetTaskPause(1);
            char param[0x100];
            sprintf(param, "database/title/title_param%02d.csv", mUnk260);
            mUnk438.VFunc01(param);
        }
    } else if (mUnk2A8 == 1) {
        if (IsChildTaskAllQueried() && !fn_800C310C(0) && !mUnk438.IsLoading() && !mUnk290.IsLoading() &&
            !mUnk29C.IsLoading()) {
            mUnk2A8++;
            fn_80536CAC();
            mUnk268.Load("BGM_SYST001", 0);
            mUnk258 = MapTask::SetTask(this, mUnk4A0);
            mUnk258->SetTaskPause(1);
            mUnk5C = atn::D2A_Task::SetTask(this, mUnk5A0, 0);
            mUnk5C->SetTaskPause(1);
            mUnk368 = mUnk440;
            mUnk388 = mUnk440;
            mUnk3A8 = mUnk460;
            mUnk3C8 = mUnk480;
            mUnk368.mLerpRate = 1.0f;
            mUnk3E8 = &mUnk368;
        }
    } else if (mUnk2A8 == 2) {
        int isLoaded = 1;
        if (!IsChildTaskAllQueried() || mUnk268.fn_8004B0E4() || mUnk27C.fn_8004B0E4() ||
            !mUnk258->IsQueriedTask()) {
            isLoaded = 0;
        }
        if (isLoaded) {
            mUnk258->SetTaskPause(0);
            mUnk258->FreezeTask();
            mUnk6EC.Save();
            mUnk2A8 = 3;
            mUnk25C = MapTask::SetTask(this, "titlle_white.map");
            mUnk25C->SetTaskPause(1);
        }
    } else if (mUnk2A8 == 3) {
        int isLoaded = 1;
        if (!mUnk25C->IsQueriedTask()) {
            isLoaded = 0;
        }
        if (isLoaded) {
            mUnk25C->SetTaskPause(0);
            fn_80470528(&mUnk6A0);
            fn_80533BE0(STATE_LOGO);
            mUnk2F0 = fn_801F0544(&mUnk5C->GetVariableFloat("first")->mKeys, 0);
            mUnk2F4 = fn_801F0544(&mUnk5C->GetVariableFloat("second")->mKeys, 0);
            mUnk2F8 = fn_801F0544(&mUnk5C->GetVariableFloat("opSelect")->mKeys, 0);
            mUnk2FC = fn_801F0544(&mUnk5C->GetVariableFloat("opCursor")->mKeys, 0);
            mUnk300 = fn_801F0544(&mUnk60->GetVariableFloat("inFrame")->mKeys, 0);
            mUnk304 = fn_801F0544(&mUnk60->GetVariableFloat("selectFrame")->mKeys, 0);
            mUnk5C->SetLoop(0);
            mUnk5C->SetTaskPause(0);
            mUnk60->SetLoop(0);
            mUnk60->SetTaskPause(0);
            mUnk48->SetLoop(0);
            mUnk48->SetTaskPause(0);
            mUnk4C->SetLoop(0);
            mUnk4C->SetTimerStep(0.0f);
            mUnk4C->SetTaskPause(0);
            mUnk50->SetLoop(0);
            mUnk50->SetTaskPause(0);
            mUnk54->SetLoop(0);
            mUnk54->SetTaskPause(0);
            mUnk58->SetTaskPause(0);
            mUnk2C8->mPauseAtEnd = 1;
            mUnk2C8->mStart = 0;
            mUnk2C8->mDuration = Config::instance_->mTitle.mMaskFadeTime;
            mUnk2C8->mHold = 0;
            mUnk2C8->mColorStart = 0xFF000000;
            mUnk2C8->mColorEnd = 0;
            mUnk2C8->mDepth = -100.0f;
            mUnk2C8->mTime = 0;
            mUnk2C8->mActive = 1;
            mUnk64.SetPosition(mUnk368.mPos);
            mUnk64.SetTarget(mUnk368.mTgt);
            mUnk64.mUpVector.Set(0.0f, 1.0f, 0.0f);
            mUnk64.SetAngleOfView(mUnk368.mAng);
            mUnk64.SetAspectRate(fn_80076FF8(atn::GraphicsDevice::instance_));

            atn::MindowsFolder* folder = mUnk314.CreateFolder("NewTitle");
            folder->AddBool("FreeCamera", &mFreeCamera, 0, 0);
            folder->AddVector3("CameraPos", &mCameraPos, -1.0e16f, 1.0e16f, 1.0f, 0, 0);
            folder->AddVector3("CameraTarget", &mCameraTarget, -1.0e16f, 1.0e16f, 1.0f, 0, 0);
            folder->AddRadian("CameraAngle", &mCameraAngle, 0.0f, 1.5707964f, 1.0f, 0, 0);
            folder->AddInt("StopTime", &mStopTime, 0, 10000, 1, 0, 0);
            folder->AddFloat("Damage Zoom", &mUnk410.mZoom, -1000.0f, 1000.0f, 0.1f, 0, 0);
            folder->AddFloat("AspectOfs", &mAspectOfs, 0.0f, 100.0f, 0.01f, 0, 0);

            for (unsigned int i = 0; i < mUnk2D0.size(); i++) {
                Unk2D0& change = mUnk2D0[i];
                GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, change.mUnk00, change.mUnk04);
                if (gimmick != 0) {
                    gimmick->Slot26(change.mUnk08);
                } else if (atn::ErrorMessage::instance_ != 0) {
                    char text[0x100];
                    sprintf(text, "error: not found change Gimmick[gm%d_%d_%d]\n", change.mUnk00 / 1000,
                            change.mUnk00 % 1000, change.mUnk04);
                    atn::ErrorMessage::instance_->AddError(text);
                }
            }

            mUnk2C4 = 1;
            for (int i = 0; i < 17; i++) {
                if (fn_803BEAB4(&mUnk6E4->mUnk4C[i])) {
                    mUnk2C4 = 0;
                    break;
                }
            }
            if (mUnk6E0->GetLastError() != 0) {
                mUnk6E0->DeleteTask();
                mUnk6E0 = 0;
            }
            if (mUnk2C4 != 0) {
                mUnk6E4->DeleteTask();
                mUnk6E4 = 0;
            }
            return true;
        }
    }
    return false;
}

int NewTitleTask::fn_80533A2C(int num, int direction) {
    int move = 0;
    if (direction == 0) {
        if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) ||
            atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
            move = -1;
        } else if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1) ||
                   atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
            move = 1;
        }
    } else if (direction == 1) {
        if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2) ||
            atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23)) {
            move = -1;
        } else if (atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3) ||
                   atn::Pad::instance_->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
            move = 1;
        }
    } else {
        return 0;
    }
    int last = mUnk2B8;
    if (move != 0) {
        mUnk2B8 += move;
        if (mUnk2B8 < 0) {
            mUnk2B8 += num;
        }
        if (mUnk2B8 >= num) {
            mUnk2B8 -= num;
        }
        atn::SE::Play(sSoundNames[SOUND_CURSOR], 1.0f, 0, -1);
    }
    return last != mUnk2B8;
}

void NewTitleTask::fn_80533BE0(int state) {
    mUnk2B0 = mState;
    mState = state;
    switch (state) {
        case STATE_LOGO:
            mUnk3E8 = &mUnk348;
            fn_80232B7C(this, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk290, 0, 1.0f);
            mUnk2C0 = 0;
            mUnk48->SetTimer(0.0f);
            mUnk50->SetTimer(0.0f);
            break;
        case STATE_MAP:
            mUnk434 = &mUnk410;
            mUnk2CC->SetTaskPause(0);
            mUnk2CC->mDeleteAtEnd = 1;
            mUnk2CC->mHold = 0;
            mUnk2CC->mStart = 0;
            mUnk2CC->mColorStart = 0xFFFFFFFF;
            mUnk2CC->mColorEnd = 0x00FFFFFF;
            mUnk2CC->SetUnk78(18);
            mUnk2CC->mDuration = 60;
            mUnk2CC->mTime = 0;
            mUnk2CC->mDepth = -100.0f;
            mUnk2CC->fn_8006A900();
            mUnk2C0 = 0;
            if (mUnk268.mUnk08.GetCore() != 0) {
                mUnk268.Stop(90);
            }
            if (mUnk27C.mUnk08.GetCore() != 0) {
                mUnk27C.Start(1.0f, 90);
            }
            break;
        case STATE_READY:
            mUnk434 = &mUnk410;
            if (mUnk2B0 == STATE_MENU_OUT) {
                mUnk3E8 = &mUnk388;
            } else {
                mUnk3E8 = &mUnk368;
            }
            mUnk48->SetTimer(29.0f);
            mUnk50->SetTimer(29.0f);
            mUnk5C->SetTimer(0.0f);
            mUnk5C->SetTimerStep(1.0f);
            mUnk60->SetTimer(0.0f);
            mUnk60->SetTimerStep(0.0f);
            mUnk2C0 = 0;
            for (unsigned int i = 0; i < mUnk2D0.size(); i++) {
                Unk2D0& change = mUnk2D0[i];
                GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, change.mUnk00, change.mUnk04);
                if (gimmick != 0) {
                    gimmick->Slot26(change.mUnk08);
                }
            }
            break;
        case STATE_PUSH:
            mUnk60->SetTimerStep(1.0f);
            mUnk2C0 = 0;
            break;
        case STATE_MENU_IN:
            mUnk3E8 = &mUnk3A8;
            mUnk2B8 = 0;
            mUnk2BC = 0;
            for (unsigned int i = 0; i < mUnk2D0.size(); i++) {
                Unk2D0& change = mUnk2D0[i];
                GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, change.mUnk00, change.mUnk04);
                if (gimmick != 0 && change.mUnk0C != 0) {
                    gmk::ScriptParam param(change.mUnk0C);
                    gimmick->ScriptTrigger(&param);
                }
            }
            break;
        case STATE_MENU_OUT:
            mUnk3E8 = &mUnk388;
            mUnk2B8 = 0;
            mUnk2BC = 0;
            mUnk60->SetTimerStep(0.0f);
            mUnk5C->SetTimerStep(0.0f);
            mUnk4C->SetTimer(mUnk4C->GetLastFrame());
            mUnk5C->SetTimerStep(-2.0f);
            mUnk60->SetTimerStep(-2.0f);
            break;
        case STATE_MENU:
            mUnk3E8 = &mUnk3A8;
            if (mUnk2B0 == STATE_13 || mUnk2B0 == STATE_LANGUAGE) {
                mUnk2B8 = 0;
                mUnk2BC = 0;
            }
            mUnk5C->SetTimerStep(-2.0f);
            mUnk60->SetTimer(5.0f);
            mUnk60->SetTimerStep(0.0f);
            break;
        case STATE_DECIDED:
            mUnk60->SetTimerStep(1.0f);
            mUnk5C->SetTimerStep(1.0f);
            mUnk3E8 = &mUnk3C8;
            break;
        case STATE_13:
        case STATE_LANGUAGE:
            mUnk2B8 = 0;
            break;
        case STATE_LOAD:
            if (lbl_8087F06C == 0) {
                MenuLoadTask::SetTask(this, mUnk6E4, mUnk6E0);
            }
            break;
        case STATE_END:
            if (mUnk27C.mUnk08.GetCore() != 0) {
                mUnk27C.Stop(90);
            }
            mUnk2C8->SetTaskPause(0);
            mUnk2C8->mDeleteAtEnd = 1;
            mUnk2C8->mStart = 0;
            mUnk2C8->mDuration = 60;
            mUnk2C8->mHold = 35;
            mUnk2C8->mColorStart = 0;
            mUnk2C8->mColorEnd = 0xFF000000;
            mUnk2C8->mDepth = -100.0f;
            mUnk2C8->mTime = 0;
            mUnk2C8->mActive = 1;
            break;
    }
}

void NewTitleTask::LoopExecute() {
    Config* config = Config::instance_;
    mUnk48->FreezeTask();
    mUnk4C->FreezeTask();
    mUnk50->FreezeTask();
    mUnk5C->FreezeTask();
    mUnk60->FreezeTask();

    if (Config::instance_->mUnk194 != 0) {
        if (mUnkBB0 != 0) {
            if (--mUnkBAC <= 0) {
                mUnkBAC = 0;
                mUnkBB0 = 0;
            }
        } else if (atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_14) &&
                   atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_12) &&
                   atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_13)) {
            if (++mUnkBAC > 30) {
                mUnkBB0 = 1;
            }
        } else {
            mUnkBAC = 0;
        }
    }

    int isPush = 0;
    switch (mState) {
        case STATE_LOGO:
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                if (mUnk48->IsFinished()) {
                    fn_80533BE0(STATE_MAP);
                    atn::SE::Play(sSoundNames[SOUND_DECIDE], 1.0f, 0, -1);
                } else {
                    mUnk2C0 = config->mTitle.mPushAFadeStart;
                    mUnk48->SetTimer(mUnk48->GetLastFrame());
                    mUnk50->SetTimer(29.0f);
                    mUnk2C8->mTime = mUnk2C8->mDuration + mUnk2C8->mStart + mUnk2C8->mHold;
                }
            }
            if (mUnk264 == 0 && mUnk2C0 >= config->mTitle.mBgmStart && mUnk268.mUnk08.GetCore() != 0) {
                mUnk268.Start(1.0f, config->mTitle.mBgmFadeTime);
                mUnk264 = 1;
            }
            if (mUnk2C0 >= config->mTitle.mTitleFadeStart) {
                mUnk48->MeltTask();
                mUnk48->SetTimerStep(1.0f);
            }
            if (mUnk2C0 >= config->mTitle.mCompanyFadeStart) {
                mUnk50->MeltTask();
                mUnk50->SetTimerStep(1.0f);
                if (mUnk50->GetTimer() >= 29.0f) {
                    mUnk50->SetTimer(29.0f);
                }
            }
            if (mUnk2C0 >= config->mTitle.mPushAFadeStart) {
                isPush = 1;
            }
            mUnk2C0++;
            break;
        case STATE_MAP:
            if (mUnk2C0 == 1) {
                mUnk48->MeltTask();
                mUnk50->MeltTask();
                mUnk3E8 = &mUnk368;
                mUnk2CC->mActive = 1;
                mUnk25C->FreezeTask();
                mUnk258->MeltTask();
                mUnk6EC.Restore();
                atn::EffectManager::instance_->GroupClear(this, 0, 0);
                fn_80232B7C(this, 1);
                atn::EffectManager::instance_->PlayEfp(mUnk29C, 0, 1.0f);
            } else {
                mUnk4C->MeltTask();
                mUnk4C->SetTimerStep(0.0f);
                mUnk4C->SetTimer(0.0f);
                int isEnd = 0;
                if (mUnk2C0 >= 60) {
                    isEnd = 1;
                }
                if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                    isEnd = 1;
                    mUnk2CC->mTime = mUnk2CC->mDuration + mUnk2CC->mStart + mUnk2CC->mHold;
                }
                if (isEnd) {
                    fn_80533BE0(STATE_READY);
                    if (mUnk2E4.size() != 0) {
                        mUnk258->fn_804A0F58(mUnk2E4[0].mUnk00, 0.0f, mUnk2E4[0].mUnk04);
                        if (mUnk2E4.size() > 1) {
                            mUnk2DC = 1;
                        }
                    }
                    return;
                }
            }
            mUnk2C0++;
            break;
        case STATE_READY:
            mUnk4C->MeltTask();
            mUnk4C->SetTimerStep(0.0f);
            mUnk4C->SetTimer(0.0f);
            if (mUnk2C0 < mStopTime) {
                mUnk2C0++;
            } else if (fn_8006A204(mUnk2C8)) {
                fn_80533BE0(STATE_PUSH);
            }
            break;
        case STATE_PUSH:
            mUnk4C->MeltTask();
            mUnk4C->SetTimerStep(0.0f);
            mUnk4C->SetTimer(0.0f);
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                GameSaveFileInfo* info = (GameSaveFileInfo*)mUnk6C0;
                if (mUnk2C4 == 0 && info->fn_803CE44C()) {
                    fn_80533BE0(STATE_FILE_ERROR);
                    if (lbl_8087F420 != 0) {
                        fn_80364E7C(lbl_8087F420, 12);
                    }
                } else {
                    char name[0x100];
                    int size;
                    fn_803B854C(name, &size);
                    int error;
                    fn_800A4BE4(atn::NandManager::instance_, name, &error);
                    if (error != 0) {
                        fn_80533BE0(STATE_FILE_ERROR);
                        if (lbl_8087F420 != 0) {
                            fn_80364E7C(lbl_8087F420, 12);
                        }
                    } else {
                        fn_80533BE0(STATE_CHECK_FILE);
                    }
                }
                atn::SE::Play(sSoundNames[SOUND_DECIDE], 1.0f, 0, -1);
            }
            if ((float)mUnk2C0 >= 300.0f) {
                isPush = 1;
            }
            mUnk2C0++;
            break;
        case STATE_CHECK_FILE: {
            mUnk4C->MeltTask();
            mUnk4C->SetTimerStep(0.0f);
            mUnk4C->SetTimer(0.0f);
            int error;
            if (!atn::NandManager::instance_->IsProcessing(error)) {
                if (error == 0) {
                    unsigned int length;
                    if (!fn_800A472C(atn::NandManager::instance_, &length, &error)) {
                        fn_80533BE0(STATE_FILE_ERROR);
                        if (lbl_8087F420 != 0) {
                            fn_80364E7C(lbl_8087F420, 12);
                        }
                    } else {
                        fn_800A4E08(atn::NandManager::instance_, &error);
                        char name[0x100];
                        int size;
                        fn_803B854C(name, &size);
                        if (length != size) {
                            fn_80533BE0(STATE_FILE_ERROR);
                            if (lbl_8087F420 != 0) {
                                fn_80364E7C(lbl_8087F420, 12);
                            }
                        } else {
                            fn_80533BE0(STATE_MENU_IN);
                        }
                    }
                } else if (error == 5 || error == 14) {
                    fn_80533BE0(STATE_FILE_ERROR);
                    if (lbl_8087F420 != 0) {
                        fn_80364E7C(lbl_8087F420, error + 7);
                    }
                } else {
                    fn_80533BE0(STATE_MENU_IN);
                }
            }
        }
        case STATE_FILE_ERROR:
            mUnk4C->MeltTask();
            mUnk4C->SetTimerStep(0.0f);
            mUnk4C->SetTimer(0.0f);
            if (lbl_8087F420 != 0) {
                fn_8036503C(lbl_8087F420);
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                if (lbl_8087F420 != 0) {
                    fn_80365320(lbl_8087F420);
                }
                if (lbl_8087F420->mUnk40 == 0) {
                    char name[0x100];
                    int size;
                    fn_803B854C(name, &size);
                    int error;
                    fn_800A4F0C(atn::NandManager::instance_, name, &error);
                    fn_80533BE0(STATE_DELETE_FILE);
                    atn::SE::Play(sSoundNames[SOUND_DECIDE], 1.0f, 0, -1);
                } else {
                    fn_80533BE0(STATE_PUSH);
                    atn::SE::Play(sSoundNames[SOUND_CANCEL], 1.0f, 0, -1);
                }
            } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                if (lbl_8087F420 != 0) {
                    fn_80365320(lbl_8087F420);
                }
                fn_80533BE0(STATE_PUSH);
                atn::SE::Play(sSoundNames[SOUND_CANCEL], 1.0f, 0, -1);
            }
            break;
        case STATE_DELETE_FILE: {
            mUnk4C->MeltTask();
            mUnk4C->SetTimerStep(0.0f);
            mUnk4C->SetTimer(0.0f);
            int error;
            if (!atn::NandManager::instance_->IsProcessing(error)) {
                if (error == 0) {
                    char name[0x100];
                    fn_803B84DC(name);
                    fn_800A4F0C(atn::NandManager::instance_, name, &error);
                    fn_80533BE0(STATE_DELETE_BANNER);
                } else {
                    mUnk2C4 = 1;
                    fn_80533BE0(STATE_MENU_IN);
                }
            }
            break;
        }
        case STATE_DELETE_BANNER: {
            mUnk4C->MeltTask();
            mUnk4C->SetTimerStep(0.0f);
            mUnk4C->SetTimer(0.0f);
            int error;
            if (!atn::NandManager::instance_->IsProcessing(error)) {
                memset(mUnk6C0, 0, sizeof(mUnk6C0));
                if (Config::instance_ != 0) {
                    Config::instance_->mUnk1140 = false;
                    Config::instance_->mUnk113C = 0;
                }
                if (mUnk6E0 != 0) {
                    mUnk6E0->DeleteTask();
                    mUnk6E0 = 0;
                }
                if (mUnk6E4 != 0) {
                    mUnk6E4->DeleteTask();
                    mUnk6E4 = 0;
                }
                mUnk2C4 = 1;
                fn_80533BE0(STATE_MENU_IN);
            }
            break;
        }
        case STATE_MENU_IN: {
            mUnk4C->MeltTask();
            mUnk4C->SetTimerStep(1.0f);
            if (mUnk4C->GetTimer() >= 5.0f) {
                mUnk5C->MeltTask();
            }
            if (mUnk5C->GetTimer() >= 70.0f) {
                mUnk5C->SetTimer(70.0f);
                mUnk5C->SetTimerStep(0.0f);
            }
            int isEnd = 0;
            if (mUnk5C->GetTimer() >= 70.0f) {
                mUnk60->MeltTask();
                if (mUnk60->GetTimer() >= 5.0f) {
                    isEnd = 1;
                }
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                isEnd = 1;
            }
            if (isEnd) {
                mUnk64.SetPosition(mUnk3E8->mPos);
                mUnk64.SetTarget(mUnk3E8->mTgt);
                mUnk64.SetAngleOfView(mUnk3E8->mAng);
                fn_80533BE0(STATE_MENU);
            }
            break;
        }
        case STATE_MENU_OUT:
            mUnk5C->MeltTask();
            mUnk60->MeltTask();
            if (mUnk60->GetTimer() <= 0.0f) {
                mUnk60->SetTimerStep(0.0f);
            }
            if (mUnk5C->GetTimer() <= 0.0f) {
                mUnk5C->SetTimer(0.0f);
                mUnk5C->SetTimerStep(0.0f);
            }
            if (mUnk5C->GetTimer() <= 20.0f) {
                mUnk4C->MeltTask();
                mUnk4C->SetTimerStep(-2.0f);
            }
            if (mUnk4C->GetTimer() <= 0.0f) {
                fn_80533BE0(STATE_READY);
            } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                mUnk64.SetPosition(mUnk3E8->mPos);
                mUnk64.SetTarget(mUnk3E8->mTgt);
                mUnk64.SetAngleOfView(mUnk3E8->mAng);
                fn_80533BE0(STATE_READY);
            }
            break;
        case STATE_MENU: {
            mUnk5C->MeltTask();
            mUnk60->MeltTask();
            if (mUnk5C->GetTimer() <= 70.0f) {
                mUnk5C->SetTimer(70.0f);
                mUnk5C->SetTimerStep(0.0f);
            }
            int num = mUnk2C4 != 0 ? 1 : 3;
            const int* menu = mUnk2C4 != 0 ? sMenuNewGame : sMenu;
            if (mUnk2C4 == 0 && Config::instance_->mUnk194 != 0 && Config::instance_->mUnk198 == 0) {
                num = 2;
                menu = sMenuNoMultiPlay;
            }
            if (!fn_80533A2C(num, 1)) {
                if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                    switch (menu[mUnk2BC]) {
                        case 0:
                            mUnk2B4 = 1;
                            break;
                        case 1:
                            mUnk2B4 = 0;
                            break;
                        case 2:
                            mUnk2B4 = 2;
                            break;
                    }
                    fn_80533BE0(STATE_DECIDED);
                    atn::SE::Play(sSoundNames[SOUND_DECIDE], 1.0f, 0, -1);
                } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                    fn_80533BE0(STATE_MENU_OUT);
                    atn::SE::Play(sSoundNames[SOUND_CANCEL], 1.0f, 0, -1);
                }
            } else {
                mUnk2BC = mUnk2B8;
            }
            break;
        }
        case STATE_DECIDED:
            mUnk5C->MeltTask();
            mUnk60->MeltTask();
            if (mUnk5C->IsFinished() && mUnk60->IsFinished()) {
                switch (mUnk2B4) {
                    case 0: {
                        char name[0x100];
                        int size;
                        fn_803B854C(name, &size);
                        int isFile = 1;
                        if (atn::NandManager::instance_ != 0) {
                            int error;
                            isFile = fn_800A45D0(atn::NandManager::instance_, name, &error, 1, 0);
                        }
                        if (mUnk2C4 != 0 && !isFile) {
                            fn_80533BE0(STATE_CREATE);
                        } else {
                            fn_80533BE0(STATE_END);
                        }
                        break;
                    }
                    case 1:
                        fn_80533BE0(STATE_LOAD);
                        break;
                    case 2:
                        fn_80533BE0(STATE_LOAD);
                        break;
                }
            }
            break;
        case STATE_LANGUAGE:
            if (!fn_80533A2C(2, 0)) {
                if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                    atn::fn_8006BA74(sVoiceLanguages[mUnk2B8].mLang);
                    fn_80533BE0(STATE_END);
                    atn::SE::Play(sSoundNames[SOUND_DECIDE], 1.0f, 0, -1);
                } else if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                    fn_80533BE0(STATE_MENU);
                    atn::SE::Play(sSoundNames[SOUND_CANCEL], 1.0f, 0, -1);
                }
            }
            break;
        case STATE_LOAD:
            if (lbl_8087F06C != 0) {
                if (lbl_8087F06C->mUnk13C == 7) {
                    lbl_8087F06C->DeleteTask();
                    fn_80533BE0(STATE_MENU);
                } else if (lbl_8087F06C->mUnk13C == 8) {
                    lbl_8087F06C->DeleteTask();
                    mUnk6E8 = GameSaveBackground::SetTask(this);
                    GameSaveBanner::SetTask(this, mUnk6E8);
                    fn_80533BE0(STATE_WAIT_BANNER);
                }
            }
            break;
        case STATE_CREATE:
            if (atn::NandManager::instance_ != 0) {
                if (mUnk6E8 == 0) {
                    mUnk6E8 = GameSaveBackground::SetTask(this);
                }
                if (lbl_8087F470 == 0) {
                    GameSaveBanner::SetTask(this, mUnk6E8);
                }
                fn_80533BE0(STATE_CHECK_SPACE);
            } else {
                fn_80533BE0(STATE_END);
            }
            break;
        case STATE_CHECK_SPACE:
            if (IsChildTaskAllQueried()) {
                char name[0x100];
                int size;
                fn_803B854C(name, &size);
                size += fn_803B97C8(lbl_8087F470);
                if (atn::NandManager::instance_ != 0) {
                    atn::NandManager::instance_->mLastError = 0;
                    int error;
                    fn_800A4AD4(atn::NandManager::instance_, size, 2, &error);
                }
                fn_80533BE0(STATE_WAIT_SPACE);
            }
            break;
        case STATE_WAIT_SPACE: {
            int error;
            if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsProcessing(error)) {
                break;
            }
            if (atn::NandManager::instance_ != 0) {
                if (error == 0) {
                    fn_80533BE0(STATE_CREATE_FILE);
                } else {
                    if (lbl_8087F420 != 0) {
                        fn_80364E7C(lbl_8087F420, error + 7);
                    }
                    fn_80533BE0(STATE_SAVE_ERROR);
                }
            }
            break;
        }
        case STATE_CREATE_FILE: {
            int error;
            if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsProcessing(error)) {
                break;
            }
            if (atn::NandManager::instance_ != 0) {
                if (error == 0) {
                    char name[0x100];
                    int size;
                    fn_803B854C(name, &size);
                    if (!fn_800A45D0(atn::NandManager::instance_, name, &error, 1, 0)) {
                        fn_800A4794(atn::NandManager::instance_, name, size, &error);
                    }
                    fn_80533BE0(STATE_WAIT_FILE);
                    if (lbl_8087F9A0 != 0) {
                        lbl_8087F9A0->mUnk24 = 1;
                    }
                } else {
                    if (lbl_8087F420 != 0) {
                        fn_80364E7C(lbl_8087F420, error + 7);
                    }
                    fn_80533BE0(STATE_SAVE_ERROR);
                }
            } else {
                fn_80533BE0(STATE_WAIT_FILE);
            }
            break;
        }
        case STATE_WAIT_FILE: {
            int error;
            if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsProcessing(error)) {
                break;
            }
            if (atn::NandManager::instance_ != 0) {
                if (error == 0) {
                    if (Config::instance_->mUnk198 == 0) {
                        if (lbl_8087F470 != 0 && lbl_8087F470->IsQueriedTask()) {
                            if (lbl_8087F470 != 0) {
                                fn_803B9638(lbl_8087F470);
                            }
                            fn_80533BE0(STATE_WAIT_SAVE);
                        } else {
                            if (mUnk6E8 == 0) {
                                mUnk6E8 = GameSaveBackground::SetTask(this);
                            }
                            if (lbl_8087F470 == 0) {
                                GameSaveBanner::SetTask(this, mUnk6E8);
                            }
                            fn_80533BE0(STATE_WAIT_BANNER);
                        }
                    } else {
                        fn_80533BE0(STATE_END);
                    }
                } else {
                    if (lbl_8087F420 != 0) {
                        fn_80364E7C(lbl_8087F420, error + 7);
                    }
                    fn_80533BE0(STATE_SAVE_ERROR);
                }
            } else {
                fn_80533BE0(STATE_END);
            }
            break;
        }
        case STATE_WAIT_BANNER:
            if (lbl_8087F470 == 0 || lbl_8087F470->IsQueriedTask()) {
                GameSaveBanner* banner = lbl_8087F470;
                if (banner != 0) {
                    fn_803B9638(banner);
                }
                fn_80533BE0(STATE_WAIT_SAVE);
            }
            break;
        case STATE_WAIT_SAVE: {
            int error;
            if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsProcessing(error)) {
                break;
            }
            if (lbl_8087F470 != 0) {
                lbl_8087F470->DeleteTask();
            }
            if (atn::NandManager::instance_ != 0) {
                if (error == 0) {
                    if (lbl_8087F9A0 != 0) {
                        lbl_8087F9A0->mUnk24 = 0;
                    }
                    fn_80533BE0(STATE_END);
                } else {
                    if (lbl_8087F420 != 0) {
                        fn_80364E7C(lbl_8087F420, error + 7);
                    }
                    fn_80533BE0(STATE_SAVE_ERROR);
                }
            } else {
                fn_80533BE0(STATE_END);
            }
            break;
        }
        case STATE_SAVE_ERROR:
            if (lbl_8087F9A0 != 0 && lbl_8087F9A0->mUnk24 != 0) {
                lbl_8087F9A0->mUnk24 = 0;
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) ||
                atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                if (lbl_8087F420 != 0) {
                    fn_80365320(lbl_8087F420);
                    fn_80364E7C(lbl_8087F420, 30);
                    atn::SE::Play(sSoundNames[SOUND_DECIDE], 1.0f, 0, -1);
                }
                fn_80533BE0(STATE_SAVE_ERROR_MENU);
            }
            break;
        case STATE_SAVE_ERROR_MENU:
            if (lbl_8087F420 != 0) {
                fn_8036503C(lbl_8087F420);
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) ||
                atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
                if (lbl_8087F420 != 0) {
                    fn_80365320(lbl_8087F420);
                }
                if (lbl_8087F420->mUnk40 == 0) {
                    fn_805715C8(lbl_8087F9A0, 0);
                    if (atn::SoundManager::instance_ != 0) {
                        fn_800CF45C(atn::SoundManager::instance_, 25, 0);
                    }
                    atn::SE::Play(sSoundNames[SOUND_DECIDE], 1.0f, 0, -1);
                } else {
                    fn_80533BE0(STATE_MENU);
                    atn::SE::Play(sSoundNames[SOUND_CANCEL], 1.0f, 0, -1);
                }
            }
            break;
        case STATE_END:
            if (lbl_8087F9A0 != 0 && lbl_8087F9A0->mUnk24 != 0) {
                lbl_8087F9A0->mUnk24 = 0;
            }
            if (mUnk2C8->mTime >= 60 && !mUnk27C.mUnk08.fn_800CB538()) {
                mUnk268.mUnk08.Release();
                mUnk27C.mUnk08.Release();
                DeleteTask();
                switch (mUnk2B4) {
                    case 0: {
                        GameTask::StageSelectData data;
                        data.mEnable = 1;
                        data.mOption = GameTask::Option(2, 4, 1, 101000, -1, 1);
                        data.mOption.mUnk18 = 1;
                        GameTask::stageSelectData_ = data;
                        SequenceRegister::GetInstance()->SetNext("Game");
                        break;
                    }
                    case 1:
                        SequenceRegister::GetInstance()->SetNext("Game");
                        break;
                    case 2:
                        SequenceRegister::GetInstance()->SetNext("Multiplayer");
                        break;
                }
            }
            break;
    }

    mUnk54->FreezeTask();
    mUnk58->FreezeTask();
    SetButtonUv();
    if (isPush) {
        if (mUnk54->IsFinished()) {
            mUnk58->MeltTask();
        } else {
            mUnk54->MeltTask();
        }
    } else {
        mUnk54->SetTimer(0.0f);
        mUnk58->SetTimer(0.0f);
    }

    if (mFreeCamera != 0) {
        mUnk64.SetAngleOfView(mCameraAngle);
        fn_8004BF64(&mUnk64, 2.0f, 3.0f);
        mCameraPos = mUnk64.GetPosition();
        mCameraTarget = mUnk64.GetTarget();
    } else {
        atn::Vector3 lastPosition = mUnk64.GetPosition();
        atn::Vector3 position = mUnk64.GetPosition();
        atn::Vector3 target = mUnk64.GetTarget();
        position = atn::Lerp(position, mUnk3E8->mPos, mUnk3E8->mLerpRate);
        target = atn::Lerp(target, mUnk3E8->mTgt, mUnk3E8->mLerpRate);
        float angle = atn::Lerp(mUnk64.GetAngleOfView(), mUnk3E8->mAng, mUnk3E8->mLerpRate);
        mUnk64.SetPosition(position);
        mUnk64.SetTarget(target);
        mUnk64.SetAngleOfView(angle);
        // The effect is only on while the camera moves.
        atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->mMotionBlur;
        if ((lastPosition - position).GetSquareLength() < 0.01f && mState != STATE_LOAD && mState != STATE_END) {
            blur.mUnk00 = 0;
        } else {
            blur.mUnk00 = 1;
        }
        atn::RenderConfig::instance_->SetMotionBlur(blur);
    }
    mUnk64.CalcMatrix();
    atn::RenderManager::GetInstance()->SetCamera(mUnk64);
}

void NewTitleTask::SetButtonUv() {
    mUnk54->fn_801F48C8("btnUv", Config::instance_->mUnk48C.fn_80124C6C(0));
    mUnk54->fn_801F48C8("btnUvMask", Config::instance_->mUnk48C.fn_80124C6C(0));
    mUnk58->fn_801F48C8("btnUv", Config::instance_->mUnk48C.fn_80124C6C(0));
    mUnk58->fn_801F48C8("btnUvMask", Config::instance_->mUnk48C.fn_80124C6C(0));
}

void NewTitleTask::Draw() {
    atn::DrawHelper* helper = atn::DrawHelper::instance_;
    if (helper != 0) {
        if (mUnkBB0 != 0 && mState == STATE_LOGO) {
            atn::DrawHelper::instance_->DrawFont(439.0f, 60.0f, -1000.0f, 16.0f, 16.0f, Config::instance_->mUnk1F4.c_str(),
                                                 0xFF000000, true, 1, 0.0f, false);
            atn::DrawHelper::instance_->DrawFont(440.0f, 59.0f, -1000.0f, 16.0f, 16.0f, Config::instance_->mUnk1F4.c_str(),
                                                 0xFF000000, true, 1, 0.0f, false);
            atn::DrawHelper::instance_->DrawFont(441.0f, 60.0f, -1000.0f, 16.0f, 16.0f, Config::instance_->mUnk1F4.c_str(),
                                                 0xFF000000, true, 1, 0.0f, false);
            atn::DrawHelper::instance_->DrawFont(440.0f, 61.0f, -1000.0f, 16.0f, 16.0f, Config::instance_->mUnk1F4.c_str(),
                                                 0xFF000000, true, 1, 0.0f, false);
            atn::DrawHelper::instance_->DrawFont(440.0f, 60.0f, -1000.0f, 16.0f, 16.0f, Config::instance_->mUnk1F4.c_str(),
                                                 0xFFFFFFFF, true, 1, 0.0f, false);
        }

        if (mUnk434 != 0) {
            atn::RenderConfig::Unk374 effect = atn::RenderConfig::instance_->mUnk374;
            effect.mEnabled = mUnk434->mEnabled;
            effect.mZoom = atn::Lerp(effect.mZoom, mUnk434->mZoom, 0.15f);
            effect.mColor = mUnk434->mColor;
            atn::RenderConfig::instance_->SetUnk374(effect);
        }

        if (mUnk2DC != 0 && mUnk258->IsAreaBlendEnd()) {
            mUnk2E0++;
            if ((int)mUnk2E4.size() <= mUnk2E0) {
                mUnk2E0 = 0;
            }
            mUnk258->fn_804A0F58(mUnk2E4[mUnk2E0].mUnk00, 0.0f, mUnk2E4[mUnk2E0].mUnk04);
        }

        int isWide = atn::GraphicsDevice::instance_->mUnk44;
        mUnk48->GetVars().SetVariableFloat("aspectSD", isWide ? 0.0f : mAspectOfs);
        mUnk4C->GetVars().SetVariableFloat("aspectSD", isWide ? 0.0f : mAspectOfs);
        mUnk50->GetVars().SetVariableFloat("aspectSD", 0.0f);

        float size = 18.0f;
        float space = 3.0f;
        float z = -20.0f;
        int state = mState;
        if (state == STATE_END) {
            state = mUnk2B0;
        }
        if (state == STATE_LANGUAGE) {
            float height = 3.0f * (size + space);
            const wchar_t* title = L"Voice Select";
            float width = atn::Font::instance_->GetFontSizeUnicode(size, title, true, 1, 0.0f);
            helper->DrawFontU(atn::GraphicsDevice::instance_->mWidth * 0.5f - width * 0.5f,
                              (atn::GraphicsDevice::instance_->mHeight - height) * 0.5f, z, size, size, title,
                              0x96FFFA96, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            for (int i = 0; i < 2; i++) {
                wchar_t text[0x100];
                atn::Font::instance_->ConvertUnicode(text, sVoiceLanguages[i].mName, 0x100);
                float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 1, 0.0f);
                float x = atn::GraphicsDevice::instance_->mWidth * 0.5f - width * 0.5f;
                float y = (i + 1) * (size + space) + (atn::GraphicsDevice::instance_->mHeight - height) * 0.5f;
                helper->DrawFontU(x, y, z, size, size, text, 0x96FFFA96, true, 1, 0.0f, false, 0, 0.0f, 0.0f,
                                  0xFF000000);
                if (i == mUnk2B8) {
                    fn_8006144C(helper, 0x96FFFA96, x, y + size, x + width, y + size, z);
                }
            }
        }

        int isMultiPlay = 1;
        const int* menu = mUnk2C4 != 0 ? sMenuNewGame : sMenu;
        if (mUnk2C4 == 0 && Config::instance_->mUnk194 != 0 && Config::instance_->mUnk198 == 0) {
            isMultiPlay = 0;
            menu = sMenuNoMultiPlay;
        }
        int item = menu[mUnk2BC];
        char name[0x40];
        sprintf(name, "cursorPoint%02d", item);
        atn::D2ARect rect;
        atn::D2AOutTransform transform;
        atn::Color color;
        atn::D2AParam param;
        mUnk5C->GetPlacement(name, &rect, &color, &param, &transform);
        mUnk60->fn_801F4728("base_pos", rect);
        mUnk60->SetVColor("col0001", color.ToArgb());
        for (int i = 0; i < 3; i++) {
            sprintf(name, "select%02d", i);
            mUnk5C->GetVars().SetVariableFloat(name, i == item ? 1.0f : 0.0f);
        }
        mUnk5C->GetVars().SetVariableFloat("isNewGame", mUnk2C4 != 0 ? 1.0f : 0.0f);
        mUnk5C->GetVars().SetVariableFloat("isMultiPlay", isMultiPlay ? 1.0f : 0.0f);
    }
}

void NewTitleTask::fn_80536CAC() {
    mUnk2D0.clear();
    atn::Csv csv;
    csv.SetData(mUnk438.GetBuffer(), mUnk438.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "StartPos") == 0) {
            mUnk440.mPos.x = atn::atof(csv.GetNextCell());
            mUnk440.mPos.y = atn::atof(csv.GetNextCell());
            mUnk440.mPos.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "StartTgt") == 0) {
            mUnk440.mTgt.x = atn::atof(csv.GetNextCell());
            mUnk440.mTgt.y = atn::atof(csv.GetNextCell());
            mUnk440.mTgt.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "StartAng") == 0) {
            mUnk440.mAng = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
        } else if (strcmp(cell, "StartLerpRate") == 0) {
            mUnk440.mLerpRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "EndPos") == 0) {
            mUnk460.mPos.x = atn::atof(csv.GetNextCell());
            mUnk460.mPos.y = atn::atof(csv.GetNextCell());
            mUnk460.mPos.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "EndTgt") == 0) {
            mUnk460.mTgt.x = atn::atof(csv.GetNextCell());
            mUnk460.mTgt.y = atn::atof(csv.GetNextCell());
            mUnk460.mTgt.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "EndAng") == 0) {
            mUnk460.mAng = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
        } else if (strcmp(cell, "EndLerpRate") == 0) {
            mUnk460.mLerpRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "LoadPos") == 0) {
            mUnk480.mPos.x = atn::atof(csv.GetNextCell());
            mUnk480.mPos.y = atn::atof(csv.GetNextCell());
            mUnk480.mPos.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "LoadTgt") == 0) {
            mUnk480.mTgt.x = atn::atof(csv.GetNextCell());
            mUnk480.mTgt.y = atn::atof(csv.GetNextCell());
            mUnk480.mTgt.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "LoadAng") == 0) {
            mUnk480.mAng = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
        } else if (strcmp(cell, "OptLerpRate") == 0) {
            mUnk480.mLerpRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "Map") == 0) {
            sprintf(mUnk4A0, "data/map/%s", strtok(csv.GetNextCell(), "\n"));
        } else if (strcmp(cell, "BGM") == 0) {
            const char* name = csv.GetNextCell();
            if (Config::instance_->mUnk15C != 0) {
                name = "BGM_EXTR004_WHAM";
            }
            mUnk27C.Load(name, 0);
        } else if (strcmp(cell, "UI") == 0) {
            const char* name = strtok(csv.GetNextCell(), "\n");
            if (Config::instance_->mUnk15C != 0) {
                name = "title_logo_ch.d2a";
            }
            sprintf(mUnk5A0, "/data/d2anime/%s", name);
        } else if (strcmp(cell, "DamageEff") == 0) {
            mUnk410.mEnabled = strcmp(csv.GetNextCell(), "TRUE") == 0;
            mUnk410.mZoom = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "Gimmick") == 0) {
            const char* name = csv.GetNextCell();
            if (strncmp(name, "gm", 2) == 0) {
                Unk2D0 change;
                change.mUnk00 = atn::atoi(name + 2) * 1000 + atn::atoi(name + 6);
                change.mUnk04 = atn::atoi(name + 10);
                change.mUnk08 = atn::atoi(csv.GetNextCell());
                change.mUnk0C = atn::atoi(csv.GetNextCell());
                mUnk2D0.push_back(change);
            }
        } else if (strcmp(cell, "MapArea") == 0) {
            Unk2E4 area;
            area.mUnk00 = atn::atoi(csv.GetNextCell());
            area.mUnk04 = atn::atof(csv.GetNextCell());
            mUnk2E4.push_back(area);
        }
    } while (csv.NextLine());
    mUnk438.Release();
}
