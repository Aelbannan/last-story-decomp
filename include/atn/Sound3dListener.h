#pragma once
#ifndef ATN_SOUND3DLISTENER_H
#define ATN_SOUND3DLISTENER_H

#include <nw4r/snd/snd_Sound3DListener.h>

namespace atn {

class Vector3;

// Position from which the 3D sounds are heard, sizeof 0x88. Only the members used so far are listed.
class Sound3dListener {
public:
    Sound3dListener();           // 0x800C7DC4
    virtual ~Sound3dListener();  // 0x800C7E70

    void fn_800C7F08(const Vector3& position, const Vector3& rotation);  // 0x800C7F08

    nw4r::snd::Sound3DListener mListener;  // +0x04
    unsigned char mUnk40[0x48];            // +0x40: unknown
};

}  // namespace atn

#endif  // ATN_SOUND3DLISTENER_H
