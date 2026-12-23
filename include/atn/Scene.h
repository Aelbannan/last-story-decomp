#pragma once
#ifndef ATN_SCENE_H
#define ATN_SCENE_H

#include "atn/Color.h"
#include "atn/Frustum.h"
#include "atn/LH_Scene.h"
#include "atn/Light.h"
#include "atn/RenderConfig.h"
#include "atn/SimpleArray.h"
#include "atn/Texture.h"
#include "atn/Vector2.h"
#include "atn/Vector4.h"
#include "Unk800C16C0.h"
#include "std/vector.h"

namespace atn {

class Camera;  // sizeof 0x1F4, destructor 0x8004B338

// Lights, cameras and fog of a scene, sizeof 0x2B4 (0x800BCBB0). Layout from the constructor and the destructor; a gap
// says that nothing is known about these bytes. The RSO also has GetAmbientLight() and GetFog().
class Scene : public LH_Scene {
public:
    Scene();                 // 0x800C1A1C
    virtual ~Scene();        // 0x800C1FB4
    Light* GetLight(int index);              // 0x800C2448: first the lights of the file, then mLights
    const Light* GetLight(int index) const;  // 0x800C24B4: the same
    void fn_800C289C(const char* texture);   // 0x800C289C: loads the texture of mUnk078, null removes it
    void fn_800C2C20(const Plane2& plane);  // 0x800C2C20: sets the plane of the reflection

    // Replaces mUnk078; null puts it back. Inlined in 0x8041CF94, 0x803665D4 and 0x8049ED90.
    void SetUnk074(Unk800C16C0* data) {
        mUnk074 = data;
        mUnk070 = mUnk074 != 0 || mUnk070 != 0;
    }
    // Inlined in 0x8049ECE8 and 0x8049248C.
    Unk800C16C0* GetUnk074() {
        if (mUnk070 != 0) {
            if (mUnk074 != 0) {
                return mUnk074;
            }
            return &mUnk078;
        }
        return 0;
    }

    // Both change GetUnk074(). Inlined in 0x8049F4F4, where the argument exists before the object is selected; the
    // names are descriptive.
    void SetUnk04(const Vector2& value) { GetUnk074()->mUnk04 = value; }
    void SetUnk0C(const Vector2& value) { GetUnk074()->mUnk0C = value; }

    // Colour matrix of the scene, or the common one. Inlined in 0x804A0F80; the name is descriptive.
    RenderConfig::ColorMatrix& GetColorMatrix() {
        return mUnk260 != 0 ? mColorMatrix : RenderConfig::instance_->GetColorMatrix();
    }
    const RenderConfig::ColorMatrix& GetColorMatrix() const {
        return mUnk260 != 0 ? mColorMatrix : RenderConfig::instance_->GetColorMatrix();
    }

    int mUnk008;                   // +0x008: 0
    Color mAmbient;                // +0x00C: "Ambient" in the debug menu (0x801856A4)
    Color mUnk01C;                 // +0x01C: "LS" in the debug menu
    Color mUnk02C;                 // +0x02C: colour given to effects (0x80184188)
    RenderConfig::Fog mFog;        // +0x03C
    std::vector<Light> mLights;    // +0x058
    std::vector<Camera> mCameras;  // +0x064: the destructor destroys elements of 0x1F4 bytes
    int mUnk070;                   // +0x070: 0, set while mUnk074 or mUnk078 is used
    Unk800C16C0* mUnk074;          // +0x074: 0, used instead of mUnk078 if set
    Unk800C16C0 mUnk078;           // +0x078: shadow of the clouds, word CLOUDMAP of the map file
    int mUnk0C8;                   // +0x0C8: -1
    int mUnk0CC;                   // +0x0CC: 0
    Unk800C16C0 mUnk0D0;           // +0x0D0
    int mReflect;                  // +0x120: word REFLECT of the map file
    unsigned char mUnk124[0x30];   // +0x124: unknown
    Plane2 mUnk154;                // +0x154: plane of the reflection; -distance * y is the height of water effects (0x80184188)
    Texture mUnk164;               // +0x164
    int mUnk194;                          // +0x194: unknown
    RenderConfig::GodRay mGodRay;         // +0x198
    int mUnk1E0;                          // +0x1E0: unknown
    int mUnk1E4;                          // +0x1E4: enables the two values below
    int mUnk1E8;                          // +0x1E8: unknown
    float mUnk1EC;                        // +0x1EC
    float mUnk1F0;                        // +0x1F0
    int mUnk1F4;                          // +0x1F4: unknown
    int mUnk1F8;                          // +0x1F8: enables the values below
    int mUnk1FC;                          // +0x1FC: unknown
    float mUnk200;                        // +0x200
    Vector2 mUnk204;                      // +0x204
    Vector2 mUnk20C;                      // +0x20C
    Vector2 mUnk214;                      // +0x214
    Vector2 mUnk21C;                      // +0x21C
    Vector4 mUnk224;                      // +0x224
    int mUnk234;                          // +0x234: unknown
    RenderConfig::ShadowParam mShadow;    // +0x238
    int mUnk260;                          // +0x260: mColorMatrix is used
    RenderConfig::ColorMatrix mColorMatrix;  // +0x264
};

}  // namespace atn

#endif  // ATN_SCENE_H
