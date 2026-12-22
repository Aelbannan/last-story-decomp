#include "HomeButtonMenu.h"
#include "atn/EffectManager.h"

struct HomeButtonMenuScriptObject {
    char mPad00[0x174];
    int mField174;
};

struct HomeButtonMenuHandle {
    char mPad00[4];
};

struct HomeButtonMenuGlobal {
    char mPad00[0x40E0];
    int mField40E0;
};

extern "C" void fn_804410C0(HomeButtonMenuSub*, HomeButtonMenuField*, HomeButtonMenuField*);
extern "C" void fn_804413D4(HomeButtonMenu*);
extern "C" void fn_80440994(HomeButtonMenu*);
extern "C" int fn_800A555C(HomeButtonMenuHandle*, int, int);
extern "C" HomeButtonMenuScriptObject* lbl_8087EF68;
extern "C" HomeButtonMenuHandle* lbl_8087EF70;
extern "C" int fn_800A4228(HomeButtonMenuScriptObject*, unsigned int*);
extern "C" void fn_800CF7DC(HomeButtonMenuHandle*, int, int, int);
extern "C" HomeButtonMenuHandle* lbl_8087EFE8;
extern "C" void fn_8004A2CC(HomeButtonMenuHandle*, int, int, int);
extern "C" HomeButtonMenuHandle* instance___Q23atn11AudioDevice;
extern "C" void fn_80441170(int*);
extern "C" int fn_804411DC(int*);
extern "C" void fn_800DF0F0(HomeButtonMenuGlobal*, int);
extern "C" HomeButtonMenuGlobal* lbl_8087F018;
extern "C" void fn_80658240(int);
extern "C" void fn_80571560(HomeButtonMenuHandle*, int);
extern "C" void fn_805714E0(HomeButtonMenuHandle*, int);
extern "C" HomeButtonMenuHandle* lbl_8087F9A0;
extern "C" void fn_800BDB58(atn::EffectManagerDebugGlobal*, HomeButtonMenu*, float, int);
extern "C" atn::EffectManagerDebugGlobal* lbl_8087EFB4;
extern "C" float lbl_80886A20;

HomeButtonMenu::~HomeButtonMenu() {
    fn_804410C0(&mField04, &mField98, &mField9C);
}

void HomeButtonMenu::Render() {
    fn_804413D4(this);
}

extern "C" void fn_8044073C(HomeButtonMenu* menu) {
    if (menu->mField04.mField80 == 0) {
        if (fn_800A555C(lbl_8087EF70, 0, 0x11) != 0 ||
            fn_800A555C(lbl_8087EF70, 1, 0x11) != 0 ||
            fn_800A555C(lbl_8087EF70, 2, 0x11) != 0 ||
            fn_800A555C(lbl_8087EF70, 3, 0x11) != 0) {
            if (menu->mField04.mField84 != 0) {
                HomeButtonMenuScriptObject* script = lbl_8087EF68;
                unsigned int value;
                int ready = 1;
                if (fn_800A4228(script, &value) == 0 && script->mField174 <= 0) {
                    ready = 0;
                }
                if (ready == 0) {
                    menu->mField04.mField80 = 1;
                    fn_800CF7DC(lbl_8087EFE8, 1, 1, 9);
                    fn_8004A2CC(instance___Q23atn11AudioDevice, 1, 1, 8);
                    fn_80441170(&menu->mField04.mField40);
                    fn_800DF0F0(lbl_8087F018, 1);
                    lbl_8087F018->mField40E0 = 0;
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
                fn_800CF7DC(lbl_8087EFE8, 0, 1, 9);
                fn_8004A2CC(instance___Q23atn11AudioDevice, 0, 1, 0);
                fn_800DF0F0(lbl_8087F018, 0);
                lbl_8087F018->mField40E0 = 1;
                menu->mField04.mField80 = 0;
                break;
            }
        } else {
            fn_800BDB58(lbl_8087EFB4, menu, lbl_80886A20, 0x13);
        }
    }
}
