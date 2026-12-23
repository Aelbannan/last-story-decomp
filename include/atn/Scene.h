#pragma once
#ifndef ATN_SCENE_H
#define ATN_SCENE_H

#include "atn/Color.h"
#include "atn/LH_Scene.h"
#include "atn/Light.h"
#include "atn/SimpleArray.h"
#include "atn/Texture.h"
#include "atn/Vector4.h"
#include "std/vector.h"

namespace atn {

class Camera;  // sizeof 0x1F4, destructor 0x8004B338

// Lights, cameras and fog of a scene, sizeof 0x2B4 (0x800BCBB0). Layout from the constructor and the destructor; a gap
// says that nothing is known about these bytes. The RSO also has GetAmbientLight() and GetFog().
class Scene : public LH_Scene {
public:
    // Two of them; the class name is not known. sizeof 0x58.
    struct Unk078 {
        int mUnk00;                    // +0x00: 1
        float mUnk04[14];              // +0x04: 0
        SimpleArray<Texture> mUnk3C;   // +0x3C
        int mUnk44[3];                 // +0x44: 0
        int mUnk50;                    // +0x50: -1 in the first, 0 in the second object
        int mUnk54;                    // +0x54: 0 in the first object, not set in the second
    };

    Scene();                 // 0x800C1A1C
    virtual ~Scene();        // 0x800C1FB4
    Light* GetLight(int index);  // 0x800C2448: first the lights of the file, then mLights

    // Replaces mUnk078; null puts it back. Inlined in 0x8041CF94, 0x803665D4 and 0x8049ED90.
    void SetUnk074(Unk078* data) {
        mUnk074 = data;
        mUnk070 = data != 0 || mUnk070 != 0;
    }
    // Inlined in 0x8049ECE8 and 0x8049248C.
    Unk078* GetUnk074() {
        if (mUnk070 == 0) {
            return 0;
        }
        return mUnk074 != 0 ? mUnk074 : &mUnk078;
    }

    int mUnk008;                   // +0x008: 0
    Color mAmbient;                // +0x00C: "Ambient" in the debug menu (0x801856A4)
    Color mUnk01C;                 // +0x01C: "LS" in the debug menu
    Color mUnk02C;                 // +0x02C: colour given to effects (0x80184188)
    int mFogMode;                  // +0x03C
    float mFogStart;               // +0x040
    float mFogEnd;                 // +0x044
    Color mFogColor;               // +0x048
    std::vector<Light> mLights;    // +0x058
    std::vector<Camera> mCameras;  // +0x064: the destructor destroys elements of 0x1F4 bytes
    int mUnk070;                   // +0x070: 0, set while mUnk074 or mUnk078 is used
    Unk078* mUnk074;               // +0x074: 0, used instead of mUnk078 if set
    Unk078 mUnk078;                // +0x078
    Unk078 mUnk0D0;                // +0x0D0
    unsigned char mUnk128[0x2C];   // +0x128: unknown
    Vector4 mUnk154;               // +0x154: plane; -w * y is the height of water effects (0x80184188)
    Texture mUnk164;               // +0x164
    unsigned char mUnk194[0x120];  // +0x194: unknown
};

}  // namespace atn

#endif  // ATN_SCENE_H
