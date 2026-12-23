#pragma once
#ifndef CHR_CONTROL_CANNON_H
#define CHR_CONTROL_CANNON_H

#include "chr/ControlMoveCursor.h"

namespace gmk {
class Cannonball;
}

namespace chr {

// Vtable 0x8077F0D0.
class ControlCannonLift : public ControlBase {
public:
    ControlCannonLift(CharaTask* owner, gmk::Cannonball* ball);  // 0x801A0BA8
    virtual ~ControlCannonLift();  // slot 0, 0x801A21AC
    virtual int VFunc01();  // slot 1, 0x801A0C54
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A10CC
    virtual void VFunc05();  // slot 5, 0x801A1548

private:
    gmk::Cannonball* mUnk08;  // +0x08
    bool mUnk0C;              // +0x0C
    bool mUnk0D;              // +0x0D
    bool mUnk0E;              // +0x0E
};

// Vtable 0x8077F058.
class ControlCannonThrow : public ControlBase {
public:
    ControlCannonThrow(CharaTask* owner, const atn::Vector3& a, float b);  // 0x801A17A4
    virtual ~ControlCannonThrow();  // slot 0, 0x801A21EC
    virtual int VFunc01();  // slot 1, 0x801A1854

private:
    atn::Vector3 mUnk08;  // +0x08
    float mUnk14;         // +0x14
};

// Vtable 0x8077EFD8.
class ControlCannonTarget : public ControlMoveCursor {
public:
    explicit ControlCannonTarget(CharaTask* owner);  // 0x801A1BE4, sizeof 0x30
    virtual ~ControlCannonTarget();  // slot 0, 0x801A222C
    virtual int VFunc01();  // slot 1, 0x801A1D9C
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A2058

private:
    float mUnk28;  // +0x28
    int mUnk2C;    // +0x2C
};

}  // namespace chr

#endif  // CHR_CONTROL_CANNON_H
