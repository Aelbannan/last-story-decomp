#include "atn/SequenceHolder/SequenceUnit.h"

namespace atn {
namespace SequenceHolder {

FunctionObject::~FunctionObject() {
    if (mManager != 0) {
        if (mManager->destroy != 0) {
            mManager->destroy(&mStorage, &mStorage, 1);
        }
        mManager = 0;
    }
}

SequenceUnit::~SequenceUnit() {}

void SequenceUnit::vfunc1() { /* TODO */ }

}  // namespace SequenceHolder
}  // namespace atn
