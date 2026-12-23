#include "Em204BigMulue.h"

void Em204BigMulue::Draw() {
    fn_80149A30();
}

bool Em204BigMulue::GetWallSlashTarget(atn::Vector3& target) const {
    return false;
}

float Em204BigMulue::GetConditionEffScale() const {
    return 0.9f;
}
