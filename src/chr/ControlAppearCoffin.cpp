#include "chr/ControlBase.h"

namespace chr {

class ControlAppearCoffin : public ControlBase {
public:
    ~ControlAppearCoffin();
    int OnUpdate();
};

ControlAppearCoffin::~ControlAppearCoffin() {}

int ControlAppearCoffin::OnUpdate() {
    if (mCounter <= 0) {
        CharaTaskView* owner = (CharaTaskView*)mOwner;
        owner->mFlags5C0 |= 1;
        fn_8016E4C4(mOwner, 1);
        return 1;
    }
    mCounter--;
    return 0;
}

}  // namespace chr
