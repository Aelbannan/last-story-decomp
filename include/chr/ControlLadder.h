#pragma once
#ifndef CHR_CONTROL_LADDER_H
#define CHR_CONTROL_LADDER_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807815A8.
class ControlLadder : public ControlBase {
public:
    ControlLadder(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801B9A54
    virtual ~ControlLadder();  // slot 0, 0x801BC188
    virtual int VFunc01();  // slot 1, 0x801B9DE4
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801BAC74
    virtual void VFunc14();  // slot 14, 0x801BB138

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    atn::Vector3 mUnk20;  // +0x20
    int mUnk2C;           // +0x2C
    unsigned char mPad30[0x1C];
    float mUnk4C;         // +0x4C
};

// Vtable 0x80781530.
class ControlAlleyWay : public ControlBase {
public:
    ControlAlleyWay(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801BB1C8
    virtual ~ControlAlleyWay();  // slot 0, 0x801BC1C8
    virtual int VFunc01();  // slot 1, 0x801BB514

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    atn::Vector3 mUnk20;  // +0x20
    int mUnk2C;           // +0x2C
};

// Vtable 0x807814B8.
class ControlClimbDeck : public ControlBase {
public:
    ControlClimbDeck(CharaTask* owner, const atn::Vector3& a);  // 0x801BB8BC
    virtual int VFunc01();  // slot 1, 0x801BBBDC

private:
    int mUnk08;  // +0x08, counter
    unsigned char mPad0C[0xC];
    atn::Vector3 mUnk18;  // +0x18
};

// Vtable 0x80781440.
class ControlCrawling : public ControlBase {
public:
    ControlCrawling(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b);  // 0x801BBC48
    virtual ~ControlCrawling();  // slot 0, 0x801BC248
    virtual int VFunc01();  // slot 1, 0x801BBF84

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    atn::Vector3 mUnk20;  // +0x20
    int mUnk2C;           // +0x2C
    int mUnk30;           // +0x30
};

}  // namespace chr

#endif  // CHR_CONTROL_LADDER_H
