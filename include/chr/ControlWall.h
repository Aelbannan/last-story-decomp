#pragma once
#ifndef CHR_CONTROL_WALL_H
#define CHR_CONTROL_WALL_H

#include "chr/ControlMoveCursor.h"

namespace chr {

// Vtable 0x80782408.
class ControlWallUp : public ControlMoveCursor {
public:
    virtual int VFunc01();  // slot 1, 0x801CA1E0
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801CAAF0
    virtual void VFunc05();  // slot 5, 0x801CB2BC
    virtual void VFunc14();  // slot 14, 0x801CB24C
};

// Vtable 0x80782390.
class ControlWallDown : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801CB2D4
    virtual void VFunc05();  // slot 5, 0x801CB41C
};

// Vtable 0x80782318.
class ControlWallSlash : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801CB76C
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801CBB34
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801CBAD8
    virtual atn::Vector3 VFunc04() const;  // slot 4, 0x801CBAAC
    virtual void VFunc05();  // slot 5, 0x801CBAEC
    virtual bool VFunc08();  // slot 8, 0x801CBAC0
    virtual int VFunc19();  // slot 19, 0x801CBFE4
};

}  // namespace chr

#endif  // CHR_CONTROL_WALL_H
