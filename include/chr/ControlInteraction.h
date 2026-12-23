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

protected:
    // sizeof 0x40, the same for every class below.
    int mUnk08;           // +0x08
    atn::Vector3 mUnk0C;  // +0x0C
    atn::Vector3 mUnk18;  // +0x18
    atn::Vector3 mUnk24;  // +0x24
    atn::Vector3 mUnk30;  // +0x30
    float mUnk3C;         // +0x3C
};

// Vtable 0x80781348.
class ControlDuckUnderA : public ControlInteractionBase {
public:
    ControlDuckUnderA(CharaTask* owner);  // 0x801B7EB4
    virtual ~ControlDuckUnderA();  // slot 0, 0x801B9854
    virtual int VFunc01();  // slot 1, 0x801B7F90
};

// Vtable 0x807812C8.
class ControlDuckUnderB : public ControlInteractionBase {
public:
    ControlDuckUnderB(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801B805C
    virtual ~ControlDuckUnderB();  // slot 0, 0x801B9894
};

// Vtable 0x80781248.
class ControlDuckJoist : public ControlInteractionBase {
public:
    ControlDuckJoist(CharaTask* owner, const atn::Vector3& a);  // 0x801B8244
    virtual ~ControlDuckJoist();  // slot 0, 0x801B98D4
};

// Vtable 0x807811C8.
class ControlConstrict : public ControlInteractionBase {
public:
    ControlConstrict(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b, float c);  // 0x801B8360
    virtual ~ControlConstrict();  // slot 0, 0x801B9914
};

// Vtable 0x80781148.
class ControlBumpHead : public ControlInteractionBase {
public:
    ControlBumpHead(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801B86CC
    virtual ~ControlBumpHead();  // slot 0, 0x801B9954
};

// Vtable 0x807810C8.
class ControlStepOn : public ControlInteractionBase {
public:
    ControlStepOn(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801B8AD0
    virtual ~ControlStepOn();  // slot 0, 0x801B9994
};

// Vtable 0x80781048.
class ControlThroughRope : public ControlInteractionBase {
public:
    ControlThroughRope(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801B8DFC
    virtual ~ControlThroughRope();  // slot 0, 0x801B99D4
};

// Vtable 0x80780FC8.
class ControlDiveIntoWater : public ControlInteractionBase {
public:
    ControlDiveIntoWater(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801B9128
    virtual ~ControlDiveIntoWater();  // slot 0, 0x801B9A14
    virtual int VFunc01();  // slot 1, 0x801B9598
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801B9814
};

}  // namespace chr

#endif  // CHR_CONTROL_INTERACTION_H
