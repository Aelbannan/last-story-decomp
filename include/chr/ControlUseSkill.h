#pragma once
#ifndef CHR_CONTROL_USE_SKILL_H
#define CHR_CONTROL_USE_SKILL_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807821E8.
class ControlUseSkill : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C951C
};

}  // namespace chr

#endif  // CHR_CONTROL_USE_SKILL_H
