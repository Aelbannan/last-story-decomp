#pragma once
#ifndef CHR_CONTROL_PUSHED_H
#define CHR_CONTROL_PUSHED_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80781E60.
class ControlPushedDown : public ControlBase {
public:
    ControlPushedDown(CharaTask* owner, const atn::Vector3& direction, int a, int b, int c);  // 0x801C48B4
    virtual int VFunc01();  // slot 1, 0x801C4F54
    bool fn_801C59D4() const;  // 0x801C59D4: is it late in its motion, with b 0

private:
    unsigned char mPad08[0x24];
    int mUnk2C;  // +0x2C, constructor argument b
    int mUnk30;  // +0x30, constructor argument a
    int mUnk34;  // +0x34, constructor argument c
    int mUnk38;  // +0x38
};

// Vtable 0x80781DE8.
class ControlOttotto : public ControlBase {
public:
    ControlOttotto(CharaTask* owner, const atn::Vector3& direction, int time, int motionNo);  // 0x801C5A04
    virtual int VFunc01();  // slot 1, 0x801C5C50

private:
    atn::Vector3 mUnk08;  // +0x08
    int mUnk14;           // +0x14
};

// Vtable 0x80781D70.
class ControlPushedAvoid : public ControlBase {
public:
    ControlPushedAvoid(CharaTask* owner, const atn::Vector3& direction, CharaTask* target);  // 0x801C61EC
    virtual int VFunc01();  // slot 1, 0x801C6464
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801C6CDC
    virtual void VFunc05();  // slot 5, 0x801C6CC8

private:
    atn::Vector3 mUnk08;  // +0x08, direction to the side
    atn::Vector3 mUnk14;  // +0x14, position of the owner
    atn::Vector3 mUnk20;  // +0x20, rotation of the owner
    int mUnk2C;           // +0x2C
    float mUnk30;         // +0x30
    CharaTask* mUnk34;    // +0x34, constructor argument target
    int mUnk38;           // +0x38, was the owner in the mode 0x68
};

}  // namespace chr

#endif  // CHR_CONTROL_PUSHED_H
