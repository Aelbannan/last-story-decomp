#pragma once
#ifndef ATN_SOUND3DLISTENER_H
#define ATN_SOUND3DLISTENER_H

#include "atn/Vector3.h"

#include <nw4r/math.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {

// Listener of the library version in the game, sizeof 0x6C; the header of the library (snd_Sound3DListener.h) describes
// an older one. Only the members used so far are listed.
class Sound3DListener {
public:
    Sound3DListener();  // 0x80715B20

    void SetMatrix(const math::MTX34& matrix);  // 0x80715BA0

    void SetInteriorSize(f32 size) { mInteriorSize = size; }
    void SetMaxVolumeDistance(f32 distance) { mMaxVolumeDistance = distance; }
    void SetUnitDistance(f32 distance) { mUnitDistance = distance; }

private:
    math::MTX34 mMtx;           // +0x00
    f32 mInteriorSize;          // +0x30
    f32 mMaxVolumeDistance;     // +0x34
    f32 mUnitDistance;          // +0x38
    unsigned char mUnk3C[0x28];  // +0x3C: unknown

public:
    NW4R_UT_LINKLIST_NODE_DECL();  // +0x64
};

NW4R_UT_LINKLIST_TYPEDEF_DECL(Sound3DListener);

}  // namespace snd
}  // namespace nw4r

namespace atn {

// Position from which the 3D sounds are heard, sizeof 0x88.
class Sound3dListener {
public:
    Sound3dListener();           // 0x800C7DC4
    virtual ~Sound3dListener();  // 0x800C7E70

    void fn_800C7F08(const Vector3& position, const Vector3& rotation);  // 0x800C7F08

    nw4r::snd::Sound3DListener mListener;  // +0x04
    Vector3 mPosition;                     // +0x70
    Vector3 mRotation;                     // +0x7C: only y is used
};

}  // namespace atn

#endif  // ATN_SOUND3DLISTENER_H
