#pragma once
#ifndef CHR_CONTROL_INTERACTION_H
#define CHR_CONTROL_INTERACTION_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807813C8.
class ControlInteractionBase : public ControlBase {
public:
    virtual ~ControlInteractionBase();  // slot 0, 0x801B7F50
    virtual int VFunc01();  // slot 1, 0x801B7CD0
};

// Vtable 0x80781348.
class ControlDuckUnderA : public ControlInteractionBase {
public:
    virtual ~ControlDuckUnderA();  // slot 0, 0x801B9854
    virtual int VFunc01();  // slot 1, 0x801B7F90
};

// Vtable 0x807812C8.
class ControlDuckUnderB : public ControlInteractionBase {
public:
    virtual ~ControlDuckUnderB();  // slot 0, 0x801B9894
};

// Vtable 0x80781248.
class ControlDuckJoist : public ControlInteractionBase {
public:
    virtual ~ControlDuckJoist();  // slot 0, 0x801B98D4
};

// Vtable 0x807811C8.
class ControlConstrict : public ControlInteractionBase {
public:
    virtual ~ControlConstrict();  // slot 0, 0x801B9914
};

// Vtable 0x80781148.
class ControlBumpHead : public ControlInteractionBase {
public:
    virtual ~ControlBumpHead();  // slot 0, 0x801B9954
};

// Vtable 0x807810C8.
class ControlStepOn : public ControlInteractionBase {
public:
    virtual ~ControlStepOn();  // slot 0, 0x801B9994
};

// Vtable 0x80781048.
class ControlThroughRope : public ControlInteractionBase {
public:
    virtual ~ControlThroughRope();  // slot 0, 0x801B99D4
};

// Vtable 0x80780FC8.
class ControlDiveIntoWater : public ControlInteractionBase {
public:
    virtual ~ControlDiveIntoWater();  // slot 0, 0x801B9A14
    virtual int VFunc01();  // slot 1, 0x801B9598
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801B9814
};

}  // namespace chr

#endif  // CHR_CONTROL_INTERACTION_H
