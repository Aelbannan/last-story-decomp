#include "chr/ControlBase.h"

namespace chr {

class ControlAbsorbed : public ControlBase {
public:
    ~ControlAbsorbed();
    int OnUpdate();
};

ControlAbsorbed::~ControlAbsorbed() {}

int ControlAbsorbed::OnUpdate() {
    return 0;
}

}  // namespace chr
