#include "GameBgm.h"

extern "C" int CheckCommonTask__13GimmickCommonFv(GameBgm* bgm);

bool GameBgm::Query() {
    if (CheckCommonTask__13GimmickCommonFv(this) != 0) {
        mField48 = 7;
        return true;
    }
    return false;
}
