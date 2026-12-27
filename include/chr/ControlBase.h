#pragma once
#ifndef CHR_CONTROL_BASE_H
#define CHR_CONTROL_BASE_H

#include "CharaTask.h"
#include "atn/Vector3.h"
#include "boost/function.h"

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

namespace chr {

// Base of every chr::Control* class: one action that has taken over a CharaTask, which owns it
// through CharaTask::mControl. Vtable 0x8077DC90 (22 slots, slot names not known); slot 1 is pure.

class ControlBase {
public:
    ControlBase(CharaTask* owner) : mOwner(owner) {}
    virtual ~ControlBase() {}                       // slot 0
    virtual int VFunc01() = 0;                      // slot 1, per-frame update; non-zero when finished
    virtual boost::function<void()> VFunc02() const;      // slot 2, 0x80192758: what the owner does next
    virtual atn::Vector3 VFunc03() const;                 // slot 3, 0x80192578: the owner's position
    virtual atn::Vector3 VFunc04() const;                 // slot 4, 0x80192590: the owner's direction
    virtual void VFunc05() {}                       // slot 5, 0x800E70A8
    virtual float VFunc06() { return 0.0f; }        // slot 6, 0x80158C9C
    virtual int VFunc07() { return false; }        // slot 7, 0x80158D58
    virtual int VFunc08() const { return false; }        // slot 8, 0x80158E14
    virtual int VFunc09() { return 1; }             // slot 9, 0x800FCD1C
    virtual int VFunc10() { return 0; }             // slot 10, 0x800E60FC
    virtual int VFunc11() { return 0; }             // slot 11, 0x8017A220
    virtual int VFunc12(int) { return -1; }         // slot 12, 0x8017A2F8
    virtual bool VFunc13() { return false; }        // slot 13, 0x801446E8
    virtual void VFunc14() {}                       // slot 14, 0x80147A0C
    virtual int VFunc15() { return false; }        // slot 15, 0x80188088
    virtual int VFunc16() { return 0; }             // slot 16, 0x80188080
    virtual atn::Vector3 VFunc17() const { return lbl_807C7030; }  // slot 17, 0x80188064
    virtual bool VFunc18() const { return false; }        // slot 18, 0x800EE5A4
    virtual int VFunc19() { return 0; }             // slot 19, 0x80151180
    virtual bool VFunc20() { return false; }        // slot 20, 0x80147A10
    virtual void VFunc21() {}                       // slot 21, 0x80188060

protected:
    CharaTask* mOwner;  // +0x04
};

}  // namespace chr

#endif  // CHR_CONTROL_BASE_H
