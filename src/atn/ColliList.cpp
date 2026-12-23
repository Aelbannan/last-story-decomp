#include "atn/ColliBase.h"

// Has its own constant pool (0.0f and 1.0f appear again for 0x80050A1C). The file starts before 0x8004CF34:
// 0x8004CCA0 uses the same constants. Functions that are not written yet are left out.
namespace atn {

int ColliList::fn_8004ECC0(Vector3* hit, const Vector3& start, const Vector3& end, unsigned int mask,
                           const ColliBase* ignore, int flag) {
    ColliEntry entry;
    if (fn_8004ED34(&entry, start, end, mask, ignore, flag) != 0) {
        if (hit != 0) {
            *hit = entry.mPosition;
        }
        return 1;
    }
    return 0;
}

int ColliBase::Collide1(ColliEntry*, int, Sphere*, unsigned int, unsigned int) {
    return 0;
}

int ColliBase::Collide2(ColliEntry*, int, ColliSegment*, unsigned int, unsigned int) {
    return 0;
}

int ColliBase::Collide3(ColliEntry*, int, ColliCapsuleShape*, unsigned int, unsigned int) {
    return 0;
}

void ColliBase::GetGridPos(ColliVec*) {}

void ColliBase::Update() {}

} // namespace atn
