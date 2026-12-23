#include "Em308InvertCrab.h"

void Em308InvertCrab::Draw() {
    fn_80149A30();
}

int Em308InvertCrab::GetAttackedSpecialType(CharaTask* attacker) {
    return false;
}

void Em308InvertCrab::StartAttackedSpecialType(int type, CharaTask* attacker) {}

float Em308InvertCrab::GetConditionEffScale() const {
    return 3.5f;
}

float Em308InvertCrab::vfunc22() {
    return 8.0f;
}
