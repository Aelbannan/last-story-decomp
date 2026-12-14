#include "chr/ControlBase.h"

extern "C" float lbl_808825C8;  // 1.0f
extern "C" float lbl_808825CC;  // 0.0f

namespace chr {

class ControlLookAround : public ControlBase {
public:
    ~ControlLookAround();
    int OnUpdate();
};

ControlLookAround::~ControlLookAround() {}

int ControlLookAround::OnUpdate() {
    if (--mCounter <= 0) {
        return 1;
    }
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    owner->Slot13(lbl_808825CC, lbl_808825C8, &owner->mVec534, 0);
    return 0;
}

}  // namespace chr
