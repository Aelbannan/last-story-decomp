#include "HomeButtonMenu.h"
#include "atn/EffectManager.h"
#include "atn/IRender.h"
#include "atn/AudioDevice.h"
#include "atn/NandManager.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SoundManager.h"
#include "atn/WiiPad.h"

struct HomeButtonMenuHandle {
    char mPad00[4];
};

extern "C" void fn_804410C0(HomeButtonMenuSub*, HomeButtonMenuField*, HomeButtonMenuField*);
extern "C" void fn_804413D4(HomeButtonMenu*);
extern "C" void fn_80440994(HomeButtonMenu*);
extern "C" int fn_800A4228(atn::NandManager*, unsigned int*);
extern "C" void fn_800CF7DC(atn::SoundManager*, int, int, int);
extern "C" void fn_8004A2CC(atn::AudioDevice*, int, int, int);
extern "C" void fn_80441170(int*);
extern "C" int fn_804411DC(int*);
extern "C" void fn_800DF0F0(atn::WiiPad*, int);
extern "C" void fn_80658240(int);
extern "C" void fn_80571560(HomeButtonMenuHandle*, int);
extern "C" void fn_805714E0(HomeButtonMenuHandle*, int);
extern "C" HomeButtonMenuHandle* lbl_8087F9A0;
extern "C" float lbl_80886A20;

HomeButtonMenu::~HomeButtonMenu() {
    fn_804410C0(&mField04, &mField98, &mField9C);
}

void HomeButtonMenu::Render(atn::RenderManager* render) {
    fn_804413D4(this);
}

extern "C" void fn_8044073C(HomeButtonMenu* menu) {
    if (menu->mField04.mField80 == 0) {
        if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_17) != 0 ||
            atn::Pad::instance_->Press(atn::Pad::PORT_1, atn::Pad::KEY_17) != 0 ||
            atn::Pad::instance_->Press(atn::Pad::PORT_2, atn::Pad::KEY_17) != 0 ||
            atn::Pad::instance_->Press(atn::Pad::PORT_3, atn::Pad::KEY_17) != 0) {
            if (menu->mField04.mField84 != 0) {
                atn::NandManager* script = atn::NandManager::instance_;
                unsigned int value;
                int ready = 1;
                if (fn_800A4228(script, &value) == 0 && script->mUnk174 <= 0) {
                    ready = 0;
                }
                if (ready == 0) {
                    menu->mField04.mField80 = 1;
                    fn_800CF7DC(atn::SoundManager::instance_, 1, 1, 9);
                    fn_8004A2CC(atn::AudioDevice::GetInstance(), 1, 1, 8);
                    fn_80441170(&menu->mField04.mField40);
                    fn_800DF0F0(atn::WiiPad::instance_, 1);
                    atn::WiiPad::instance_->mUnk40E0 = 0;
                    for (int i = 0; i < 4; i++) {
                        fn_80658240(i);
                    }
                    menu->mField04.mField88 = 0;
                    goto renderCheck;
                }
            }
            if (menu->mField04.mField88 == 0 && menu->mField04.mField8C != 0) {
                menu->mField04.mField88 = 1;
                menu->mFieldD0 = 0;
            }
        }
    renderCheck:
        if (menu->mField04.mField88 != 0) {
            fn_80440994(menu);
        }
    } else if (menu->mField04.mField80 == 1) {
        int result = fn_804411DC(&menu->mField04.mField40);
        if (result >= 0) {
            switch (result) {
            case 1:
                fn_80571560(lbl_8087F9A0, 1);
                menu->mField04.mField80 = 2;
                break;
            case 2:
                fn_805714E0(lbl_8087F9A0, 1);
                menu->mField04.mField80 = 2;
                break;
            default:
                fn_800CF7DC(atn::SoundManager::instance_, 0, 1, 9);
                fn_8004A2CC(atn::AudioDevice::GetInstance(), 0, 1, 0);
                fn_800DF0F0(atn::WiiPad::instance_, 0);
                atn::WiiPad::instance_->mUnk40E0 = 1;
                menu->mField04.mField80 = 0;
                break;
            }
        } else {
            atn::RenderManager::instance_->AddRender(menu, 0x13, lbl_80886A20);
        }
    }
}
