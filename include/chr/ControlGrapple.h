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
    // Only inlined in the game.
    ControlGrapple(CharaTask* owner, CharaTask* a) : ControlBase(owner), mUnk08(a) {
        mOwner->SetCtrlModeSub(0x7C);
        mOwner->mColliCapsule.SetFlags(1);
        atn::Model* model = mOwner->GetModel();
        model->SetUnk34C(1);
        model->SetUnk20(0, 1.0f);
        model->SetMotion(0, 0x147, 0.0f, 1, 0, 0.1f, 1);
        model->SetMotionSpeed(0, 1.0f);
    }
    virtual int VFunc01();  // slot 1, 0x801B5894
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801B5A2C

private:
    CharaTask* mUnk08;  // +0x08, whom it holds
};

// Vtable 0x80780CF8.
class ControlGrappled : public ControlBase {
public:
    ControlGrappled(CharaTask* owner, CharaTask* a);  // 0x801B618C
    virtual int VFunc01();  // slot 1, 0x801B6278
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801B6494

private:
    CharaTask* mUnk08;  // +0x08, who holds it
    int mUnk0C;         // +0x0C, how often the stick has to be moved to get free, starts with 60
};

// Vtable 0x80780C80.
class ControlGrappleThrown : public ControlBase {
public:
    // Only inlined in the game.
    ControlGrappleThrown(CharaTask* owner, CharaTask* a) : ControlBase(owner), mUnk08(a) {
        mOwner->SetCtrlModeSub(0x7E);
        atn::Model* model = mOwner->GetModel();
        model->SetUnk34C(1);
        model->SetUnk20(0, 1.0f);
        model->SetMotion(0, 0x148, 0.0f, 0, 0, 0.1f, 1);
        model->SetMotionSpeed(0, 1.0f);
    }
    virtual int VFunc01();  // slot 1, 0x801B6E70

private:
    CharaTask* mUnk08;  // +0x08, who throws it off
};

// Vtable 0x80780C08.
class ControlGrappledThrow : public ControlBase {
public:
    ControlGrappledThrow(CharaTask* owner, CharaTask* a);  // 0x801B7184
    virtual int VFunc01();  // slot 1, 0x801B7218

private:
    CharaTask* mUnk08;  // +0x08, whom it throws off
};

}  // namespace chr

#endif  // CHR_CONTROL_GRAPPLE_H
