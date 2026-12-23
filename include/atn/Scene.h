#pragma once
#ifndef ATN_SCENE_H
#define ATN_SCENE_H

#include "Unk800C16C0.h"
#include "atn/Color.h"
#include "atn/Frustum.h"
#include "atn/LH_Scene.h"
#include "atn/Light.h"
#include "atn/Matrix3x4.h"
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
    // Copied as one block in 0x80532ABC. The name is not known.
    struct Unk1E4 {
        int mUnk00;    // +0x00: enables the two values below
        int mUnk04;    // +0x04: unknown
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
    };

    // Copied as a whole by 0x8047C7FC. The name is not known.
    struct Unk1F8 {
        Unk1F8() : mUnk00(0), mUnk04(0), mUnk08(0.2f), mUnk0C(0.0f, 0.01f), mUnk14(10.0f, 5.0f), mUnk1C(0.0f, 224.0f),
              mUnk24(640.0f, 224.0f), mUnk2C(0.0f, 0.0f, 1.0f, 1.0f) {}

        int mUnk00;         // +0x00
        int mUnk04;         // +0x04
        float mUnk08;       // +0x08
        Vector2 mUnk0C;     // +0x0C
        Vector2 mUnk14;     // +0x14
        Vector2 mUnk1C;     // +0x1C
        Vector2 mUnk24;     // +0x24
        Vector4 mUnk2C;     // +0x2C
    };
    Scene();                 // 0x800C1A1C
    virtual ~Scene();        // 0x800C1FB4
    Light* GetLight(int index);              // 0x800C2448: first the lights of the file, then mLights
    const Light* GetLight(int index) const;  // 0x800C24B4: the same
    void fn_800C289C(const char* texture);   // 0x800C289C: loads the texture of mUnk078, null removes it
    void fn_800C2C20(const Plane2& plane);  // 0x800C2C20: sets the plane of the reflection
    // Inlined at 0x800BCC4C; the name is descriptive.
    void AddLight(Light light) { mLights.push_back(light); }

    void fn_800C2E30(MindowsFolder* folder);  // 0x800C2E30: adds the "Reflection" debug folder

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
    RenderConfig::ColorMatrix& GetColorMatrix() {  // 0x8047C7DC
        return mUnk260 != 0 ? mColorMatrix : RenderConfig::instance_->GetColorMatrix();
    }
    const RenderConfig::ColorMatrix& GetColorMatrix() const {
        return mUnk260 != 0 ? mColorMatrix : RenderConfig::instance_->GetColorMatrix();
    }

    // Weak functions of Event::Manager, called by large functions.
    Color& GetAmbientLight() { return mAmbient; }  // 0x801856A4
    Color& fn_801856AC() { return mUnk01C; }       // 0x801856AC
    Color& fn_8047C778() { return mUnk02C; }       // 0x8047C778
    RenderConfig::Fog& GetFog() { return mFog; }                 // 0x8047C770
    RenderConfig::GodRay& GetGodRay() { return mGodRay; }      // 0x8047C780
    Unk1F8& fn_8047C848() { return mUnk1F8; }      // 0x8047C848
    RenderConfig::ShadowParam& GetShadow() { return mShadow; }      // 0x8047C7D4
    void fn_8047CB6C(int value) { mReflect = value; }  // 0x8047CB6C
    // Inlined in 0x805B739C; the names are descriptive.
    void SetShadowParams(const RenderConfig::ShadowParam& param) {
        mUnk234 = 1;
        mShadow = param;
    }
    void SetGodRay(const RenderConfig::GodRay& godRay) {
        mUnk194 = 1;
        mGodRay = godRay;
    }
    void SetColorMatrix(const RenderConfig::ColorMatrix& matrix) {
        mUnk260 = 1;
        mColorMatrix = matrix;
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
    Matrix3x4 mUnk124;             // +0x124: matrix of the reflection (0x8008E304); mirrors the effects at the plane of the reflection (0x8022D5D4), copied as a matrix in 0x80532ABC
    Plane2 mUnk154;                // +0x154: plane of the reflection; -distance * y is the height of water effects (0x80184188)
    Texture mUnk164;               // +0x164
    int mUnk194;                          // +0x194: unknown
    RenderConfig::GodRay mGodRay;         // +0x198
    int mUnk1E0;                          // +0x1E0: unknown
    Unk1E4 mUnk1E4;                       // +0x1E4
    int mUnk1F4;                          // +0x1F4: set when mUnk1F8 is copied (0x805B739C)
    Unk1F8 mUnk1F8;                       // +0x1F8
    int mUnk234;                          // +0x234: unknown
    RenderConfig::ShadowParam mShadow;    // +0x238
    int mUnk260;                          // +0x260: mColorMatrix is used
    RenderConfig::ColorMatrix mColorMatrix;  // +0x264
};

}  // namespace atn

#endif  // ATN_SCENE_H
