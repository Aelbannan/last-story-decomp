#pragma once
#ifndef CHR_CONTROL_MOUNTLE_H
#define CHR_CONTROL_MOUNTLE_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80781B00.
class ControlMountle : public ControlBase {
public:
    // 0x801C041C. The vector and the number are copied to mUnk08 and mUnk20.
    ControlMountle(CharaTask* owner, const atn::Vector3& direction, float moveSpeed);
    virtual int VFunc01();  // slot 1, 0x801C074C
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801C0C08
    virtual void VFunc22();  // slot 22, 0x801C0C04

protected:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    float mUnk20;         // +0x20
    float mUnk24;         // +0x24
    float mUnk28;         // +0x28
    float mUnk2C;         // +0x2C
};

// Vtable 0x80781A80. sizeof 0x30 (0x80568E24).
class ControlMountleQuadruped : public ControlMountle {
public:
    // 0x801C0C70, moveSpeed is 2.5f at its only call. Replaces mUnk24, mUnk28 and mUnk2C with 5.0f, -1.0f and 26.0f.
    ControlMountleQuadruped(CharaTask* owner, const atn::Vector3& direction, float moveSpeed);
    virtual void VFunc22();  // slot 22, 0x801C0D04
};

// Vtable 0x80781A08.
class ControlGuardMountle : public ControlBase {
public:
    ControlGuardMountle(CharaTask* owner, const atn::Vector3& position);  // 0x801C0D80
    virtual int VFunc01();  // slot 1, 0x801C1084
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801C1518

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    float mUnk20;         // +0x20
    float mUnk24;         // +0x24
};

// Vtable 0x80781990.
class ControlWallMountle : public ControlBase {
public:
    ControlWallMountle(CharaTask* owner, const atn::Vector3& direction, const atn::Vector3& position,
                       int a);  // 0x801C1578
    virtual int VFunc01();  // slot 1, 0x801C1B50
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801C1DB4

private:
    atn::Vector3 mUnk08;  // +0x08, direction to the wall
    atn::Vector3 mUnk14;  // +0x14, start
    atn::Vector3 mUnk20;  // +0x20, foot of the wall
    atn::Vector3 mUnk2C;  // +0x2C, goal on the wall
    float mUnk38;         // +0x38, time
};

// Vtable 0x80781918.
class ControlJump : public ControlBase {
public:
    ControlJump(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& direction);  // 0x801C1DCC
    virtual int VFunc01();  // slot 1, 0x801C2870
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801C2CC0
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801C2CA8

private:
    bool fn_801C2198(atn::Vector3& move, const atn::Vector3& direction);  // looks for a wall to climb

    atn::Vector3 mUnk08;  // +0x08, direction
    atn::Vector3 mUnk14;  // +0x14, start
    atn::Vector3 mUnk20;  // +0x20, goal
    float mUnk2C;         // +0x2C, speed
    bool mUnk30;          // +0x30, there is a wall to jump at
    bool mUnk31;          // +0x31, the owner climbs the wall after the jump
    float mUnk34;         // +0x34, time
    float mUnk38;         // +0x38
};

}  // namespace chr

#endif  // CHR_CONTROL_MOUNTLE_H
