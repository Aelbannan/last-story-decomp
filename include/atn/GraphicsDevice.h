#pragma once
#ifndef ATN_GRAPHICSDEVICE_H
#define ATN_GRAPHICSDEVICE_H

#include "Unk800C16C0.h"
#include "atn/ModelBase.h"
#include "atn/Texture.h"

#include <revolution/GX.h>

namespace atn {

class ITextureCacheManager;
class Light;
class Matrix4x4;
struct MaterialChunk;
class Texture;

// First argument of SetRenderState, the member of RenderState that it sets. The type name is in LastWorld_tools.rso;
// the enumerators are not known.
enum StateType {
    STATE_TYPE_0 = 0,
    STATE_TYPE_1 = 1,
    STATE_TYPE_2 = 2,
    STATE_TYPE_3 = 3,
    STATE_TYPE_4 = 4,
    STATE_TYPE_5 = 5,
    STATE_TYPE_6 = 6,
    STATE_TYPE_7 = 7,
    STATE_TYPE_8 = 8,
    STATE_TYPE_9 = 9,
    STATE_TYPE_10 = 10,
    STATE_TYPE_11 = 11,
    STATE_TYPE_NUM = 12,
    STATE_TYPE_MAX = 0x7FFFFFFF
};

// Settings of the pixel engine, one member for every StateType (0x80076760). The name is descriptive.
struct RenderState {
    unsigned int mAlphaTest : 1;   // 0
    unsigned int mAlphaFunc : 3;   // 1: index of a table of GXCompare values
    unsigned int mAlphaRef : 8;    // 2
    unsigned int mBlend : 1;       // 3
    unsigned int mBlendSrc : 3;    // 4: index of a table of GXBlendFactor values
    unsigned int mBlendDst : 3;    // 5
    unsigned int mCullBack : 1;    // 6
    unsigned int mFog : 1;         // 7: not used by 0x800761A8
    unsigned int mDepthTest : 1;   // 8
    unsigned int mDepthFunc : 3;   // 9
    unsigned int mDepthWrite : 1;  // 10
    unsigned int mUpdate : 2;      // 11: writes color (2) and alpha (1)
    unsigned int mUnused : 4;
};

// One bit for every StateType whose value has changed. The name is descriptive.
struct ChangedStates {
    ChangedStates() : mBits(0) {}

    unsigned int mBits : STATE_TYPE_NUM;
    unsigned int mUnused : 20;
};

// Formats of the vertex attributes, sizeof 0x288 (0x80076C44). The name is in LastWorld_tools.rso.
class VertexDescriptor {
public:
    // Inlined in 0x80076C44.
    VertexDescriptor(const VertexDescriptor& other) {
        for (int i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
            mFormats[i] = other.mFormats[i];
        }
        for (int i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
            mTypes[i] = other.mTypes[i];
        }
    }

    int fn_80071088(const VertexDescriptor* other) const;  // 0x80071088: are both the same

    GXVtxAttrFmtList mFormats[GX_VA_MAX_ATTR + 1];  // +0x000
    GXVtxDescList mTypes[GX_VA_MAX_ATTR + 1];       // +0x1B0
};

// Sizeof 0x8E8.
class GraphicsDevice {
public:
    static void fn_80071220();             // 0x80071220: creates instance_
    GraphicsDevice();                      // 0x80071274
    int fn_800713D4(int width, int height);  // 0x800713D4: starts GX and VI, returns 1

    void fn_8007192C();              // 0x8007192C: begins a frame, clears it with mClearColor
    void fn_80071AFC();              // 0x80071AFC: ends a frame
    void fn_80071D60(int enable);    // 0x80071D60: sets mUnkCC
    // 0x80071D68. The name is descriptive, the next one is in LastWorld_tools.rso.
    void SetProjectionMatrixPerspective(const Matrix4x4& matrix);
    void SetProjectionMatrixOrtho(const Matrix4x4& matrix);  // 0x80071D74
    void fn_80071D80(Texture* texture);                      // 0x80071D80: copies the frame buffer to a texture
    void SetDefaultState();  // 0x80071E04: the name is in LastWorld_tools.rso

    void fn_80072914(int blend);  // 0x80072914: name of the argument descriptive
    // 0x80074EC8: sets the texture coordinates and the TEV stages of a material. The flags add stages for shadows (2
    // and 0x10), the texture of a light (4 and 8) and a projected texture (0x20); 1 keeps the numbers of the
    // coordinates fixed.
    void fn_80074EC8(const MaterialChunk* material, int flags, Unk800C16C0* light0, Unk800C16C0* light1,
                     const ModelBase::Unk208* projection);

    // Sets the viewport and the scissor box to the whole screen. The name is unknown.
    void fn_80075DEC();                                         // 0x80075DEC
    void fn_80075F58(int x, int y, int width, int height);      // 0x80075F58: the same for a part of the screen
    void fn_800760BC(int x, int y, int width, int height);      // 0x800760BC: sets the scissor box
    void fn_800760D0();                                         // 0x800760D0: sets it back to the viewport
    static int fn_800760E8(int numVertices, int primitive);     // 0x800760E8: number of primitives
    void fn_80076174(int enable);                               // 0x80076174: vertical filter of the copies
    void fn_800761A8();                                         // 0x800761A8: applies the states that have changed
    void fn_800763C0(int map, const Texture* texture);          // 0x800763C0
    // Loads a texture unless it is already in that map. The name is unknown.
    void fn_800763FC(const GXTexObj* texture, int map);         // 0x800763FC
    void fn_8007642C(int index, const Light* light);            // 0x8007642C: loads a light, with a highlight for 0
    void SetRenderState(StateType type, int value);             // 0x80076760
    void fn_80076A28(const RenderState& state);                 // 0x80076A28: sets all states at once

    void fn_80076BE4(const VertexDescriptor* descriptor);       // 0x80076BE4
    int fn_80076C44(const VertexDescriptor* descriptor);        // 0x80076C44: adds a copy, returns its number
    void fn_80076F88(int index);                                // 0x80076F88: gives it back
    float GetAspect() const;  // 0x80076FF8: corrected for 4:3 and 16:9; the name is in LastWorld_tools.rso

    // Test, function and writing of the depth. Inlined in 0x80065060 to 0x800685E4, the name is descriptive.
    void SetZMode(int test, int function, bool write) {
        SetRenderState(STATE_TYPE_8, test);
        SetRenderState(STATE_TYPE_9, function);
        SetRenderState(STATE_TYPE_10, write);
    }

    // Factors of the blending. Inlined in 0x80234CD8, the name is descriptive.
    void SetBlend(int src, int dst) {
        SetRenderState(STATE_TYPE_4, src);
        SetRenderState(STATE_TYPE_5, dst);
    }

    // Weak functions in the game: small functions inline them, large ones call them. The names are descriptive.
    static GraphicsDevice* GetInstance() { return instance_; }            // 0x803D71C4
    int GetWidth() const { return mWidth; }                               // 0x804A9E84
    int GetHeight() const { return mHeight; }                             // 0x804A9E8C
    int fn_803D71BC() const { return mWidth; }                            // 0x803D71BC, the same again
    int fn_803D71CC() const { return mHeight; }                           // 0x803D71CC, the same again
    void fn_804ABF28(int value) { SetRenderState(STATE_TYPE_3, value); }  // 0x804ABF28

    static GraphicsDevice* instance_;  // 0x8087EEE0

private:
    // The name is in LastWorld_tools.rso, the members are descriptive.
    struct VertexDescriptorHandle {
        VertexDescriptorHandle() : mDescriptor(0), mCount(0) {}

        VertexDescriptor* mDescriptor;  // +0x00: owned
        int mCount;                     // +0x04: number of users
    };

    static void fn_80072BDC();                    // 0x80072BDC: the GPU has reached the end of a frame
    static void fn_80072D74(unsigned long count);  // 0x80072D74: called before a retrace
    static void fn_80072E08(unsigned long count);  // 0x80072E08: called after a retrace
    static GXTexRegion* fn_80076FD4(const GXTexObj* texture, GXTexMapID map);  // 0x80076FD4: asks mTextureCache

    void SetBlendFactors(int src, int dst);  // inlined in 0x80072914, the name is descriptive
    void SetTextureCache(ITextureCacheManager* textureCache);  // inlined in 0x80071E04, the name is descriptive

public:
    GXRenderModeObj mRenderMode;  // +0x00
    int mWidth;                   // +0x3C: size of the frame buffer (0x8049D974)
    int mHeight;                  // +0x40
    int mIsWide;                  // +0x44: 16:9 picture (0x800BE0A0, 0x804A5E40), the name is descriptive
    unsigned int mClearColor;     // +0x48: 0xAARRGGBB (0x800BE3E0)
    unsigned int mClearDepth;     // +0x4C
    GXFifoObj* mFifo;             // +0x50
    unsigned char* mFifoBuffer;   // +0x54
    float mOffsetX;               // +0x58: added to the viewport and the scissor box
    float mOffsetY;               // +0x5C
    int mViewportX;               // +0x60
    int mViewportY;               // +0x64
    int mViewportWidth;           // +0x68
    int mViewportHeight;          // +0x6C
    unsigned char* mFrameBuffers[2];       // +0x70
    unsigned char* mDrawBuffer;            // +0x78: gets the next picture
    unsigned char* mDisplayBuffer;         // +0x7C: is on the screen
    const GXTexObj* mTextures[GX_MAX_TEXMAP];  // +0x80: loaded textures
    const Light* mLights[8];             // +0xA0: loaded lights
    const MaterialChunk* mMaterial;      // +0xC0: arguments of the last call of 0x80074EC8
    int mMaterialFlags;                  // +0xC4
    const ModelBase::Unk208* mProjection;  // +0xC8
    int mUnkCC;                          // +0xCC: a picture stays for two retraces
    RenderState mState;                  // +0xD0
    RenderState mOldState;               // +0xD4: states that GX has
    ChangedStates mChanged;              // +0xD8
    const VertexDescriptor* mDescriptor;     // +0xDC: the last one that was set
    VertexDescriptorHandle mDescriptors[0x100];  // +0xE0
    ITextureCacheManager* mTextureCache;         // +0x8E0: null for the one of GX
    GXTexRegionCallback mOldCallback;            // +0x8E4: the one of GX
};

}  // namespace atn

#endif  // ATN_GRAPHICSDEVICE_H
