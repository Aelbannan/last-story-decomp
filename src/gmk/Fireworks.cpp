#include "gmk/Fireworks.h"
#include "Config.h"
#include "MemoryTag.h"

namespace gmk {

Fireworks* Fireworks::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Fireworks(parent, id, no);
    }
    return 0;
}

Fireworks::Fireworks(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnk1FC(0.0f),
      mUnk200(0.0f),
      mUnk204(0.0f),
      mUnk208(0.0f),
      mUnk20C(0.0f),
      mUnk210(0.0f),
      mUnk214(60),
      mUnk218(0),
      mUnk21C(-1),
      mUnk220(0),
      mUnk224(300),
      mUnk228(0),
      mLight("common/fireworks.texture") {
    mState = 0;
}

bool Fireworks::Query() {
    if (mLight.fn_800C1990() || CheckCommonState() != 0) {
        mState = 1;
        return false;
    }
    return true;
}

void Fireworks::Draw() {
    if (Config::instance_->mUnk074 != 0) {
        fn_803EDCF4();
    }
}

bool Fireworks::Slot5() {
    for (int i = 0; i < 6; i++) {
        if (mUnkF4[i].IsLoading()) {
            return true;
        }
    }
    return false;
}

int Fireworks::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    Slot26(param->mState);
    mUnk218 = 1;
    return mState;
}

}  // namespace gmk
