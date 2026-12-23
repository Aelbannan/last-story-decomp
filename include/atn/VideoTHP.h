#pragma once
#ifndef ATN_VIDEOTHP_H
#define ATN_VIDEOTHP_H

#include "atn/IRender.h"
#include "atn/Vector2.h"

namespace atn {

// Player of a THP movie, sizeof 0x98 (allocated in Event::MovieData::load). Vtable 0x807798E0.
class VideoTHP : public IRender {
public:
    VideoTHP(const char* name);  // 0x800DCA70
    virtual ~VideoTHP();         // 0x800DCC54

    virtual int VFunc01();                    // 0x80046218
    virtual void Render(RenderManager* pParam);  // 0x800DCE20
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box);  // 0x800DD1E4
    virtual void VFunc04(RenderManager* pParam);  // 0x800DD178
    virtual void VFunc06();                   // 0x800DCCE0
    virtual void VFunc07();                   // 0x800DCDA0
    virtual void VFunc08();                   // 0x800DCE0C
    virtual void VFunc09();                   // 0x800DD1E0
    virtual int VFunc10();                    // 0x800DD1D4: frame of the movie
    virtual void VFunc11();                   // 0x800DD1DC
    virtual void VFunc12();                   // 0x800DD1D0
    virtual void VFunc13(int frame, float volume);  // 0x800DD17C: THPPlayerSetVolume over that many frames

    // Weak functions, the names are unknown. The numbers are states of the player.
    void fn_805BB55C() { mUnk08 = 3; }        // 0x805BB55C
    int fn_805BB568() const { return mUnk1C; }  // 0x805BB568
    int fn_805BB570() const { return mUnk08; }  // 0x805BB570
    void fn_805BB578() { mUnk08 = 5; }        // 0x805BB578
    void fn_805BB584() { mUnk08 = 4; }        // 0x805BB584

    int mUnk04;                   // +0x04
    int mUnk08;                   // +0x08: state of the player
    int mUnk0C;                   // +0x0C
    float mUnk10;                 // +0x10: depth
    Vector2 mPosition;            // +0x14: center on the screen (0x805BA938), name descriptive
    int mUnk1C;                   // +0x1C
    unsigned char mUnk20[0x20];   // +0x20
    char mName[0x40];             // +0x40
    int mUnk80;                   // +0x80
    float mUnk84;                 // +0x84: 1
    float mUnk88;                 // +0x88: 1.16
    float mUnk8C;                 // +0x8C: 0
    float mUnk90;                 // +0x90: -32
    int mUnk94;                   // +0x94
};

}  // namespace atn

#endif  // ATN_VIDEOTHP_H
