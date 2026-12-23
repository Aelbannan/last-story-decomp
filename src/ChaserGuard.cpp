#include "ChaserGuard.h"

#include "TownTask.h"

extern "C" void fn_804AAFCC(MiniMapTask* miniMap, ChaserGuard* guard);

ChaserGuard::~ChaserGuard() {
    if (lbl_8087FA20 != 0) {
        fn_804AAFCC(lbl_8087FA20->mMiniMap, this);
    }
}
