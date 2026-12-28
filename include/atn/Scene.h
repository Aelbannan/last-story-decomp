#pragma once
#ifndef ATN_SCENE_H
#define ATN_SCENE_H

#include "atn/CoverageMap.h"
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
#include "std/vector.h"

namespace atn {

class Camera;  // sizeof 0x1F4, destructor 0x8004B338

// Lights, cameras and fog of a scene, sizeof 0x2B4 (0x800BCBB0). Layout from the constructor and the destructor; a gap
// says that nothing is known about these bytes. The RSO also has GetAmbientLight() and GetFog().
// Member names without a source in their comment are descriptive.
class Scene {
public:
    Scene();                                         // 0x800C1A1C
    ~Scene();                                        // 0x800C1FB4
    Light* GetLight(int index);                      // 0x800C2448: first the lights of the file, then mLights
    const Light* GetLight(int index) const;          // 0x800C24B4: the same
    void fn_800C289C(const char* texture);           // 0x800C289C: loads the texture of mCloudMap, null removes it
    void fn_800C2C20(const Plane2& plane);           // 0x800C2C20: sets the plane of the reflection
    int fn_800C2108();                               // 0x800C2108: is a file of the scene loading
    void fn_800C2274();                              // 0x800C2274: takes the ambient light from the file
    int fn_800C23E8() const;                         // 0x800C23E8: number of lights, those of the file included
    int fn_800C2418() const;                         // 0x800C2418: the same for the cameras
    Camera* fn_800C2520(int index);                  // 0x800C2520: first the cameras of the file, then mCameras
    CoverageMap* fn_800C258C(const Sphere& sphere);  // 0x800C258C: mCoverageMap if the center is over it, else 0
    void fn_800C2634(int count);                     // 0x800C2634: makes room for the textures of an animated mCloudMap
    // 0x800C2B24: loads the texture of mCoverageMap, which covers the size around the center.
    void fn_800C2B24(const Vector2& center, const Vector2& size, const char* texture);
    const Matrix3x4& GetReflectMatrix() const { return mReflectMatrix; }  // inlined in 0x8008E304, the name is descriptive
    void fn_800C2D88();                      // 0x800C2D88: draws the lights for the debug menu
    // 0x80185188, inlined at 0x800BCC4C; the name is descriptive.
    void AddLight(Light light) { mLights.push_back(light); }

    void fn_800C2E30(MindowsFolder* folder);  // 0x800C2E30: adds the "Reflection" debug folder
    static void fn_800C2EE0(void* listener, void* value);  // 0x800C2EE0: the plane has been changed

    // Replaces mCloudMap; null puts it back. Inlined in 0x8041CF94, 0x803665D4 and 0x8049ED90.
    void SetUnk074(CoverageMap* data) {
        mCloudMapOverride = data;
        mCloudsEnabled = mCloudMapOverride != 0 || mCloudsEnabled != 0;
    }
    // Inlined in 0x8049ECE8 and 0x8049248C.
    CoverageMap* GetUnk074() {
        return mCloudsEnabled != 0 ? (mCloudMapOverride != 0 ? mCloudMapOverride : &mCloudMap) : 0;
    }

    // Inlined in 0x80495788.
    CoverageMap* GetUnk0D0() {
        if (mHasCoverageMap != 0) {
            return &mCoverageMap;
        }
        return 0;
    }

    // Colour matrix of the scene, or the common one. Inlined in 0x804A0F80; the name is descriptive.
    RenderConfig::ColorMatrix& GetColorMatrix() {  // 0x8047C7DC
        return mHasColorMatrix != 0 ? mColorMatrix : RenderConfig::instance_->GetColorMatrix();
    }
    const RenderConfig::ColorMatrix& GetColorMatrix() const {
        return mHasColorMatrix != 0 ? mColorMatrix : RenderConfig::instance_->GetColorMatrix();
    }

    // Weak functions of Event::Manager, called by large functions.
    Color& GetAmbientLight() { return mAmbient; }  // 0x801856A4
    Color& fn_801856AC() { return mLightSurround; }       // 0x801856AC
    Color& fn_8047C778() { return mEffectColor; }  // 0x8047C778
    RenderConfig::Fog& GetFog() { return mFog; }                 // 0x8047C770
    RenderConfig::GodRay& GetGodRay() { return mGodRay; }      // 0x8047C780
    RenderConfig::Haze& GetHaze() { return mHaze; }            // 0x8047C848, name descriptive
    RenderConfig::Rain& GetRain() { return mRain; }        // inlined in 0x80495788, the name is descriptive
    RenderConfig::ShadowParam& GetShadow() { return mShadow; }      // 0x8047C7D4
    // The same for a const scene, inlined in 0x804A0F80.
    const Color& GetAmbientLight() const { return mAmbient; }
    const Color& fn_801856AC() const { return mLightSurround; }
    const RenderConfig::Fog& GetFog() const { return mFog; }
    const RenderConfig::GodRay& GetGodRay() const { return mGodRay; }
    const RenderConfig::Haze& GetHaze() const { return mHaze; }
    const RenderConfig::Rain& GetRain() const { return mRain; }
    const RenderConfig::ShadowParam& GetShadow() const { return mShadow; }
    void fn_8047CB6C(int value) { mReflect = value; }  // 0x8047CB6C
    // Inlined in 0x805B739C; the names are descriptive.
    void SetShadowParams(const RenderConfig::ShadowParam& param) {
        mHasShadow = 1;
        mShadow = param;
    }
    void SetGodRay(const RenderConfig::GodRay& godRay) {
        mHasGodRay = 1;
        mGodRay = godRay;
    }
    void SetRain(const RenderConfig::Rain& rain) {
        mHasRain = 1;
        mRain = rain;
    }
    void SetHaze(const RenderConfig::Haze& haze) {
        mHasHaze = 1;
        mHaze = haze;
    }
    // Changes the matrix that is used now. Inlined in 0x80561BD4, the name is descriptive.
    void ChangeColorMatrix(const RenderConfig::ColorMatrix& matrix) { GetColorMatrix() = matrix; }
    // The same for the haze, inlined in 0x8055BCAC; the name is descriptive.
    void ChangeHaze(const RenderConfig::Haze& haze) { mHaze = haze; }
    void SetColorMatrix(const RenderConfig::ColorMatrix& matrix) {
        mHasColorMatrix = 1;
        mColorMatrix = matrix;
    }

    LH_Scene mHandle;              // +0x000: the scene file; the constructor (0x800C1A1C) only sets the vtable of LH_Scene
    int mAmbientLoaded;            // +0x008: 0, set once the ambient light has been read from the file
    Color mAmbient;                // +0x00C: "Ambient" in the debug menu (0x801856A4)
    Color mLightSurround;          // +0x01C: "LS" in the debug menu
    Color mEffectColor;            // +0x02C: colour given to effects (0x80184188)
    RenderConfig::Fog mFog;        // +0x03C
    std::vector<Light> mLights;    // +0x058
    std::vector<Camera> mCameras;  // +0x064: the destructor destroys elements of 0x1F4 bytes
    int mCloudsEnabled;            // +0x070: 0, set while mCloudMapOverride or mCloudMap is used
    CoverageMap* mCloudMapOverride;  // +0x074: 0, used instead of mCloudMap if set
    CoverageMap mCloudMap;         // +0x078: shadow of the clouds, word CLOUDMAP of the map file
    int mCloudTargets;             // +0x0C8: -1; what the clouds are drawn on: 1 characters, 2 the background, 3 both
    int mHasCoverageMap;           // +0x0CC: 0, set while mCoverageMap is used (0x800C2B24)
    CoverageMap mCoverageMap;      // +0x0D0: "Coverage" in the debug menu, word COVERAGEMAP of the map file
    int mReflect;                  // +0x120: word REFLECT of the map file
    Matrix3x4 mReflectMatrix;      // +0x124: matrix of the reflection (0x8008E304); mirrors the effects at the plane of the reflection (0x8022D5D4), copied as a matrix in 0x80532ABC
    Plane2 mReflectPlane;          // +0x154: plane of the reflection; -distance * y is the height of water effects (0x80184188)
    Texture mWhiteTexture;         // +0x164
    int mHasGodRay;                       // +0x194: set when mGodRay is copied
    RenderConfig::GodRay mGodRay;         // +0x198
    int mHasRain;                         // +0x1E0: set when mRain is copied (0x8049248C)
    RenderConfig::Rain mRain;             // +0x1E4
    int mHasHaze;                         // +0x1F4: set when mHaze is copied (0x805B739C)
    RenderConfig::Haze mHaze;             // +0x1F8
    int mHasShadow;                       // +0x234: set when mShadow is copied
    RenderConfig::ShadowParam mShadow;    // +0x238
    int mHasColorMatrix;                  // +0x260: mColorMatrix is used
    RenderConfig::ColorMatrix mColorMatrix;  // +0x264
};

}  // namespace atn

#endif  // ATN_SCENE_H
