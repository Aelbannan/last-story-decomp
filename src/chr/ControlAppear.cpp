#include "chr/ControlBase.h"

namespace chr {

class ControlAppear : public ControlBase {
public:
    void VFunc05();
};

void ControlAppear::VFunc05() {
    ((CharaTaskView*)mOwner)->mFlags5C0 |= 1;
}

}  // namespace chr
