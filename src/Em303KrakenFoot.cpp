#include "Em303KrakenFoot.h"

extern "C" void fn_80149A30(CharaTask* chara);

void Em303KrakenFoot::Draw() {
    fn_80149A30(this);
}
