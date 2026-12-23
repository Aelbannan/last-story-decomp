#include "gmk/RoomLight.h"
#include "MemoryTag.h"

namespace gmk {

RoomLight* RoomLight::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) RoomLight(parent, id, no);
    }
    return 0;
}

bool RoomLight::Query() {
    if (CheckCommonState() != 0) {
        mState = 1;
        return false;
    }
    return true;
}

void RoomLight::Draw() {}

bool RoomLight::Slot5() {
    return mLight.fn_800C1990();
}

int RoomLight::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    Slot26(param->mState);
    return mState;
}

}  // namespace gmk
