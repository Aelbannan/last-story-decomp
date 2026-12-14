#include "atn/SequenceHolder/SequenceUnitParam1_const_GameLoadTask/Option_.h"

namespace atn {
namespace SequenceHolder {

FunctionObject::~FunctionObject() {
    if (mManager != 0) {
        if (mManager->destroy != 0) {
            mManager->destroy(&mStorage, &mStorage, 1);
        } else {
            mManager = 0;
        }
    }
}

}  // namespace SequenceHolder
}  // namespace atn

namespace atn {
namespace SequenceHolder {
namespace SequenceUnitParam1_const_GameLoadTask {

Option_::~Option_() {}

void Option_::vfunc1() { /* TODO */ }

}  // namespace SequenceUnitParam1_const_GameLoadTask
}  // namespace SequenceHolder
}  // namespace atn
