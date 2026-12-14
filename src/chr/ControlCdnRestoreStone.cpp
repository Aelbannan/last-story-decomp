#include "chr/ControlBase.h"

namespace chr {

class ControlCdnRestoreStone : public ControlBase {
public:
    ~ControlCdnRestoreStone();
    int OnUpdate();
};

ControlCdnRestoreStone::~ControlCdnRestoreStone() {}

int ControlCdnRestoreStone::OnUpdate() {
    return 1;
}

}  // namespace chr
