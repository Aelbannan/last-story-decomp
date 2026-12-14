#ifndef CHR_FAMILY_CONTROL_GMK_FAMILY_H
#define CHR_FAMILY_CONTROL_GMK_FAMILY_H

#include "chr/ControlBase.h"

namespace chr {

class ControlGmkCoffinOpen : public ControlBase {
public:
    ~ControlGmkCoffinOpen();
    int OnUpdate();
};

class ControlGmkBreakArmor : public ControlBase {
public:
    ~ControlGmkBreakArmor();
    int OnUpdate();
};

}  // namespace chr

#endif  // CHR_FAMILY_CONTROL_GMK_FAMILY_H
