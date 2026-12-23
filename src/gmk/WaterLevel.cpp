#include "gmk/WaterLevel.h"
#include "Config.h"
#include "MemoryTag.h"

namespace gmk {

WaterLevel* WaterLevel::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) WaterLevel(parent, id, no);
    }
    return 0;
}

WaterLevel::~WaterLevel() {}

void WaterLevel::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool WaterLevel::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    return mUnk86C.IsLoading() != 0;
}

void WaterLevel::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

atn::Model* WaterLevel::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
