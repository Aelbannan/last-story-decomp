#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWFONT_H
#define ATN_DRAWHELPER_COMDRAWFONT_H

#include "atn/DrawHelper/DrawCommand.h"
#include "atn/Matrix3x4.h"

namespace atn {

// Text, sizeof 0x70. The member names are descriptive.
class DrawHelper::ComDrawFont : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x80067480

    int mFont;            // +0x08: argument of Font, meaning unknown
    unsigned int mFlags;  // +0x0C: argument of Font. 1: proportional, 4: 3D, 2, 8 and 0x10: the values of mUnk60
    wchar_t* mText;       // +0x10
    float mX;             // +0x14
    float mY;             // +0x18
    float mWidth;         // +0x1C: size of a character
    float mHeight;        // +0x20
    unsigned int mColor;  // +0x24
    float mUnk28;         // +0x28
    bool mZWrite;         // +0x2C
    bool mAdd;            // +0x2D: adds to the picture
    Matrix3x4 mMatrix;    // +0x30: the one of DrawHelper
    int mUnk60;           // +0x60: 1 to 3
    Vector2 mUnk64;       // +0x64
    unsigned int mUnk6C;  // +0x6C: a second color
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWFONT_H
