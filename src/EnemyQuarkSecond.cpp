#include "EnemyQuarkSecond.h"

int EnemyQuarkSecond::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                         const atn::Vector3& a, const atn::Vector3& b) const {
    return mUnk14BC == 1 ? 3 : 0;
}

float EnemyQuarkSecond::GetKagenuiCameraAddScale() const {
    return 0.7f;
}
