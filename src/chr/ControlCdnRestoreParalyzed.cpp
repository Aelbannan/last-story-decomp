#include "chr/ControlBase.h"

namespace chr {

class ControlCdnRestoreParalyzed : public ControlBase {
public:
    ~ControlCdnRestoreParalyzed();
    int OnUpdate();
};

ControlCdnRestoreParalyzed::~ControlCdnRestoreParalyzed() {}

int ControlCdnRestoreParalyzed::OnUpdate() {
    return 1;
}

}  // namespace chr
