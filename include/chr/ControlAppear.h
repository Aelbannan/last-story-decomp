#pragma once
#ifndef CHR_CONTROL_APPEAR_H
#define CHR_CONTROL_APPEAR_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x8077CEB8.
class ControlAppear : public ControlBase {
public:
    ControlAppear(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801880D0
    virtual ~ControlAppear();  // slot 0, 0x80189534
    virtual int VFunc01();  // slot 1, 0x801881C4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801883E8
    virtual void VFunc05();  // slot 5, 0x80188BC4
    virtual void VFunc14();  // slot 14, 0x801882EC

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    atn::Vector3 mUnk20;  // +0x20
};

// Vtable 0x8077CE40.
class ControlAppearEnd : public ControlBase {
public:
    ControlAppearEnd(CharaTask* owner, int motionNo, float frame);  // 0x80188BD8
    virtual int VFunc01();  // slot 1, 0x80188C70
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x80188D3C
};

// Vtable 0x8077CDC8.
class ControlAppearSkelton : public ControlBase {
public:
    ControlAppearSkelton(CharaTask* owner, const atn::Vector3& position);  // 0x8018906C
    virtual int VFunc01();  // slot 1, 0x8018910C
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801891FC
    virtual void VFunc05();  // slot 5, 0x801893F4

private:
    int mUnk08;  // +0x08, step
    int mUnk0C;  // +0x0C, timer, starts at 55
};

// Vtable 0x8077CD50.
class ControlAppearCoffin : public ControlBase {
public:
    ControlAppearCoffin(CharaTask* owner, const atn::Vector3& position);  // 0x80189444
    virtual int VFunc01();  // slot 1, 0x801894DC

private:
    int mUnk08;  // +0x08, timer, starts at 60
};

}  // namespace chr

#endif  // CHR_CONTROL_APPEAR_H
