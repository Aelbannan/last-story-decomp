#include "chr/ControlBase.h"

namespace chr {

class ControlStickByQuark : public ControlBase {
public:
    void VFunc05();
};

void ControlStickByQuark::VFunc05() {
    ((CharaTaskView*)mOwner)->mFieldF1C = 0;
}

}  // namespace chr
