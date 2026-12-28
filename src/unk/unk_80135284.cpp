#include "CharaTaskUnk1394.h"

CharaTask::Unk1394::Unk1394(CharaTask* owner)
    : mOwner(owner), mUnk3C(1.0f), mUnk40(0), mUnk44(0) {
    for (int i = 0; i < 5; i++) {
        mUnk54[i] = atn::constant::VEC3_ZERO;
    }
}

CharaTask::Unk1394::~Unk1394() {}

void CharaTask::Unk1394::fn_80135338(const CharaPointMove::Section& section, const atn::Vector3& direction) {
    mSection = section;
    mDirection = direction;
}

void CharaTask::Unk1394::fn_8013537C() {}

void CharaTask::Unk1394::fn_80135380() {}
