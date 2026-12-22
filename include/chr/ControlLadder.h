#pragma once
#ifndef CHR_CONTROL_LADDER_H
#define CHR_CONTROL_LADDER_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807815A8.
class ControlLadder : public ControlBase {
public:
    virtual ~ControlLadder();  // slot 0, 0x801BC188
    virtual int VFunc01();  // slot 1, 0x801B9DE4
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801BAC74
    virtual void VFunc14();  // slot 14, 0x801BB138
};

// Vtable 0x80781530.
class ControlAlleyWay : public ControlBase {
public:
    virtual ~ControlAlleyWay();  // slot 0, 0x801BC1C8
    virtual int VFunc01();  // slot 1, 0x801BB514
};

// Vtable 0x807814B8.
class ControlClimbDeck : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801BBBDC

private:
    int mUnk08;  // +0x08, counter
};

// Vtable 0x80781440.
class ControlCrawling : public ControlBase {
public:
    virtual ~ControlCrawling();  // slot 0, 0x801BC248
    virtual int VFunc01();  // slot 1, 0x801BBF84
};

}  // namespace chr

#endif  // CHR_CONTROL_LADDER_H
