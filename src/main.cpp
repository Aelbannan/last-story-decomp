#include <boost/bind.hpp>

#include <revolution/DVD.h>
#include <revolution/NWC24.h>
#include <revolution/OS.h>
#include <revolution/SC.h>
#include <revolution/VI.h>

#include "Config.h"
#include "ErrorManager.h"
#include "Event/Manager.h"
#include "HomeButtonMenu.h"
#include "MemoryTag.h"
#include "ResetShutdown.h"
#include "Sequence.h"
#include "SetConfig.h"
#include "SystemProfiler.h"
#include "atn/AudioDevice.h"
#include "atn/ColliBase.h"
#include "atn/D2A_Manager.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/ErrorMessage.h"
#include "atn/File.h"
#include "atn/GraphicsDevice.h"
#include "atn/Loader.h"
#include "atn/MemoryManager.h"
#include "atn/Mindows.h"
#include "atn/MotionSetRefHolder.h"
#include "atn/NandManager.h"
#include "atn/Pad.h"
#include "atn/PostFxManager.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SoundManager.h"
#include "atn/Task.h"
#include "atn/WaitCallback.h"
#include "atn/WiiPad.h"
#include "db/Database.h"
#include "main.h"

// The original names are unknown.
atn::Task* lbl_8087F530;      // parent of the tasks that always exist
SystemProfiler* lbl_8087F534;

void InitSystem();  // 0x8047A4C8, name descriptive

// The renderer calls the two before and after it draws the layers of a frame.
static void OnFrameStart(void*) {  // 0x80479998, name descriptive
    lbl_8087F534->mUnk30.Start();
}

static void OnFrameEnd(void*) {  // 0x804799CC, name descriptive
    lbl_8087F534->mUnk30.End();
}

int main() {
    InitSystem();
    int state = 0;
    while (true) {
        atn::RenderManager::instance_->fn_80479EA0(OnFrameStart, 0);
        atn::RenderManager::instance_->fn_8047A158(OnFrameEnd, 0);

        lbl_8087F534->fn_805A6BD8();
        lbl_8087F534->mUnk00.Start();
        if (Event::Manager::s_Instance != 0) {
            Event::Manager::s_Instance->mFps = lbl_8087F534->fn_805A6D14();
        }

        atn::Pad::instance_->Update();
        atn::RenderManager::instance_->Render();

        lbl_8087F534->mUnk18.Start();
        if (!HomeButtonMenu::instance_->IsOpen()) {
            lbl_8087F530->ExecuteRoot();
            lbl_8087EE98->UpdateActives();
        }
        lbl_8087F534->mUnk18.End();

        lbl_8087F530->DestroyDeletedRoot();
        lbl_8087F530->DrawRoot();
        HomeButtonMenu::instance_->fn_8044073C();
        if (Config::instance_->mDrawCollision) {
            lbl_8087EE98->DrawObjects(1, 0, Config::instance_->mDrawColliAttrColor, -1,
                                      Config::instance_->mDrawBirdViewColli);
        }
        atn::ErrorMessage::instance_->fn_80069E50(Config::instance_->mDrawErrorMessage);
        atn::RenderManager::instance_->fn_800BFAC4();

        lbl_8087F534->mUnk48.Start();
        atn::AudioDevice::instance_->Update();
        atn::SoundManager::instance_->Update();
        atn::SoundManager::instance_->DrawDebug();
        lbl_8087F534->mUnk48.End();

        lbl_8087F534->mUnk00.End();
        lbl_8087F534->fn_805A6BDC();

        atn::GraphicsDevice::instance_->fn_80071D60(Config::instance_->mFrameRate == 30);
        ResetShutdown::instance_->Update();
        lbl_8087EE94->CallAll();

        if (state == 2) {
            state = 0;
        }
    }
}

// Starts the libraries and creates everything that exists during the whole game.
void InitSystem() {
    OSInit();
    OSInitFastCast();
    OSInitMutex(&atn::MemoryManager::Instance()->mMutex);
    DVDInit();
    VIInit();
    NWC24SuspendScheduler();
    ResetShutdown::CreateInstance();

    u8 language = SCGetLanguage();
    if (language >= SC_LANG_NL) {
        language = SC_LANG_EN;
    }
    if (language == SC_LANG_JP) {
        language = SC_LANG_EN;
    }
    atn::SetLanguage(language);

    atn::GraphicsDevice::CreateInstance();
    atn::GraphicsDevice::instance_->Create(640, 448);
    OSReport("0\n");
    lbl_8087F530 = new (MEMORY_TAG_1, "", "", 0) atn::Task(0);
    atn::Mindows::Create(lbl_8087F530);
    atn::RenderConfig::Create();
    ErrorManager::CreateInstance();
    ErrorManager::instance_->SetLoading(1);

    atn::WaitCallback::Create();
    lbl_8087EE94->fn_8047AEBC(boost::bind(&ResetShutdown::Update, ResetShutdown::instance_));
    lbl_8087EE94->fn_8047AEBC(boost::bind(&ErrorManager::Update, ErrorManager::instance_));
    lbl_8087EE94->fn_8047AEBC(boost::bind(&ErrorManager::Draw, ErrorManager::instance_));

    OSReport("0.1\n");
    Config::CreateInstance();
    SetConfig::fn_8057E8C8();
    Config::instance_->fn_80187C44("/config.ini");
    Config::instance_->InitMindows();
    OSReport("0.2\n");
    SetConfig::instance_->fn_8057EAF4();
    Sequence::Create(lbl_8087F530);
    lbl_8087F534 = new (MEMORY_TAG_1, "", "", 0) SystemProfiler;
    atn::ErrorMessage::fn_800696C8();
    atn::Loader::SetTask(lbl_8087F530);
    OSReport("1\n");
    atn::Loader::sInstance->mDiscFirst = Config::instance_->mLoadDiscFiles;
    OSReport("2\n");
    atn::Loader::sInstance->LoadFileSystem();
    OSReport("3\n");
    atn::Loader::sInstance->LoadPreloadPacks();
    ErrorManager::instance_->mUnk1C = 0;
    OSReport("4\n");
    atn::MotionSetRefHolder bootPack;
    bootPack.fn_8047043C("/preload/boot.pk", 0, 0);
    OSReport("5\n");
    atn::RenderManager::CreateInstance();
    OSReport("6\n");
    atn::PostFxManager::CreateInstance(lbl_8087F530);
    OSReport("7\n");
    atn::RenderManager::instance_->Create(0x40000, "");
    atn::DrawHelper::CreateInstance();
    atn::DrawHelper::instance_->Create(0x40000, "font");
    atn::EffectManager::CreateDrawLists(0x480, 0x200, 0x100, -1);
    atn::ColliList::CreateInstance();

    atn::Pad::CreateInstance();
    if (atn::WiiPad::instance_ != 0) {
        atn::WiiPad::instance_->mUnk40D0[1] = 0;
        atn::WiiPad::instance_->mUnk40D0[2] = 0;
        atn::WiiPad::instance_->mUnk40D0[3] = 0;
    }

    atn::AudioDevice::Create();
    atn::SoundManager::Create();
    atn::SoundManager::instance_->SetPlayerFxSend(2, 0.6f);
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(1));
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(2));
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(3));
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(4));
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(5));
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(6));
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(7));
    atn::SoundManager::instance_->SetCategoryParam(atn::SoundParam(8));
    atn::SoundManager::instance_->SetScopeParam(atn::SoundParam(1));
    atn::SoundManager::instance_->SetScopeParam(atn::SoundParam(2));

    atn::D2A_Manager::SetTask(lbl_8087F530);
    atn::NandManager::SetTask(lbl_8087F530);
    HomeButtonMenu::fn_804405F8(lbl_8087F530);
    db::Create();
    bootPack.Release();
    ErrorManager::instance_->SetLoading(0);
}
