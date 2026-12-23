#pragma once
#ifndef CHR_CONTROL_DIVE_H
#define CHR_CONTROL_DIVE_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80780608.
class ControlDive : public ControlBase {
public:
    ControlDive(CharaTask* owner, const atn::Vector3& direction);  // 0x801B0D88
    virtual ~ControlDive();  // slot 0, 0x801B26C8
    virtual int VFunc01();  // slot 1, 0x801B0ED0
    virtual void VFunc05();  // slot 5, 0x801B11A8

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
};

// Vtable 0x80780590.
class ControlSwatTurn : public ControlBase {
public:
    ControlSwatTurn(CharaTask* owner, const atn::Vector3& a, int b);  // 0x801B11BC
    virtual ~ControlSwatTurn();  // slot 0, 0x801B2708
    virtual int VFunc01();  // slot 1, 0x801B1230
    virtual bool VFunc13() { return true; }  // slot 13, 0x801B26C0

private:
    atn::Vector3 mUnk08;  // +0x08
    int mUnk14;           // +0x14
    int mUnk18;           // +0x18
};

// Vtable 0x80780518.
class ControlCoverSlip : public ControlBase {
public:
    ControlCoverSlip(CharaTask* owner);  // 0x801B151C
    virtual ~ControlCoverSlip();  // slot 0, 0x801B2748
    virtual int VFunc01();  // slot 1, 0x801B1624

private:
    atn::Vector3 mUnk08;  // +0x08
    int mUnk14;           // +0x14
};

// Vtable 0x807804A0.
class ControlStool : public ControlBase {
public:
    ControlStool(CharaTask* owner);  // 0x801B192C
    virtual int VFunc01();  // slot 1, 0x801B19C8

private:
    int mUnk08;  // +0x08, timer, starts at 30
};

// Vtable 0x80780428.
class ControlSwapPos : public ControlBase {
public:
    ControlSwapPos(CharaTask* owner, const atn::Vector3& position);  // 0x801B19E4
    virtual ~ControlSwapPos();  // slot 0, 0x801B27C8
    virtual int VFunc01();  // slot 1, 0x801B1AAC

private:
    atn::Vector3 mUnk08;  // +0x08
    int mUnk14;           // +0x14
};

// Vtable 0x807803B0.
class ControlBackStep : public ControlBase {
public:
    ControlBackStep(CharaTask* owner, const atn::Vector3& a, int b);  // 0x801B1F4C
    virtual ~ControlBackStep();  // slot 0, 0x801B2808
    virtual int VFunc01();  // slot 1, 0x801B22AC
    virtual void VFunc05();  // slot 5, 0x801B242C

private:
    atn::Vector3 mUnk08;  // +0x08, position to return to
    atn::Vector3 mUnk14;  // +0x14
    float mUnk20;         // +0x20
};

// Vtable 0x80780338.
class ControlWarp : public ControlBase {
public:
    ControlWarp(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& rotation);  // 0x801B2480
    virtual int VFunc01();  // slot 1, 0x801B2560
    virtual void VFunc05();  // slot 5, 0x801B26A4

private:
    atn::Vector3 mUnk08;  // +0x08, new position
    atn::Vector3 mUnk14;  // +0x14, new rotation
    int mUnk20;           // +0x20, step: 0, 1
};

}  // namespace chr

#endif  // CHR_CONTROL_DIVE_H
