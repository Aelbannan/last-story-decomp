#include "gmk/Chain.h"
#include "MemoryTag.h"

namespace gmk {

Chain* Chain::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        new (MEMORY_TAG_12, "", "", 0) Chain(parent, point);
    }
    return 0;
}

bool Chain::Query() {
    if (CheckCommonState() == 0 && !mModel.IsLoading()) {
        mState = 1;
        return true;
    }
    return false;
}

int Chain::ScriptTrigger(ScriptParam* param) {
    if (param != 0) {
        mState = param->mState;
    }
    return 0;
}

}  // namespace gmk
