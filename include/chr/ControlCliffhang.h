#pragma once
#ifndef CHR_CONTROL_CLIFFHANG_H
#define CHR_CONTROL_CLIFFHANG_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x8077FB68.
class ControlCliffhang : public ControlBase {
public:
    ControlCliffhang(CharaTask* owner, int a, int flags, float b);  // 0x801AAB64
    virtual int VFunc01();  // slot 1, 0x801AAC48
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801AB294
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801AC2FC

private:
    int mUnk08;       // +0x08
    int mUnk0C;       // +0x0C
    int mUnk10[27];   // +0x10, not recovered
    int mUnk7C;       // +0x7C
    int mUnk80;       // +0x80, constructor argument flags
    int mUnk84[4];    // +0x84, not recovered
    int mUnk94;       // +0x94
    int mUnk98;       // +0x98
};

}  // namespace chr

#endif  // CHR_CONTROL_CLIFFHANG_H
