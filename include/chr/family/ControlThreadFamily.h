#ifndef CHR_FAMILY_CONTROL_THREAD_FAMILY_H
#define CHR_FAMILY_CONTROL_THREAD_FAMILY_H

#include "chr/ControlBase.h"

namespace chr {

class ControlThreadDead : public ControlBase {
public:
    ~ControlThreadDead();
    int OnUpdate();
    void VFunc05();
};

class ControlThreadRelease : public ControlBase {
public:
    ~ControlThreadRelease();
    int OnUpdate();
};

class ControlAbsorbedHPReleased : public ControlBase {
public:
    ~ControlAbsorbedHPReleased();
    int OnUpdate();
};

}  // namespace chr

#endif  // CHR_FAMILY_CONTROL_THREAD_FAMILY_H
