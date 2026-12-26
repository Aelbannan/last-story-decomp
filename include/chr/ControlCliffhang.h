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
    void fn_801AB6B8(int pointId, int useAngle, float angle);  // 0x801AB6B8
    int fn_801AB9E4(int pointId);                              // 0x801AB9E4
    int fn_801AC14C();                                         // 0x801AC14C

    int mUnk08;           // +0x08
    int mUnk0C;           // +0x0C
    int mUnk10;           // +0x10
    atn::Vector3 mUnk14;  // +0x14
    atn::Vector3 mUnk20;  // +0x20
    int mUnk2C;           // +0x2C
    int mUnk30;           // +0x30
    atn::Vector3 mUnk34;  // +0x34
    int mUnk40;           // +0x40
    int mUnk44[5];        // +0x44
    float mUnk58[5];      // +0x58
    float mUnk6C;         // +0x6C
    int mUnk70;           // +0x70
    float mUnk74;         // +0x74
    int mUnk78;           // +0x78
    int mUnk7C;           // +0x7C
    unsigned int mUnk80;  // +0x80, constructor argument flags
    atn::Vector3 mUnk84;  // +0x84
    float mUnk90;         // +0x90
    int mUnk94;           // +0x94
    int mUnk98;           // +0x98
};

}  // namespace chr

#endif  // CHR_CONTROL_CLIFFHANG_H
