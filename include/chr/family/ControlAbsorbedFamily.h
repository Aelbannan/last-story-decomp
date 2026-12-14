#ifndef CHR_FAMILY_CONTROL_ABSORBED_FAMILY_H
#define CHR_FAMILY_CONTROL_ABSORBED_FAMILY_H

#include "chr/ControlBase.h"

namespace chr {

class ControlAbsorbed : public ControlBase {
public:
    ~ControlAbsorbed();
    int OnUpdate();
};

class ControlStickSword : public ControlBase {
public:
    ~ControlStickSword();
    int OnUpdate();
};

}  // namespace chr

#endif  // CHR_FAMILY_CONTROL_ABSORBED_FAMILY_H
