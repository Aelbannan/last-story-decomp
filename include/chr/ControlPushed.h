#pragma once
#ifndef CHR_CONTROL_PUSHED_H
#define CHR_CONTROL_PUSHED_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80781E60.
class ControlPushedDown : public ControlBase {
public:
    ControlPushedDown(CharaTask* owner, const atn::Vector3& direction, int a, int heavy, int playVoice);  // 0x801C48B4
    virtual int VFunc01();  // slot 1, 0x801C4F54
    int fn_801C59D4() const;  // 0x801C59D4: is it late in its motion, with heavy 0


private:
    atn::Vector3 mUnk08;  // +0x08, rotation of the owner
    atn::Vector3 mUnk14;  // +0x14, position at the start, the owner walks back to it
    atn::Vector3 mUnk20;  // +0x20, rotation at the start
    int mUnk2C;           // +0x2C, constructor argument heavy: goes back to the start in the end
    int mUnk30;           // +0x30, constructor argument a: the fall ends after 30 frames
    int mUnk34;           // +0x34, constructor argument playVoice: says something
    int mUnk38;           // +0x38, step: 0 falls, 1 turns to the player, 2 is angry, 3 goes back
};

// Vtable 0x80781DE8.
class ControlOttotto : public ControlBase {
public:
    ControlOttotto(CharaTask* owner, const atn::Vector3& direction, int time, int motionNo);  // 0x801C5A04
    virtual int VFunc01();  // slot 1, 0x801C5C50

private:
    atn::Vector3 mUnk08;  // +0x08, direction
    int mUnk14;           // +0x14, frames left
};

// Vtable 0x80781D70. Steps out of the way of another character and back.
class ControlPushedAvoid : public ControlBase {
public:
    ControlPushedAvoid(CharaTask* owner, const atn::Vector3& direction, CharaTask* chara);  // 0x801C61EC
    virtual int VFunc01();  // slot 1, 0x801C6464
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801C6CDC
    virtual void VFunc05();  // slot 5, 0x801C6CC8

private:
    atn::Vector3 mUnk08;  // +0x08, direction
    atn::Vector3 mUnk14;  // +0x14, position at the start
    atn::Vector3 mUnk20;  // +0x20, rotation at the start
    int mUnk2C;           // +0x2C, step: 0 steps aside, 1 waits, 2 goes back
    float mUnk30;         // +0x30, time
    CharaTask* mUnk34;    // +0x34, the character that comes past
    int mUnk38;           // +0x38, was the owner following somebody (mCtrlModeSub 0x68)
};

}  // namespace chr

#endif  // CHR_CONTROL_PUSHED_H
