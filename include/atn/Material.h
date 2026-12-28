#pragma once
#ifndef ATN_MATERIAL_H
#define ATN_MATERIAL_H

#include "atn/Color.h"

#include <revolution/GX.h>

#include "atn/MindowsFolder.h"
#include "atn/RenderState.h"
#include "atn/SimpleString.h"
#include "atn/Texture.h"
#include "atn/Vector3.h"
#include "boost/function.h"
#include "std/basic_string.h"

namespace atn {

class Material;
class Shader;

// Color that a TEV stage gets from the rasteriser. The name is in LastWorld_tools.rso, assigned by its use; the names
// of the constants are descriptive.
enum TEVRasterOrder {
    TEV_RASTER_ORDER_NONE,
    TEV_RASTER_ORDER_COLOR0,  // the first color channel
    TEV_RASTER_ORDER_COLOR1,
    TEV_RASTER_ORDER_ZERO
};

// TEVStage, TEVStageColor, TEVStageAlpha and TEVStageIndirect are in LastWorld_tools.rso,
// their members are descriptive.
struct TEVStageColor {
    int mIn[4];     // +0x00
    int mKonstSel;  // +0x10
    int mOp;        // +0x14
    int mBias;      // +0x18
    int mScale;     // +0x1C
    int mClamp;     // +0x20
    int mReg;       // +0x24
};

struct TEVStageAlpha {
    int mIn[4];     // +0x00
    int mKonstSel;  // +0x10
    int mOp;        // +0x14
    int mBias;      // +0x18
    int mScale;     // +0x1C
    int mClamp;     // +0x20
    int mReg;       // +0x24
};

struct TEVStageIndirect {
    int mStage;     // +0x00
    int mFormat;    // +0x04
    int mBias;      // +0x08
    int mMatrix;    // +0x0C
    int mWrapS;     // +0x10
    int mWrapT;     // +0x14
    int mAddPrev;   // +0x18
    int mUtcLod;    // +0x1C
    int mAlphaSel;  // +0x20
};

struct TEVStage {
    TEVRasterOrder mRasterOrder;  // +0x00
    int mTexMap;                  // +0x04
    int mTexCoord;                // +0x08
    int mRasSwap;                 // +0x0C
    int mTexSwap;                 // +0x10
    TEVStageColor mColor;         // +0x14
    TEVStageAlpha mAlpha;         // +0x3C
    TEVStageIndirect mIndirect;   // +0x64
};

// The parts of a MaterialChunk. The names of these six types, of TEVRasterOrder and of TexMatrixMappingType are in
// LastWorld_tools.rso, assigned by elimination: it has one MaterialXxx for each kind of record. The names of the
// members and of the constants are descriptive.
//
// Arguments of GXSetChanCtrl.
struct MaterialChannelCtrl {
    // Inferred from the registers of 0x8009C508, the only user; the name is descriptive.
    bool IsAlpha() const {
        switch (mChannel) {
        case GX_ALPHA0:
        case GX_ALPHA1:
            return true;
        default:
            return false;
        }
    }

    GXChannelID mChannel;  // +0x00
    int mIsLit;            // +0x04
    int mAmbSrc;           // +0x08: Material::mAmbSrc and mSpecAmbSrc (0x800C4D00)
    int mMatSrc;           // +0x0C: Material::mMatSrc and mSpecSrc (0x800C4CE0)
    int mDiffuse;          // +0x10: GXDiffuseFn
    int mAttenuation;      // +0x14: 0 if the light does not attenuate
};

// Settings of a texture object, one per texture.
struct MaterialTextureMap {
    unsigned char mUnk00[0x1C];  // +0x00, never used
    int mWrapS;                  // +0x1C
    int mWrapT;                  // +0x20
    unsigned char mUnk24[4];     // +0x24, never used
    int mMinFilter;              // +0x28
    int mMagFilter;              // +0x2C
};

// Arguments of GXSetTexCoordGen2.
struct MaterialTextureCoord {
    int mUnk00[4];  // +0x00, never used
    int mType;      // +0x10
    int mSource;    // +0x14
    int mMatrix;    // +0x18
};

// Kinds of texture coordinates (0x800D5F68).
enum TexMatrixMappingType {
    TEX_MATRIX_MAPPING_MODEL,        // coordinates of the model
    TEX_MATRIX_MAPPING_ENVIRONMENT,  // environment on the screen
    TEX_MATRIX_MAPPING_LIGHT,        // along the first light of the scene
    TEX_MATRIX_MAPPING_HALF_VECTOR,  // halfway between this light and the view
    TEX_MATRIX_MAPPING_CAMERA        // projection of a camera
};

// Where the texture matrix comes from and what it does.
struct MaterialTextureMatrix {
    int mUnk00[4];                      // +0x00, never used
    TexMatrixMappingType mMappingType;  // +0x10
    int mCameraNo;                      // +0x14: for TEX_MATRIX_MAPPING_CAMERA: > 0 one of the other cameras
    int mUnk18;                         // +0x18: passed to RenderManager::GetTextureMatrix, which does not use it
    float mScaleX;                      // +0x1C
    float mScaleY;                      // +0x20
    float mRotate;                      // +0x24
    float mTransX;                      // +0x28
    float mTransY;                      // +0x2C
};

// Matrix of an indirect texture.
struct MaterialIndirectMatrix {
    float mScaleX;  // +0x00
    float mScaleY;  // +0x04
    float mRotate;  // +0x08
    float mTransX;  // +0x0C
    float mTransY;  // +0x10
};

// Arguments of GXSetIndTexOrder and GXSetIndTexCoordScale.
struct MaterialIndirectStage {
    int mTexture;   // +0x00
    int mTexCoord;  // +0x04
    int mScaleS;    // +0x08
    int mScaleT;    // +0x0C
};

// Description of a material in a model file, with the texture transforms as the exporter wrote them. The names are
// descriptive; only the members used so far are listed.
class MaterialChunk {
public:
    struct SwapTable {
        unsigned char r;  // +0x00
        unsigned char g;  // +0x01
        unsigned char b;  // +0x02
        unsigned char a;  // +0x03
    };

    // Color of a TEV register, 0 to 255 each.
    struct RegColor {
        int r;  // +0x00
        int g;  // +0x04
        int b;  // +0x08
        int a;  // +0x0C
    };

    unsigned char mUnk000[0x10];             // +0x000, never used
    const char* mName;                       // +0x010
    GXColor mMatColor;                       // +0x014: Material::mMatColor (0x800C4B24)
    GXColor mAmbColor;                       // +0x018: Material::mAmbColor
    GXColor mSpecColor;                      // +0x01C: Material::mSpecColor
    GXColor mSpecAmbColor;                   // +0x020: ambient color of the second channel (0x8009BF3C)
    RegColor mRegColors[3];                  // +0x024 (0x800C4B94)
    GXColor mKonstColor0;                    // +0x054: first constant color, r and g come from the material
                                             // (0x8009BF3C)
    unsigned char mUnk058[8];                // +0x058, never used
    GXColor mKonstColor;                     // +0x060
    int mCullMode;                           // +0x064: 2 if the back is not drawn (0x800C4C44)
    unsigned char mUnk068[0xC];              // +0x068, never used
    int mBlendEnabled;                       // +0x074: blending like mBlendMode 1
    int mUnk078;                             // +0x078, never used
    int mFogNo;                              // +0x07C: -1 without fog (0x800C4C28)
    int mChannelNum;                         // +0x080: twice the number that GX gets
    MaterialChannelCtrl mChannels[4];        // +0x084 (0x8009C508)
    int mTexMapNum;                          // +0x0E4
    MaterialTextureMap** mTexMaps;           // +0x0E8: one per texture
    int mTexCoordNum;                        // +0x0EC
    MaterialTextureCoord** mTexCoords;       // +0x0F0
    int mTexMatrixNum;                       // +0x0F4 (0x80471408)
    MaterialTextureMatrix** mTexMatrices;    // +0x0F8: one per texture
    int mIndMatrixNum;                       // +0x0FC (0x8009C84C)
    MaterialIndirectMatrix mIndMatrices[3];  // +0x100
    int mIndCount;                           // +0x13C
    MaterialIndirectStage mIndStages[4];     // +0x140
    SwapTable mSwapTables[4];                // +0x180
    int mStageNum;                           // +0x190
    TEVStage mStages[16];                    // +0x194
    int mAlphaFunc;                          // +0xA14
    int mAlphaRef;                           // +0xA18
    unsigned char mUnkA1C[0xC];              // +0xA1C, never used
    int mDepthTest;                          // +0xA28
    int mDepthFunc;                          // +0xA2C
    int mDepthWrite;                         // +0xA30
    unsigned char mUnkA34[4];                // +0xA34, never used
    int mBlendMode;                          // +0xA38: 1 for blending
    int mBlendSrc;                           // +0xA3C
    int mBlendDst;                           // +0xA40
    unsigned char mUnkA44[4];                // +0xA44, never used
    int mTextureNameNum;                     // +0xA48 (0x80471494)
    const char** mTextureNames;              // +0xA4C
};

// Kinds of textures; an enum in 0x800C4444. The name is in LastWorld_tools.rso. The constants are
// named after the texts in Material.cpp.
enum TextureType {
    TEXTURE_TYPE_NONE = -1,
    TEXTURE_TYPE_COLOR1,
    TEXTURE_TYPE_COLOR2,
    TEXTURE_TYPE_COLOR3,
    TEXTURE_TYPE_ALPHA1,
    TEXTURE_TYPE_ALPHA2,
    TEXTURE_TYPE_SPEC1,
    TEXTURE_TYPE_SPEC_PROJ1,
    TEXTURE_TYPE_DIFFUSE_PROJ1,
    TEXTURE_TYPE_EMBOSS1,
    TEXTURE_TYPE_EMBOSS2,
    TEXTURE_TYPE_AMBIENT_MAP1,
    TEXTURE_TYPE_LIGHT_MAP1,
    TEXTURE_TYPE_ENVIRONMENT1,
    TEXTURE_TYPE_LIGHT_SURROUND1,
    TEXTURE_TYPE_LIGHT_SURROUND2,
    TEXTURE_TYPE_WATER_PROJ1,
    TEXTURE_TYPE_WATER_PROJ2,
    TEXTURE_TYPE_WATER_EMBOSS1,
    TEXTURE_TYPE_WATER_EMBOSS2,
    TEXTURE_TYPE_SLIME_EDGE1,
    TEXTURE_TYPE_REFLECT1,
    TEXTURE_TYPE_FRAME_BUFFER1,
    TEXTURE_TYPE_OUTLINE_MASK1,
};

// One texture of a material, sizeof 0x18. The class name is in LastWorld_tools.rso; the member names
// are descriptive.
class MaterialTexture {
public:
    // Default values of TextureParam, separate constants in the game (0x80880B88).
    static const float SCALE_X;
    static const float SCALE_Y;
    static const float ROTATE;
    static const float TRANS_X;
    static const float TRANS_Y;

    // Transform of the texture, sizeof 0x14. The name is in LastWorld_tools.rso, assigned by
    // elimination.
    struct TextureParam {
        TextureParam() : mScaleX(SCALE_X), mScaleY(SCALE_Y), mRotate(ROTATE), mTransX(TRANS_X), mTransY(TRANS_Y) {}
        ~TextureParam() {}

        float mScaleX;  // +0x00
        float mScaleY;  // +0x04
        float mRotate;  // +0x08
        float mTransX;  // +0x0C
        float mTransY;  // +0x10
    };

    // 0x8007E9EC, for the arrays.
    MaterialTexture()
        : mTexture(0), mTransform(0), mIndTransform(0), mType(-1), mOwnsTexture(0), mWrapS(0), mWrapT(0), mMinFilter(1),
          mMagFilter(1) {}
    explicit MaterialTexture(int type);  // 0x8007AA30
    MaterialTexture(const MaterialTexture& other)
        : mTexture(0), mTransform(0), mIndTransform(0), mOwnsTexture(0), mWrapS(0), mWrapT(0) {
        *this = other;
    }
    ~MaterialTexture();  // 0x8007AA64
    MaterialTexture& operator=(const MaterialTexture& other);
    TextureType GetType() const { return (TextureType)mType; }
    // For the sort in 0x8007C46C, the textures of a material are in the order of their types.
    bool operator<(const MaterialTexture& other) const { return mType < other.mType; }

    // 0x8007AB38, name descriptive: takes everything but the texture
    void InitFromChunk(const MaterialChunk* chunk, int index);
    // 0x8007B078, name descriptive: number of a texture type, -1 for none
    static TextureType FindType(const char* name);
    // 0x8007B100, name descriptive: gives wrap mode and filter to the texture
    void UpdateTexObj();
    // 0x8007B260, name descriptive: reads a text file
    const char* ReadText(const char* file, Material* material, const char* text);
    void LoadTexture(const char* name, int wait);  // 0x8007C018, name descriptive: loads a texture
    static void OnChange(void* listener, void* value);  // 0x8007C0D4, name descriptive: callback of the debug menu

    void AddMindows(MindowsFolder* parent);  // inlined in 0x800816B4, the name is descriptive

    float GetScaleX() const { return mTransform != 0 ? mTransform->mScaleX : SCALE_X; }
    float GetScaleY() const { return mTransform != 0 ? mTransform->mScaleY : SCALE_Y; }
    float GetRotate() const { return mTransform != 0 ? mTransform->mRotate : ROTATE; }
    float GetTransX() const { return mTransform != 0 ? mTransform->mTransX : TRANS_X; }
    float GetTransY() const { return mTransform != 0 ? mTransform->mTransY : TRANS_Y; }
    float GetIndScaleX() const { return mIndTransform != 0 ? mIndTransform->mScaleX : SCALE_X; }
    float GetIndScaleY() const { return mIndTransform != 0 ? mIndTransform->mScaleY : SCALE_Y; }
    float GetIndRotate() const { return mIndTransform != 0 ? mIndTransform->mRotate : ROTATE; }
    float GetIndTransX() const { return mIndTransform != 0 ? mIndTransform->mTransX : TRANS_X; }
    float GetIndTransY() const { return mIndTransform != 0 ? mIndTransform->mTransY : TRANS_Y; }

    // They exist only if something sets them. The names are descriptive.
    void CreateTransform() {
        if (mTransform == 0) {
            mTransform = new (MEMORY_TAG_6, "", "", 0) TextureParam;
        }
    }
    void CreateIndTransform() {
        if (mIndTransform == 0) {
            mIndTransform = new (MEMORY_TAG_6, "", "", 0) TextureParam;
        }
    }
    void SetScaleX(float value) {
        CreateTransform();
        mTransform->mScaleX = value;
    }
    void SetScaleY(float value) {
        CreateTransform();
        mTransform->mScaleY = value;
    }
    void SetRotate(float value) {
        CreateTransform();
        mTransform->mRotate = value;
    }
    void SetTransX(float value) {
        CreateTransform();
        mTransform->mTransX = value;
    }
    void SetTransY(float value) {
        CreateTransform();
        mTransform->mTransY = value;
    }
    void SetIndScaleX(float value) {
        CreateIndTransform();
        mIndTransform->mScaleX = value;
    }
    void SetIndScaleY(float value) {
        CreateIndTransform();
        mIndTransform->mScaleY = value;
    }
    void SetIndRotate(float value) {
        CreateIndTransform();
        mIndTransform->mRotate = value;
    }
    void SetIndTransX(float value) {
        CreateIndTransform();
        mIndTransform->mTransX = value;
    }
    void SetIndTransY(float value) {
        CreateIndTransform();
        mIndTransform->mTransY = value;
    }

    void DeleteTransforms() {
        if (mTransform != 0) {
            delete mTransform;
            mTransform = 0;
        }
        if (mIndTransform != 0) {
            delete mIndTransform;
            mIndTransform = 0;
        }
    }
    Texture* GetTexture() const { return mTexture; }  // inlined in 0x8009D1A4, name in LastWorld_tools.rso
    void DeleteTexture() {
        if (mOwnsTexture != 0 && mTexture != 0) {
            delete mTexture;
            mOwnsTexture = 0;
            mTexture = 0;
        }
    }
    void SetTexture(Texture* texture) {
        DeleteTexture();
        mTexture = texture;
    }
    // Everything but the texture. The name is descriptive; inlined in 0x80080584.
    void CopyData(const MaterialTexture& other) {
        mName = other.mName;
        mType = other.mType;
        CopyTransforms(other);
        mWrapS = other.mWrapS;
        mWrapT = other.mWrapT;
        mMinFilter = other.mMinFilter;
        mMagFilter = other.mMagFilter;
    }
    // Deletes both transforms and copies those of the other one.
    void CopyTransforms(const MaterialTexture& other);

    SimpleStringBase<char, 0> mName;  // +0x00
    Texture* mTexture;                // +0x04
    TextureParam* mTransform;         // +0x08
    TextureParam* mIndTransform;      // +0x0C
    signed char mType;                // +0x10: index of a texture type name
    unsigned char mOwnsTexture;       // +0x11
    signed char mWrapS;               // +0x12
    signed char mWrapT;               // +0x13
    signed char mMinFilter;           // +0x14
    signed char mMagFilter;           // +0x15
};

// Weak at 0x80316FC0, inlined in 0x80094958 and in the enemies; the name is descriptive.
inline GXColor ToGXColor(const Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

// sizeof 0x54, from a model file or from a text file. GetNumTextures and GetTexture are in LastWorld_tools.rso; the
// member names are descriptive.
class Material {
public:
    // Bits of mPass. Names descriptive, from UpdatePass.
    enum { PASS_OPAQUE = 1, PASS_TRANSPARENT = 2, PASS_FRAME_BUFFER = 4, PASS_REFLECT = 8 };
    // Bits of mFlags. The first is set for the text "Project" of "Shadow", the second for the modes with "ZPrePass".
    enum { FLAG_PROJECT_SHADOW = 1, FLAG_Z_PRE_PASS = 2 };
    // Values of mMode. Names from the texts of MODE_NAMES in Material.cpp, in this order.
    enum {
        MODE_CUSTOM = 0, MODE_OPACITY = 1, MODE_OPACITY_NO_Z = 2, MODE_SEMI = 3, MODE_SEMI_Z_PRE_PASS = 4,
        MODE_SEMI_Z = 5, MODE_SEMI_PICK_OUT = 6, MODE_SEMI_PICK_OUT_Z_PRE_PASS = 7, MODE_PICK_OUT = 8,
        MODE_MULTIPLY = 9, MODE_SCREEN = 10, MODE_SUBTRACT = 11, MODE_SUBTRACT2 = 12, MODE_ADD = 13
    };
    // Color channel that each component comes from. The name is in LastWorld_tools.rso,
    // assigned by elimination.
    struct ColorSwapParams {
        ColorSwapParams() : r(0), g(1), b(2), a(3) {}

        unsigned char r;  // +0x00
        unsigned char g;  // +0x01
        unsigned char b;  // +0x02
        unsigned char a;  // +0x03
    };

    // Moves the matrices of a texture, sizeof 0x54. The name is in LastWorld_tools.rso, those of the
    // members are descriptive.
    struct MaterialAnimation {
        MaterialAnimation();  // 0x8007C0D8

        int mType;                   // +0x00: of the texture
        MaterialTexture* mTexture;   // +0x04
        float mScaleX;               // +0x08
        float mScaleY;               // +0x0C
        float mRotate;               // +0x10
        float mTransX;               // +0x14: per frame, like the others
        float mTransY;               // +0x18
        float mIndScaleX;            // +0x1C
        float mIndScaleY;            // +0x20
        float mIndRotate;            // +0x24
        float mIndTransX;            // +0x28
        float mIndTransY;            // +0x2C
        Vector3 mWaveX;              // +0x30: a sine that is added, amplitude, frequency and phase
        Vector3 mWaveY;              // +0x3C
        float mTimeX;                // +0x48
        float mTimeY;                // +0x4C
        unsigned char mHasInd : 1;   // +0x50
        unsigned char mHasWave : 1;  //
    };

    // Values of mLighting; an enumeration by the code of 0x8007C46C, the names are descriptive.
    enum Lighting {
        LIGHTING_SHADER = -1,  // as in the shader
        LIGHTING_OFF = 0,
        LIGHTING_SPECULAR = 2,  // only for the channels with a specular attenuation
        LIGHTING_ON = 3
    };

    // Index of mRegColor, "RegColor1" to "RegColor3" in the text file; an enumeration by the code of 0x8007C46C, the
    // names are descriptive.
    enum RegColorNo { REG_COLOR_1, REG_COLOR_2, REG_COLOR_3 };

    explicit Material(Shader* shader);  // 0x8007C144
    ~Material();                                // 0x8007C3F8

    unsigned int GetNameCrc() const { return mNameCrc; }     // 0x804AC3D0, name descriptive
    GXColor GetMatColor() const { return mMatColor; }           // 0x8000DD98
    void SetMatColor(const GXColor& color) { mMatColor = color; }  // 0x80316F9C
    GXColor GetAmbColor() const { return mAmbColor; }
    GXColor GetSpecColor() const { return mSpecColor; }
    void SetAmbColor(const GXColor& color) { mAmbColor = color; }
    void SetSpecColor(const GXColor& color) { mSpecColor = color; }
    int IsAlphaTest() const { return mState.mAlphaTest; }  // name descriptive, like the next one
    int IsBlend() const { return mState.mBlend; }
    int IsCullBack() const { return mState.mCullBack; }  // inlined in 0x8009BF3C
    // Bits of mFlags, inlined in 0x80094BD8.
    int TestFlags(int flags) const { return mFlags & flags; }
    void SetFlags(int flags) { mFlags |= flags; }
    void ClearFlags(int flags) { mFlags = mFlags & ~flags; }
    bool HasTexture(int type) const { return GetTextureByType(type) != 0; }  // inlined in 0x8008C850, name descriptive
    int GetNumTextures() const { return mTextureNum; }
    MaterialTexture* GetTexture(int index) const { return &mTextures[index]; }
    ColorSwapParams GetColorSwap() const { return mColorSwap; }
    void SetColorSwap(ColorSwapParams colorSwap) { mColorSwap = colorSwap; }

    // 0x8007C46C, name descriptive: reads a text file
    const char* ReadText(const char* file, const char* text, int size);
    void SetPixelMode(int mode);                     // 0x8007FAF0, name descriptive: sets the pixel engine mode
    void InitFromChunk(const MaterialChunk* chunk);  // 0x8007FE5C, name descriptive: the same from a model file
    void UpdateAnimations(float time);               // 0x80080048, name descriptive: plays the animations
    // 0x800804D0, name descriptive: number of the texture with this type, or -1
    int GetTextureNo(int type) const;
    MaterialTexture* GetTextureByType(int type) const;  // 0x80080528, name descriptive: the texture itself, or 0
    void CopyParams(const Material* other);         // 0x80080584, name descriptive: copies everything but the textures
    void SetTextureNames(const MaterialChunk* chunk);  // 0x80080B34, name descriptive: takes the names of the textures
    // 0x80080C20, name descriptive: loads the textures, unless the function has them already.
    void LoadTextures(const std::string& path, const boost::function<Texture*(const std::string&)>& find);
    // 0x80081080, name descriptive: adds the kinds of textures to the shader name
    void AddShaderSuffix(char* shader);
    void SetTextureTrans(float x, float y);         // 0x80081514, name descriptive: moves all textures
    unsigned int IsTransparent() const;             // 0x800816A8, name descriptive: is it transparent
    void AddMindows(MindowsFolder* parent, const char* name);  // 0x800816B4, name descriptive: adds the debug menu
    static void OnChangeParam(void* listener, void* value);  // 0x80081BCC, name descriptive: does nothing
    void UpdateTextures();  // 0x80081BD0, name descriptive: updates all textures
    // 0x80081C34, name descriptive: file with the texture of this type, 0 for none
    static const char* GetSystemTextureFile(int type);
    void UpdatePass();                         // 0x80081D00, name descriptive: updates mPass

private:
    MaterialTexture* FindTexture(int type) {
        for (int i = 0; i < mTextureNum; i++) {
            if (mTextures[i].GetType() == type) {
                return &mTextures[i];
            }
        }
        return 0;
    }
    void SetAlphaTest(int func, int ref) {
        mState.mAlphaTest = 1;
        mState.mAlphaRef = ref;
        mState.mAlphaFunc = func;
    }
    void SetBlend(int src, int dst) {
        mState.mBlend = 1;
        mState.mBlendSrc = src;
        mState.mBlendDst = dst;
    }
    void SetCullBack(int cull) { mState.mCullBack = cull != 0; }
    void SetDepth(int test, int func, int write) {
        mState.mDepthTest = test;
        mState.mDepthFunc = func;
        mState.mDepthWrite = write;
    }

public:
    unsigned int mNameCrc;    // +0x00, of the name (0x80093D98)
    unsigned int mShaderCrc;  // +0x04
    Shader* GetShader() const { return mShader; }  // seen in 0x8009C688, 0x8009C84C
    Shader* mShader;                 // +0x08
    MaterialTexture* mTextures;      // +0x0C: owned, sorted by type
    MaterialAnimation* mAnimations;  // +0x10: owned
    StateBlock mState;               // +0x14
    GXColor mMatColor;               // +0x18
    GXColor mAmbColor;               // +0x1C, third color of 0x80094958
    GXColor mSpecColor;              // +0x20, second color of 0x80094958
    GXColor mRegColor[3];            // +0x24
    float mSpecPower;                // +0x30
    int mBrightness;                 // +0x34: 0 to 3
    ColorSwapParams mColorSwap;      // +0x38
    int mReflectivity;               // +0x3C
    int mUnk40;                      // +0x40: always 0, green of the first constant color
    int mSortPriority;               // +0x44, highest bits of the sort key (0x800BC438)
    unsigned char mFlags;            // +0x48: 1 for a projected shadow, 2 for a depth pass before the drawing
    unsigned char mPass;             // +0x49: 1 opaque, 2 transparent, 4 needs the frame buffer, 8 reflection
    unsigned char mTextureNum;       // +0x4A
    unsigned char mAnimationNum;     // +0x4B
    signed char mLighting;           // +0x4C, Lighting
    signed char mMode;               // +0x4D: index of a pixel engine mode name
    signed char mMatSrc;             // +0x4E: 1 for the vertex color
    signed char mSpecSrc;            // +0x4F
    signed char mAmbSrc;             // +0x50
    signed char mSpecAmbSrc;         // +0x51, the same as mAmbSrc for the second channel
};

// Weak at 0x8000DD14, name unknown.
inline Color fn_8000DD14(const GXColor& color) {
    Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

}  // namespace atn

#endif  // ATN_MATERIAL_H
