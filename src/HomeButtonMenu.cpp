#include "HomeButtonMenu.h"
#include "ResetShutdown.h"
#include "atn/EffectManager.h"
#include "atn/IRender.h"
#include "atn/AudioDevice.h"
#include "atn/NandManager.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SoundManager.h"
#include "atn/WiiPad.h"

extern "C" void fn_804410C0(HomeButtonMenuSub*, HomeButtonMenuField*, HomeButtonMenuField*);
extern "C" void fn_804413D4(HomeButtonMenu*);
extern "C" void fn_80440994(HomeButtonMenu*);
extern "C" void fn_80441170(int*);
extern "C" int fn_804411DC(int*);
extern "C" float lbl_80886A20;

HomeButtonMenu::~HomeButtonMenu() {
    fn_804410C0(&mField04, &mField98, &mField9C);
}

void HomeButtonMenu::Render(atn::RenderManager* render) {
    fn_804413D4(this);
}

void HomeButtonMenu::fn_8044073C() {
    if (mField04.mField80 == 0) {
        if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_17) != 0 ||
            atn::Pad::instance_->Press(atn::Pad::PORT_1, atn::Pad::KEY_17) != 0 ||
            atn::Pad::instance_->Press(atn::Pad::PORT_2, atn::Pad::KEY_17) != 0 ||
            atn::Pad::instance_->Press(atn::Pad::PORT_3, atn::Pad::KEY_17) != 0) {
            if (mField04.mField84 != 0) {
                if (!atn::NandManager::instance_->IsBusy()) {
                    mField04.mField80 = 1;
                    atn::SoundManager::instance_->SetPauseAll(1, 1, 9);
                    atn::AudioDevice::GetInstance()->fn_8004A2CC(1, 1, 8);
                    fn_80441170(&mField04.mField40);
                    atn::WiiPad::instance_->fn_800DF0F0(1);
                    atn::WiiPad::instance_->mUnk40E0[0] = 0;
                    for (int i = 0; i < 4; i++) {
                        KPADEnableDPD(i);
                    }
                    mField04.mField88 = 0;
                    goto renderCheck;
                }
            }
            if (mField04.mField88 == 0 && mField04.mField8C != 0) {
                mField04.mField88 = 1;
                mFieldD0 = 0;
            }
        }
    renderCheck:
        if (mField04.mField88 != 0) {
            fn_80440994(this);
        }
    } else if (mField04.mField80 == 1) {
        int result = fn_804411DC(&mField04.mField40);
        if (result >= 0) {
            switch (result) {
            case 1:
                ResetShutdown::instance_->fn_80571560(1);
                mField04.mField80 = 2;
                break;
            case 2:
                ResetShutdown::instance_->fn_805714E0(1);
                mField04.mField80 = 2;
                break;
            default:
                atn::SoundManager::instance_->SetPauseAll(0, 1, 9);
                atn::AudioDevice::GetInstance()->fn_8004A2CC(0, 1, 0);
                atn::WiiPad::instance_->fn_800DF0F0(0);
                atn::WiiPad::instance_->mUnk40E0[0] = 1;
                mField04.mField80 = 0;
                break;
            }
        } else {
            atn::RenderManager::instance_->AddRender(this, 0x13, lbl_80886A20);
        }
    }
}
