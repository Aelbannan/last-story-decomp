#pragma once
#ifndef XSCACAMERA_H
#define XSCACAMERA_H

#include "atn/Vector3.h"

namespace atn {
class XSCAObject;
}

struct XscaCamera;

extern "C" {
// Camera animation: the object of a file by its number and the values of three of its curves at a frame.
XscaCamera* fn_805BDCC0(atn::XSCAObject* data, unsigned int index);
void fn_805BF414(XscaCamera* anim, atn::Vector3* result, int x, int y, int z, float frame);
}

// Camera animation inside an xsca file; the real class is unknown.
struct XscaCamera {
    // Weak functions of NewCampTask.cpp; the names are descriptive.
    atn::Vector3 GetPosition(float frame) {  // 0x8052C68C
        atn::Vector3 result;
        fn_805BF414(this, &result, 1, 2, 3, frame);
        return result;
    }
    atn::Vector3 GetTarget(float frame) {  // 0x8052C6A8
        atn::Vector3 result;
        fn_805BF414(this, &result, 7, 8, 9, frame);
        return result;
    }
    float GetLength() const { return mLength; }  // 0x8052DED0

    unsigned char mUnk00[0x14];  // +0x00, unknown
    float mLength;               // +0x14, frames
};

#endif  // XSCACAMERA_H
