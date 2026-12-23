#include "atn/SequenceControl.h"

#include "MemoryTag.h"

// Makes the first task the one that gets DeleteCallBack when the second one ends.
extern "C" void fn_800D3F28(atn::Task* task, atn::Task* child);

namespace atn {

SequenceControl* SequenceControl::m_pSequenceControl;

SequenceControl* SequenceControl::SetTask(Task* parent, SequenceHolder* holder) {
    if (m_pSequenceControl == 0) {
        return new (MEMORY_TAG_1, "", "", 0) SequenceControl(parent, holder);
    }
    return m_pSequenceControl;
}

SequenceControl::~SequenceControl() {
    m_pSequenceControl = 0;
}

bool SequenceControl::Query() {
    return true;
}

void SequenceControl::LoopExecute() {
    if (mCurrent != 0) {
        return;
    }
    SequenceHolder::SequenceUnitBase* unit = mNext;
    if (unit == 0) {
        SequenceHolder::SequenceUnitBase* found = mHolder->Find(mNextId);
        if (found != 0) {
            mNextId = 0;
            unit = found;
        } else {
            unit = mHolder->GetAt(0);
        }
    } else {
        mNext = 0;
    }
    mCurrent = unit->Create(this);
    mCurrentName = unit->GetName();
    fn_800D3F28(this, mCurrent);
}

void SequenceControl::Draw() {}

void SequenceControl::DeleteCallBack(Task* task) {
    if (mCurrent == task) {
        mCurrent = 0;
    }
}

int SequenceControl::GetSequenceId(const char* name) const {
    SequenceHolder::SequenceUnitBase* unit = mHolder->Find(name);
    if (unit != 0) {
        return unit->GetId();
    }
    return 0;
}

}  // namespace atn
