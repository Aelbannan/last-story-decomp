#include "Em204BigMulue.h"

extern "C" void fn_80149A30(CharaTask* chara);

void Em204BigMulue::Draw() {
    fn_80149A30(this);
}

bool Em204BigMulue::GetWallSlashTarget(atn::Vector3& target) const {
    return false;
}

float Em204BigMulue::GetConditionEffScale() const {
    return 0.9f;
}
