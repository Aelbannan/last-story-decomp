#include "Em303KrakenFootMp.h"

extern "C" void fn_80149A30(CharaTask* chara);

void Em303KrakenFootMp::Draw() {
    if (mActionMode != 12) {
        fn_80149A30(this);
    }
}
