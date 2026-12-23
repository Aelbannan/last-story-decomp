#include "gmk/SwingObject.h"
#include "MemoryTag.h"

namespace gmk {

SwingObject* SwingObject::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) SwingObject(parent, id, no);
    }
    return 0;
}

SwingObject* SwingObject::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) SwingObject(parent, point);
    }
    return 0;
}

SwingObject::~SwingObject() {}

int SwingObject::ScriptTrigger(ScriptParam* param) {
    if (param != 0) {
        mState = param->mState;
    }
    return 0;
}

}  // namespace gmk
