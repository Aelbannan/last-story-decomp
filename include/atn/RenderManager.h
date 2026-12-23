#pragma once
#ifndef ATN_RENDERMANAGER_H
#define ATN_RENDERMANAGER_H

#include "atn/Camera.h"
#include "atn/Matrix3x4.h"
#include "atn/Sphere.h"
#include "atn/Texture.h"
#include "atn/Vector3.h"

#include <boost/function.hpp>

class MapManager;

namespace atn {

class IRender;
class IRenderLayer;
class Light;
class Scene;

// Sizeof 0x54968 (allocated at 0x800BC798). Also the argument of IRender::Render and VFunc04.
// Only the members used so far are listed.
class RenderManager {
public:
    // Queues an object for the given layer; the float is its sort depth.
    void AddRender(IRender* render, int layer, float depth);  // 0x800BDB58
    Vector3 GetScreenPosition(const Vector3& position) const;  // 0x800BFAC8

    // Also out of line at 0x80116BD4, inlined at 0x80301B58; the name is descriptive.
    void SetCamera(const Camera& camera) { mCamera = camera; }
    const Camera& GetCamera() const { return mCamera; }                 // 0x800F7258, name descriptive
    IRenderLayer* GetLayer(int index) const { return mLayers[index]; }  // 0x804ABEEC, name descriptive
    Texture& fn_804ABF44() { return mUnk74C; }                          // 0x804ABF44
    void fn_8052C6C4() { mUnk554 = 1; }  // 0x8052C6C4
    void SetUnk558(const Camera& camera) { mUnk558 = camera; }  // 0x8052C6D0; the name is descriptive
    Scene* fn_800C16B4() const;  // 0x800C16B4: returns the main scene (lbl_8087EFB8)
    void fn_800BDB40(Scene* scene);  // 0x800BDB40: sets mScene, null for the main scene

    // Out of line at 0x8008B964, for large functions. The name is descriptive.
    Light* fn_804848C4() const;  // 0x804848C4: first light of mScene, weak; the body is in Event/Manager.cpp

    static RenderManager* GetInstance() { return instance_; }
    // Finds the scene of an object; the second argument is mUnk314. The name is descriptive.
    typedef boost::function<Scene*(Sphere, void*)> SceneCallback;
    void fn_8049103C(const SceneCallback& callback, void*);  // 0x8049103C: sets mSceneCallback and mUnk314

    static RenderManager* instance_;  // 0x8087EFB4

    IRenderLayer* mLayers[20];     // +0x000: created by the constructor (0x800BC874)
    unsigned char mUnk050[0xB4];   // +0x050: unknown
    // +0x104, copied member by member at 0x80301B58; the camera that is drawn. Its view matrix (+0x15C) is passed to
    // GXLoadPosMtxImm, its frustum (+0x204) is tested by 0x8004FF58.
    Camera mCamera;
    int mKind;                     // +0x2F8: index of the layer being drawn
    Scene* mScene;                 // +0x2FC: scene used when the model has none
    SceneCallback mSceneCallback;  // +0x300
    MapManager* mUnk314;           // +0x314: second argument for mSceneCallback
    Camera mUnk318;                // +0x318: LayerShadow copies its second camera here
    unsigned char mUnk50C[0x48];   // +0x50C: unknown
    int mUnk554;                   // +0x554: mUnk558 is used, 1 while the camp menu is open
    Camera mUnk558;                // +0x558
    Texture mUnk74C;               // +0x74C: copy of the frame buffer (0x800C0508)
    unsigned char mUnk77C[0x1D8];  // +0x77C: unknown
    int mUnk954;                   // +0x954: cleared after the 3D and the depth layer
    unsigned char mUnk958[0x5400C];  // +0x958: unknown
    int mUnk54964;                 // +0x54964: set while the player hides (0x8036A158)
};

}  // namespace atn

#endif  // ATN_RENDERMANAGER_H
