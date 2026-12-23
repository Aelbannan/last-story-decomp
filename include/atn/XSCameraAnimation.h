#pragma once
#ifndef ATN_XSCAMERAANIMATION_H
#define ATN_XSCAMERAANIMATION_H

#include "atn/Vector3.h"

namespace atn {

// Camera animation inside an xsca file. The size is not known. The class, the enum and GetKeyAnimVectorValue are in
// LastWorld_tools.rso; the enumerators are not, their names say how 0x803918EC and
// Em309Ghoul.cpp use them.
class XSCameraAnimation {
public:
    enum AnimElement {
        ANIM_ELEMENT_POSITION_X = 1,
        ANIM_ELEMENT_POSITION_Y = 2,
        ANIM_ELEMENT_POSITION_Z = 3,
        ANIM_ELEMENT_ROTATION_X = 4,
        ANIM_ELEMENT_ROTATION_Y = 5,
        ANIM_ELEMENT_ROTATION_Z = 6,
        ANIM_ELEMENT_TARGET_X = 7,
        ANIM_ELEMENT_TARGET_Y = 8,
        ANIM_ELEMENT_TARGET_Z = 9,
        ANIM_ELEMENT_MAX = 0x7FFFFFFF
    };

    // 0x805BF414
    void GetKeyAnimVectorValue(Vector3& result, AnimElement x, AnimElement y, AnimElement z, float frame) const;

    // The next three are inlined in 0x803918EC; the names are descriptive.
    float GetEndFrame() const { return mUnk14; }
    Vector3 GetPosition(float frame) const {
        Vector3 result;
        GetKeyAnimVectorValue(result, ANIM_ELEMENT_POSITION_X, ANIM_ELEMENT_POSITION_Y, ANIM_ELEMENT_POSITION_Z, frame);
        return result;
    }
    Vector3 GetRotation(float frame) const {  // in degrees
        Vector3 result;
        GetKeyAnimVectorValue(result, ANIM_ELEMENT_ROTATION_X, ANIM_ELEMENT_ROTATION_Y, ANIM_ELEMENT_ROTATION_Z, frame);
        return result;
    }

    unsigned char mUnk00[0x14];  // +0x00, unknown
    float mUnk14;                // +0x14, last frame
};

}  // namespace atn

#endif  // ATN_XSCAMERAANIMATION_H
