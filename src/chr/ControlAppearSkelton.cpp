#include "chr/ControlBase.h"

namespace chr {

class ControlAppearSkelton : public ControlBase {
public:
    void VFunc05();
};

void ControlAppearSkelton::VFunc05() {
    if (mOwner != 0) {
        fn_8016E4C4(mOwner, 1);
        ((CharaTaskView*)mOwner)->mFlags5C0 |= 1;
    }
}

}  // namespace chr
