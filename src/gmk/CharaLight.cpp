#include "gmk/CharaLight.h"
#include "MemoryTag.h"

namespace gmk {

CharaLight* CharaLight::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) CharaLight(parent, point);
    }
    return 0;
}

bool CharaLight::Query() {
    if (CheckCommonState() != 0) {
        mState = 0;
        return false;
    }
    return true;
}

void CharaLight::Draw() {}

bool CharaLight::Slot5() {
    return mLight.fn_800C1990();
}

int CharaLight::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    if (mState == param->mState) {
        return 0;
    }
    Slot26(param->mState);
    return mState;
}

bool CharaLight::Slot22() {
    return mState >= 2 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
