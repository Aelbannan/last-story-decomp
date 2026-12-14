#include "chr/ControlBase.h"

namespace chr {

class ControlDragged : public ControlBase {
public:
    ~ControlDragged();
    int OnUpdate();
};

ControlDragged::~ControlDragged() {}

int ControlDragged::OnUpdate() {
    return 0;
}

}  // namespace chr
