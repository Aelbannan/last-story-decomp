#include "BattleResult.h"

extern "C" {
extern int lbl_8087F040;
}

BattleResult::~BattleResult() {
    lbl_8087F040 = 0;
}
