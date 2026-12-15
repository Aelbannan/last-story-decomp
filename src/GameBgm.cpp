#include "GameBgm.h"

extern "C" int CheckCommonTask__13GimmickCommonFv(GameBgm* bgm);
extern "C" void fn_8004B1EC(GameBgmMember* obj, int flag);
extern "C" void fn_800CB480(GameBgmSub* obj);
extern "C" void fn_8004ADF4(GameBgmMember* obj, int flag);
extern "C" void __destroy_arr(GameBgmMember* obj, void (*dtor)(GameBgmMember*, int), int size, int count);
extern "C" int lbl_8087F448;

bool GameBgm::Query() {
    if (CheckCommonTask__13GimmickCommonFv(this) != 0) {
        mField48 = 7;
        return true;
    }
    return false;
}

GameBgm::~GameBgm() {
    for (int i = 0; i < 2; i++) {
        fn_8004B1EC(&mMembers[i], 0);
        fn_800CB480(&mMembers[i].mSub);
    }
    lbl_8087F448 = 0;
    __destroy_arr(&mMembers[0], fn_8004ADF4, 0x14, 2);
}
