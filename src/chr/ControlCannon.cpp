#include "chr/ControlCannon.h"

namespace chr {

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlCannonLift::~ControlCannonLift() {}

ControlCannonThrow::~ControlCannonThrow() {}

ControlCannonTarget::~ControlCannonTarget() {}

}  // namespace chr
