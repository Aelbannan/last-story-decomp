#pragma once
#ifndef CHR_CONTROL_CHASE_H
#define CHR_CONTROL_CHASE_H

#include "chr/ControlBase.h"

class ChaserGuard;

namespace chr {

// Vtable 0x8077FA48.
class ControlChaseCaught : public ControlBase {
public:
    ControlChaseCaught(CharaTask* owner, CharaTask* chaser, int a, int b);  // 0x801A77BC
    virtual ~ControlChaseCaught();  // slot 0, 0x801AA964
    virtual int VFunc01();  // slot 1, 0x801A7870
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A7A94

private:
    CharaTask* mUnk08;    // +0x08, who holds it
    int mUnk0C;           // +0x0C
    int mUnk10;           // +0x10
};

// Vtable 0x8077F9D0.
class ControlChaseHeld : public ControlBase {
public:
    virtual ~ControlChaseHeld();  // slot 0, 0x801AA9A4
    virtual int VFunc01();  // slot 1, 0x801A7E8C
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A8080
};

// Vtable 0x8077F958.
class ControlChaseRelease : public ControlBase {
public:
    ControlChaseRelease(CharaTask* owner);  // inlined in ControlChaseHeld::VFunc02
    virtual ~ControlChaseRelease();  // slot 0, 0x801AA9E4
    virtual int VFunc01();  // slot 1, 0x801A8420
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A84AC
};

// Vtable 0x8077F8E0.
class ControlChaseCatch : public ControlBase {
public:
    ControlChaseCatch(CharaTask* owner, CharaTask* a);  // 0x801A9A94
    virtual ~ControlChaseCatch();  // slot 0, 0x801AAA24
    virtual int VFunc01();  // slot 1, 0x801A9B80
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A9E94

private:
    CharaTask* mUnk08;  // +0x08
};

// Vtable 0x8077F868.
class ControlChaseHold : public ControlBase {
public:
    ControlChaseHold(CharaTask* owner, CharaTask* a);  // inlined in ControlChaseCatch::VFunc02
    virtual ~ControlChaseHold();  // slot 0, 0x801AAA64
    virtual int VFunc01();  // slot 1, 0x801AA230
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801AA550

private:
    CharaTask* mUnk08;  // +0x08
};

// Vtable 0x8077F7F0.
class ControlChaseReleased : public ControlBase {
public:
    ControlChaseReleased(CharaTask* owner, CharaTask* a);  // inlined in ControlChaseHold::VFunc02
    virtual int VFunc01();  // slot 1, 0x801AA8EC
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801AA94C

private:
    CharaTask* mUnk08;  // +0x08
};

// Vtable 0x8077F778.
class ControlChaseAssist : public ControlBase {
public:
    ControlChaseAssist(CharaTask* owner);  // 0x801A880C
    virtual ~ControlChaseAssist();  // slot 0, 0x801AAAE4
    virtual int VFunc01();  // slot 1, 0x801A8880
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A8E68

private:
    bool mUnk08;  // +0x08
    int mUnk0C;   // +0x0C
};

// Vtable 0x8077F700.
class ControlChaseFollow : public ControlBase {
public:
    ControlChaseFollow(CharaTask* owner);  // 0x801A90BC
    virtual ~ControlChaseFollow();  // slot 0, 0x801AAB24
    virtual int VFunc01();  // slot 1, 0x801A90E4
    virtual bool VFunc13() { return true; }  // slot 13, 0x801AA95C

private:
    int mUnk08;  // +0x08, not set by the constructor
};

}  // namespace chr

#endif  // CHR_CONTROL_CHASE_H
