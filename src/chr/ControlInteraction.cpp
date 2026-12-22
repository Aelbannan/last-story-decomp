#include "chr/ControlInteraction.h"

namespace chr {

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlInteractionBase::~ControlInteractionBase() {}

ControlDuckUnderA::~ControlDuckUnderA() {}

ControlDuckUnderB::~ControlDuckUnderB() {}

ControlDuckJoist::~ControlDuckJoist() {}

ControlConstrict::~ControlConstrict() {}

ControlBumpHead::~ControlBumpHead() {}

ControlStepOn::~ControlStepOn() {}

ControlThroughRope::~ControlThroughRope() {}

ControlDiveIntoWater::~ControlDiveIntoWater() {}

}  // namespace chr
