#include "atn/LoadModel.h"

extern "C" void fn_80076F88(Event::PoseExtraOwner* owner, Event::PoseExtraOwner* entry);
extern "C" Event::PoseExtraOwner* lbl_8087EEE0;

namespace atn {

LoadModel::~LoadModel() {
    for (unsigned int i = 0; i < mArrayHolder.mCount; i++) {
        fn_80076F88(lbl_8087EEE0, mArrayHolder.mArray[i]);
    }
}

void LoadModel::VFunc01() {}

} // namespace atn
