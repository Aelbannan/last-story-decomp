#include "atn/SequenceHolder.h"

#include "MemoryTag.h"

namespace atn {

SequenceHolder::SequenceHolder() : mLastId(0) {
    mUnits.reserve(0x80);
}

int SequenceHolder::AddUnit(const SequenceUnit& unit) {
    SequenceUnitBase* copy = new (MEMORY_TAG_1, "", "", 0) SequenceUnit(unit);
    copy->SetId(++mLastId);
    mUnits.push_back(copy);
    return copy->GetId();
}

SequenceHolder::SequenceUnitBase* SequenceHolder::GetAt(int index) const {
    int i = 0;
    for (std::vector<SequenceUnitBase*>::const_iterator it = mUnits.begin(); it != mUnits.end(); ++it, ++i) {
        if (i == index) {
            return *it;
        }
    }
    return 0;
}

Task* SequenceHolder::SequenceUnit::Create(Task* parent) {
    return mCreator(parent);
}

}  // namespace atn
