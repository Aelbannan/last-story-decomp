#include "gmk/OnOff.h"
#include "MemoryTag.h"

namespace gmk {

OnOff* OnOff::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) OnOff(parent, id, no);
    }
    return 0;
}

OnOff* OnOff::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        OnOff* gimmick =
            new (MEMORY_TAG_12, "", "", 0) OnOff(parent, point->mGimmickId + point->mIntParams[0], point->mNo);
        if (gimmick != 0) {
            gimmick->mPosition = point->mPosition;
            gimmick->mRotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
            gimmick->mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
            gimmick->mPoint = point;
        }
        return gimmick;
    }
    return 0;
}

OnOff::~OnOff() {}

atn::Model* OnOff::GetCurrentModel() {
    if (mUnk4C4 != 0) {
        return &mModel;
    }
    return 0;
}

bool OnOff::Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg) {
    return false;
}

void OnOff::Slot17(atn::Task* chara) {}

}  // namespace gmk
