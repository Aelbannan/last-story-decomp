#pragma once
#ifndef GS_GIMMICKPOINT_H
#define GS_GIMMICKPOINT_H

#include "atn/Vector3.h"

namespace gs {

// One gimmick placed in a scene. GameTask+0x104 holds atn::SimpleArray<gs::GimmickPoint> and passes each
// element to the gimmick factory at 0x803EC374. sizeof 0x80; member types and array bounds follow the
// generated copy in SimpleArray::resize (0x803C8C6C).
struct GimmickPoint {
    int mUnk00;              // +0x00
    atn::Vector3 mPosition;  // +0x04
    int mUnk10;              // +0x10
    float mRotationY;        // +0x14, becomes the y component of the gimmick rotation
    int mGimmickId;          // +0x18, kind * 1000 + number
    int mNo;                 // +0x1C, instance number
    int mIntParams[8];       // +0x20, meaning depends on the gimmick
    float mFloatParams[8];   // +0x40, meaning depends on the gimmick
    int mUnk60[6];           // +0x60, element type unknown
    int mUnk78;              // +0x78
    int mUnk7C;              // +0x7C, gimmicks ignore the player while this is 0
};

}  // namespace gs

#endif  // GS_GIMMICKPOINT_H
