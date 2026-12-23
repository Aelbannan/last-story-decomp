#pragma once
#ifndef CHR_CONTROL_GRAPPLE_H
#define CHR_CONTROL_GRAPPLE_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80780DE8.
class ControlJumpAt : public ControlBase {
public:
    ControlJumpAt(CharaTask* owner, const atn::Vector3& position, CharaTask* target);  // 0x801B529C
    virtual int VFunc01();  // slot 1, 0x801B5370
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801B54E8

private:
    atn::Vector3 mUnk08;  // +0x08
    CharaTask* mUnk14;    // +0x14
};

// Vtable 0x80780D70.
class ControlGrapple : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B5894
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801B5A2C
};

// Vtable 0x80780CF8.
class ControlGrappled : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B6278
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801B6494
};

// Vtable 0x80780C80.
class ControlGrappleThrown : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B6E70
};

// Vtable 0x80780C08.
class ControlGrappledThrow : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B7218
};

}  // namespace chr

#endif  // CHR_CONTROL_GRAPPLE_H
