#ifndef CHR_FAMILY_CONTROL_DAMAGE_FAMILY_H
#define CHR_FAMILY_CONTROL_DAMAGE_FAMILY_H

#include "chr/ControlBase.h"

namespace chr {

class ControlDamage : public ControlBase {
public:
    ~ControlDamage();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

class ControlGuard : public ControlBase {
public:
    ~ControlGuard();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

class ControlAvoid : public ControlBase {
public:
    ~ControlAvoid();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

class ControlGetUp : public ControlBase {
public:
    ~ControlGetUp();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

}  // namespace chr

#endif  // CHR_FAMILY_CONTROL_DAMAGE_FAMILY_H
