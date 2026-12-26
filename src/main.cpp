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
#include "SequenceRegister.h"
#include "SetConfig.h"
#include "Unk8087F534.h"
#include "atn/AudioDevice.h"
#include "atn/ColliBase.h"
#include "atn/D2A_Manager.h"
#include "atn/DrawHelper.h"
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

// Allocates the memory for the effects (0x80234A8C), its class is unknown.
extern "C" void fn_80239794(int, int, int, int);

extern HomeButtonMenu* lbl_8087F4E8;

// The original names are unknown.
atn::Task* lbl_8087F530;      // parent of the tasks that always exist
Unk8087F534* lbl_8087F534;

void fn_8047A4C8();

// The renderer calls the two before and after it draws the layers of a frame.
static void fn_80479998(void*) {
    lbl_8087F534->mUnk30.Start();
}

static void fn_804799CC(void*) {
    lbl_8087F534->mUnk30.End();
}

int main() {
    fn_8047A4C8();
    int state = 0;
    while (true) {
        atn::RenderManager::instance_->fn_80479EA0(fn_80479998, 0);
        atn::RenderManager::instance_->fn_8047A158(fn_804799CC, 0);

        lbl_8087F534->fn_805A6BD8();
        lbl_8087F534->mUnk00.Start();
        if (Event::Manager::s_Instance != 0) {
            Event::Manager::s_Instance->mUnk1EB4 = lbl_8087F534->fn_805A6D14();
        }

        atn::Pad::instance_->fn_800A5554();
        atn::RenderManager::instance_->fn_800BDBC8();

        lbl_8087F534->mUnk18.Start();
        if (!lbl_8087F4E8->IsOpen()) {
            lbl_8087F530->fn_800D2494();
            lbl_8087EE98->fn_8004D124();
        }
        lbl_8087F534->mUnk18.End();

        lbl_8087F530->fn_800D2D7C();
        lbl_8087F530->fn_800D2AD8();
        lbl_8087F4E8->fn_8044073C();
        if (Config::instance_->mDrawCollision) {
            lbl_8087EE98->fn_8004D258(1, 0, Config::instance_->mDrawColliAttrColor, -1,
                                      Config::instance_->mDrawBirdViewColli);
        }
        atn::ErrorMessage::instance_->fn_80069E50(Config::instance_->mDrawErrorMessage);
        atn::RenderManager::instance_->fn_800BFAC4();

        lbl_8087F534->mUnk48.Start();
        atn::AudioDevice::instance_->fn_80047DCC();
        atn::SoundManager::instance_->fn_800CE6E0();
        atn::SoundManager::instance_->fn_800CECF0();
        lbl_8087F534->mUnk48.End();

        lbl_8087F534->mUnk00.End();
        lbl_8087F534->fn_805A6BDC();

        atn::GraphicsDevice::instance_->fn_80071D60(Config::instance_->mUnk030 == 30);
        ResetShutdown::instance_->fn_80570CFC();
        lbl_8087EE94->CallAll();

        if (state == 2) {
            state = 0;
        }
    }
}

// Starts the libraries and creates everything that exists during the whole game.
void fn_8047A4C8() {
    OSInit();
    OSInitFastCast();
    OSInitMutex(&atn::MemoryManager::Instance()->mMutex);
    DVDInit();
    VIInit();
    NWC24SuspendScheduler();
    ResetShutdown::fn_80570C54();

    u8 language = SCGetLanguage();
    if (language >= SC_LANG_NL) {
        language = SC_LANG_EN;
    }
    if (language == SC_LANG_JP) {
        language = SC_LANG_EN;
    }
    atn::fn_8006BA54(language);

    atn::GraphicsDevice::fn_80071220();
    atn::GraphicsDevice::instance_->fn_800713D4(640, 448);
    OSReport("0\n");
    lbl_8087F530 = new (MEMORY_TAG_1, "", "", 0) atn::Task(0);
    atn::Mindows::Create(lbl_8087F530);
    atn::RenderConfig::Create();
    ErrorManager::fn_80363CE4();
    ErrorManager::instance_->SetLoading(1);

    atn::Unk8087EE94::Create();
    lbl_8087EE94->fn_8047AEBC(boost::bind(&ResetShutdown::fn_80570CFC, ResetShutdown::instance_));
    lbl_8087EE94->fn_8047AEBC(boost::bind(&ErrorManager::fn_80363DBC, ErrorManager::instance_));
    lbl_8087EE94->fn_8047AEBC(boost::bind(&ErrorManager::fn_803646C4, ErrorManager::instance_));

    OSReport("0.1\n");
    Config::fn_80185AD4();
    SetConfig::fn_8057E8C8();
    Config::instance_->fn_80187C44("/config.ini");
    Config::instance_->fn_80186520();
    OSReport("0.2\n");
    SetConfig::instance_->fn_8057EAF4();
    SequenceRegister::Create(lbl_8087F530);
    lbl_8087F534 = new (MEMORY_TAG_1, "", "", 0) Unk8087F534;
    atn::ErrorMessage::fn_800696C8();
    atn::Loader::SetTask(lbl_8087F530);
    OSReport("1\n");
    atn::Loader::sInstance->mUnk3ED8 = Config::instance_->mUnk5B8;
    OSReport("2\n");
    atn::Loader::sInstance->LoadFileSystem();
    OSReport("3\n");
    atn::Loader::sInstance->fn_8046F2C4();
    ErrorManager::instance_->mUnk1C = 0;
    OSReport("4\n");
    atn::MotionSetRefHolder bootPack;
    bootPack.fn_8047043C("/preload/boot.pk", 0, 0);
    OSReport("5\n");
    atn::RenderManager::fn_800BC798();
    OSReport("6\n");
    atn::PostFxManager::fn_800A8FF0(lbl_8087F530);
    OSReport("7\n");
    atn::RenderManager::instance_->fn_800BD9C0(0x40000, "");
    atn::DrawHelper::fn_8005DD60();
    atn::DrawHelper::instance_->fn_8005DED8(0x40000, "font");
    fn_80239794(0x480, 0x200, 0x100, -1);
    atn::ColliList::fn_8004C9B4();

    atn::Pad::fn_800A5508();
    if (atn::WiiPad::instance_ != 0) {
        atn::WiiPad::instance_->mUnk40D0[1] = 0;
        atn::WiiPad::instance_->mUnk40D0[2] = 0;
        atn::WiiPad::instance_->mUnk40D0[3] = 0;
    }

    atn::AudioDevice::Create();
    atn::SoundManager::Create();
    atn::SoundManager::instance_->fn_800D0684(2, 0.6f);
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(1));
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(2));
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(3));
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(4));
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(5));
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(6));
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(7));
    atn::SoundManager::instance_->fn_800CFDF0(atn::SoundParam(8));
    atn::SoundManager::instance_->fn_800CFFB8(atn::SoundParam(1));
    atn::SoundManager::instance_->fn_800CFFB8(atn::SoundParam(2));

    atn::D2A_Manager::SetTask(lbl_8087F530);
    atn::NandManager::SetTask(lbl_8087F530);
    HomeButtonMenu::fn_804405F8(lbl_8087F530);
    fn_80207F80();
    bootPack.fn_80470528();
    ErrorManager::instance_->SetLoading(0);
}
