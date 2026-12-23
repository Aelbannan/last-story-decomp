#pragma once
#ifndef CHR_CONTROL_WALL_H
#define CHR_CONTROL_WALL_H

#include "chr/ControlMoveCursor.h"

namespace chr {

// Vtable 0x80782408.
class ControlWallUp : public ControlMoveCursor {
public:
    ControlWallUp(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801C9F6C
    virtual int VFunc01();  // slot 1, 0x801CA1E0
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801CAAF0
    virtual void VFunc05();  // slot 5, 0x801CB2BC
    virtual void VFunc14();  // slot 14, 0x801CB24C

    void SetUnk4E(bool a) { mUnk4E = a; }  // inlined in 0x80374CE0, name unknown
    void SetUnk50(CharaTask* target) { mUnk50 = target; }  // 0x803D6FD4, weak

private:
    atn::Vector3 mUnk28;  // +0x28
    atn::Vector3 mUnk34;  // +0x34
    float mUnk40;         // +0x40
    float mUnk44;         // +0x44
    float mUnk48;         // +0x48
    bool mUnk4C;          // +0x4C
    bool mUnk4D;          // +0x4D
    bool mUnk4E;          // +0x4E
    CharaTask* mUnk50;    // +0x50, the enemy that the wall slash hits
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
    ControlWallSlash(CharaTask* owner, const atn::Vector3& target, const atn::Vector3* a);  // 0x801CB434
    virtual int VFunc01();  // slot 1, 0x801CB76C
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801CBB34
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801CBAD8
    virtual atn::Vector3 VFunc04() const;  // slot 4, 0x801CBAAC
    virtual void VFunc05();  // slot 5, 0x801CBAEC
    virtual int VFunc08();  // slot 8, 0x801CBAC0
    virtual int VFunc19();  // slot 19, 0x801CBFE4

private:
    atn::Vector3 mUnk08;  // +0x08, not set by the constructor
    atn::Vector3 mUnk14;  // +0x14, target
    atn::Vector3 mUnk20;  // +0x20, position of the owner at the start
    float mUnk2C;         // +0x2C
    int mUnk30;           // +0x30
    int mUnk34;           // +0x34, 1 if mUnk38 is set
    atn::Vector3 mUnk38;  // +0x38
};

}  // namespace chr

#endif  // CHR_CONTROL_WALL_H
