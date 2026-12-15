#include "chr/ControlBase.h"

namespace chr {

class ControlCannonLift : public ControlBase {
public:
    ~ControlCannonLift();
};

class ControlCannonThrow : public ControlBase {
public:
    ~ControlCannonThrow();
};

class ControlCannonTarget : public ControlBase {
public:
    ~ControlCannonTarget();
};

ControlCannonLift::~ControlCannonLift() {}
ControlCannonThrow::~ControlCannonThrow() {}
ControlCannonTarget::~ControlCannonTarget() {}

}  // namespace chr
