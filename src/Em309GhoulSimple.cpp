#include "Em309GhoulSimple.h"

extern "C" void fn_80149A30(CharaTask* chara);

void Em309GhoulSimple::Draw() {
    fn_80149A30(this);
}

float Em309GhoulSimple::GetConditionEffScale() const {
    return 3.0f;
}
