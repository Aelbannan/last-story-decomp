#pragma once
#ifndef ATN_MODELBASE_H
#define ATN_MODELBASE_H

#include "MemoryTag.h"
#include "atn/CompositeIntensityTintMulti.h"
#include "atn/AABB.h"
#include "atn/AABBTree.h"
#include "atn/Camera.h"
#include "atn/Color.h"
#include "atn/CompositedTextureHandle.h"
#include "atn/IRender.h"
#include "atn/LH_Material.h"
#include "atn/LH_Model.h"
#include "atn/Matrix3x4.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsScopePtr.h"
#include "atn/ModelChunk.h"
#include "atn/ModelMaterialSet.h"
#include "atn/ModelNodeVariation.h"
#include "atn/Shader.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/Sphere.h"
#include "atn/Texture.h"
#include "atn/Vector3.h"
#include "boost/function.h"
#include <boost/scoped_ptr.hpp>
#include "std/basic_string.h"

namespace atn {

class CoverageMap;
class CompositeIntensityTintMulti;
class ModelInstance;
class MotionBuffer;
class Scene;
class Vector2;
struct ModelNodeCallbackContext;

// Texture that is projected onto a model. Copied by 0x80095F10, sizeof 0x1FC (0x801368A8). The name is in
// LastWorld_tools.rso, only as the argument of the same boost::scoped_ptr that ModelBase has.
class TextureProjectEffect {
public:
    TextureProjectEffect() : mUnk00(0) {}

    int mUnk00;      // +0x00
    const Texture* mUnk04;  // +0x04, not set by the constructor
    Camera mCamera;  // +0x08
};

// Drawable model without motions, sizeof 0x214 (allocated at 0x8043F028).
// Vtable 0x807788D0, constructor 0x8008A4E0, destructor 0x8008A76C.
// Member names without a source in their comment are descriptive.
class ModelBase : public IRender {
public:
    typedef boost::function<void(Matrix3x4*, const NodeChunk&, const ModelNodeCallbackContext&)> NodeCallback;

    // The type name is in LastWorld_tools.rso, the names of the flags are unknown.
    enum ATTRIBUTE_FLAG {
        ATTRIBUTE_1 = 0x1,
        ATTRIBUTE_2 = 0x2,
        ATTRIBUTE_4 = 0x4,
        ATTRIBUTE_8 = 0x8,
        ATTRIBUTE_10 = 0x10,
        ATTRIBUTE_20 = 0x20,
        ATTRIBUTE_40 = 0x40,
        ATTRIBUTE_80 = 0x80,
        ATTRIBUTE_100 = 0x100,
        ATTRIBUTE_200 = 0x200,
        ATTRIBUTE_400 = 0x400,
        ATTRIBUTE_800 = 0x800,
        ATTRIBUTE_1000 = 0x1000,
        ATTRIBUTE_2000 = 0x2000,
        ATTRIBUTE_4000 = 0x4000,
        ATTRIBUTE_8000 = 0x8000,
        ATTRIBUTE_10000 = 0x10000,
        ATTRIBUTE_20000 = 0x20000,
        ATTRIBUTE_40000 = 0x40000,
        ATTRIBUTE_80000 = 0x80000,
        ATTRIBUTE_100000 = 0x100000,
        ATTRIBUTE_200000 = 0x200000,
        ATTRIBUTE_400000 = 0x400000,
        ATTRIBUTE_800000 = 0x800000,
        ATTRIBUTE_1000000 = 0x1000000,
        ATTRIBUTE_2000000 = 0x2000000,
    };

    // One level of detail, sizeof 0x18.
    class Lod {
    public:
        Lod();   // 0x80089C28
        ~Lod();  // 0x80089CE4

        // Inlined in 0x80092EC8 and 0x80092F1C, the name is descriptive.
        void LoadRequest(const char* name, float distance) {
            mHandle.VFunc01(name);
            mDistance = distance;
            mChunk = 0;
        }

        LH_Model mHandle;        // +0x00
        ModelChunk* mChunk;      // +0x08: null until the file is loaded
        float mDistance;         // +0x0C: set by 0x80092F1C
        SimpleArray<int> mNodeRemap;  // +0x10: node remap table
    };

    // Texture that is composed for this model, sizeof 0x18 (allocated in 0x80095750). The name is unknown.
    struct TextureOverride {
        std::string mName;                         // +0x00: texture of the material that it replaces
        unsigned int mNameCrc;                     // +0x0C
        CompositeIntensityTintMulti* mCompositor;  // +0x10: owned, null once the texture is ready
        CompositedTextureHandle mHandle;           // +0x14
    };

    typedef atn::SwapParamPack SwapParamPack;

    // What the model is drawn with: its matrix, those of the nodes, the color and the level of detail. Built by its own
    // inline constructor, which sets the matrix to identity. 0x80091684 reads the number of the level of detail through
    // a pointer to it. The name is descriptive.
    struct Pose {
        Pose() {
            mMtx.SetIdentity();
            mLodNo = 0;
            mColor.Set(1.0f, 1.0f, 1.0f, 1.0f);
        }

        // Null if there is no such node. The index by reference is needed by 0x8033EF90 (const, by name)
        // and by 0x8043C508 (non-const, by number).
        // Follows the public decompilation of the European version (TheSoraHD/TheLastStoryDecomp, CC0).
        const Matrix3x4* GetNodeMatrix(const int& nodeNo) const { return nodeNo < 0 ? 0 : &mNodeMtx[nodeNo]; }
        Matrix3x4* GetNodeMatrix(const int& nodeNo) { return nodeNo < 0 ? 0 : &mNodeMtx[nodeNo]; }

        Matrix3x4 mMtx;                  // +0x00
        SimpleArray<Matrix3x4> mNodeMtx; // +0x30: one matrix per node (0x8008C950)
        Color mColor;                    // +0x38
        int mLodNo;                      // +0x48
    };

    ModelBase(unsigned int attributes = 9);  // the default argument is seen at 0x803165E4, which constructs an array
    virtual ~ModelBase();                          // slot 0, 0x8008A76C
    virtual int VFunc01() { return 0; }            // slot 1, 0x80099F68
    virtual void Render(RenderManager* pParam);      // slot 2, 0x8008E304
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box);  // slot 3, 0x8008FA24
    virtual void VFunc04(RenderManager* pParam);     // slot 4, 0x8008D6C0
    virtual void VFunc05();                        // slot 5, 0x800902BC
    virtual int VFunc06();                         // slot 6, 0x8008B96C: returns 0; Model: is a motion loading
    virtual void VFunc07();                        // slot 7, 0x8008B974: empty; Model: allocates motion buffers

    // Out of line at 0x80551D94.
    Matrix3x4* GetNodeMtx(unsigned int nodeId) {
        return mPose.GetNodeMatrix(GetNodeNoByCrc(nodeId, 0));
    }

    // Out of line at 0x80012C3C, the name is descriptive.
    const Matrix3x4* GetNodeMatrixByCrc(unsigned int nodeId) const {
        return mPose.GetNodeMatrix(GetNodeNoByCrc(nodeId, 0));
    }

    void SetUnk200(AABBTree::Handle handle) { mTreeHandle = handle; }  // inlined in 0x8049C688, name unknown

    void LoadRequest(const char* name, const char* arg1);  // 0x8008AD4C
    const char* GetName() const;         // 0x8008B130: the name of the loaded file, that of mLod[0].mHandle
    unsigned int fn_8008B138() const;    // 0x8008B138: the CRC of this name
    // Calculates the node matrices from the motion buffer, which may be null. The callback is called
    // for every node when its matrix is written.
    void CalcMatrixStack(const MotionBuffer* buffer, NodeCallback callback);  // 0x800902C0
    int IsLoading();                                        // 0x8008B140
    int GetNodeNoByName(const char* name, int lodNo) const;  // 0x80092814, -1 if there is none
    void LoadTextures();  // inlined in 0x8008B978, the name is descriptive
    int GetNodeNoByCrc(unsigned int crc, int lodNo) const;   // 0x800928B0, name descriptive: the same by CRC
    void SetNodeVisible(const char* name, int visible);      // 0x8009373C
    void fn_800937E8(unsigned int crc, int visible);         // 0x800937E8: the same by CRC
    void ClearNodeVisible(const char* name);                 // 0x80093B88: makes the node visible again
    void fn_80093C20(unsigned int crc);                      // 0x80093C20: the same by CRC
    int GetNodeVisible(const char* name) const;              // 0x80093C8C: 1 if there is no such node
    int fn_80093D28(unsigned int crc) const;                 // 0x80093D28: the same by CRC
    void SetMaterialVisible(const char* name, int visible);  // 0x80093D98
    void fn_80093E30(unsigned int crc, int visible);         // 0x80093E30: the same by CRC
    void fn_80093EEC(int visible);                           // 0x80093EEC: all materials
    int fn_8009290C(unsigned int crc) const;                 // 0x8009290C: index of the material, -1 if there is none
    void AddCallbackNode(const char* nodeName);  // 0x80091CFC, name descriptive: the callback is called for this node
    // Weak at 0x800F29D0. The name is descriptive.
    void SetNodeCallback(NodeCallback callback) { mNodeCallback = callback; }
    // Material whose name has this CRC in mMaterialSet, null if there is none. The name is descriptive.
    Material* FindMaterial(const char* name) const;  // 0x80092954
    // The same by CRC.
    Material* FindMaterialByCrc(unsigned int crc) const;    // 0x800929C0, name descriptive
    int IsMaterialVisible(unsigned int crc) const;          // 0x80093E90
    ModelChunk* GetChunk() const { return mLod[0].mChunk; }  // 0x8000DD04, name descriptive
    int GetNodeNum() const { return mLod[0].mChunk->mNodeCount; }  // inlined in 0x804003E0; the name is descriptive
    // Adds a level of detail that is used from this distance on.
    void AddLod(const char* name, const char* arg1, float distance);  // 0x80092F1C, name descriptive
    // Uses this scene instead of the RenderManager's. Inlined in 0x803ED9B0, for example; the name is descriptive.
    void SetScene(Scene* scene) {
        mAttributes |= 0x10000;
        mScene = scene;
    }
    // The scene it is drawn in. Inlined in 0x80565F38 and 0x80147240, for example; the name is descriptive.
    Scene* GetScene() const { return mScene == 0 ? RenderManager::Order()->fn_804923AC() : mScene; }
    void fn_80094BD8(int a);                                 // 0x80094BD8: changes the materials, 4 or 1

    // One node, a part of the tree or all nodes with the same parent: 0x8009385C, 0x80093A1C.
    void fn_8009385C(unsigned int crc, int visible, int children, int siblings);
    void fn_80093A1C(int nodeNo, int visible, int children, int siblings);
    void SetNodeVariation(const char* name, const Vector3& a, const Vector3& b, const Vector3& c, unsigned int d);  // 0x80093F1C
    void fn_80093F58(const ModelNodeVariation& variation);     // 0x80093F58: adds it or replaces the one of the node
    void fn_80094420(const SimpleVector<ModelNodeVariation>& variations);  // 0x80094420: replaces all
    void fn_80094778(const char* name);                        // 0x80094778: removes the one of the node
    void ClearNodeVariationAll();                              // only inlined in 0x80094420
    const ModelNodeVariation* GetNodeVariation(const char* name) const;  // 0x800948F0: null if there is none
    // 0x80094958, name descriptive: colors of all materials with this name
    void SetMaterialColor(const char* name, const Color& a, const Color& b, const Color& c);
    Material* GetMaterialVariation(const char* name) const;    // 0x80094B6C

    void fn_8008AA90();                                        // 0x8008AA90: frees everything
    void fn_8008B978(int skipTextures);                        // 0x8008B978: loads the textures unless they are skipped
    void fn_8008BD10();                                        // 0x8008BD10: creates the materials
    void fn_8008C62C(int lodNo);                               // 0x8008C62C: assigns the materials of a level of detail
    void fn_8008C828(ModelMaterialSet* set);                   // 0x8008C828: sets mCurrentMaterialSet
    void fn_8008C850(const ModelMaterialSet* set);             // 0x8008C850: sets the attributes for the materials
    void fn_8008C950();                                        // 0x8008C950: creates the buffers for the nodes
    void fn_8008D78C(RenderManager* pParam);                   // 0x8008D78C: is it visible for the camera
    void fn_8008E818(RenderManager* pParam);                   // 0x8008E818: draws it
    // 0x8008EEDC: adds the visible nodes to the box
    void fn_8008EEDC(const NodeChunk* node, const Matrix3x4* matrix, const Frustum* frustum, AABB* box);
    void fn_8009076C(const Matrix3x4& matrix);                 // 0x8009076C: moves all node matrices
    void fn_80091684(const Matrix3x4& view, const int* remap);  // 0x80091684: calculates mDrawMtx
    void fn_80091A90(const Matrix3x4& view);                   // 0x80091A90: the same if the view has changed
    void fn_80091C10(const ModelBase& model, const int* nodes, int identity);  // 0x80091C10: copies the node matrices
    void AddCallbackNodeByCrc(unsigned int crc);               // 0x800920B8, name descriptive: the same by CRC
    void fn_80092A00(float alpha);                             // 0x80092A00: sets the alpha of all materials
    void UpdateLod();                                          // 0x80092A4C, name descriptive: selects the level of detail
    void fn_80092EC8(const char* name);                        // 0x80092EC8: loads the model for the shadow
    void fn_80092F90();                                        // 0x80092F90: removes all but the first level of detail
    void fn_80093014(int keepFirst);                           // 0x80093014: loads the levels of detail again
    void fn_8009303C();                                        // 0x8009303C: takes over the loaded files
    void fn_80093158(Lod* lod);                                // 0x80093158: builds the node remap table
    void fn_80094D88(int mode, int a, int b, int c, int d);    // 0x80094D88: changes the materials
    void fn_80094E2C(int a);                                   // 0x80094E2C: sets mUnk34 of all materials
    void fn_80094F14(float a, float b);                        // 0x80094F14: for all materials
    // The next four are removed by the linker, see Model.cpp.
    ModelMaterialSet* CreateOutlineMaterialSet(const char* shaderName) const;
    void SetOutline(const Color& color);
    void AddAttributesToMindows(MindowsFolder* parent);  // name from LastWorld_tools.rso
    void GetTextureNames(std::vector<std::string>& names) const;
    Sphere GetBoundSphere() const;                             // 0x80094F98, name descriptive: bounding sphere
    const Pose& fn_800952F8() const { return mPose; }          // 0x800952F8
    Pose& fn_8008D784() { return mPose; }                      // 0x8008D784
    AABB GetBoundBox() const;                                  // 0x80095300, name descriptive: bounding box
    // 0x800954DC: texture that is projected onto the materials
    void fn_800954DC(Texture* texture, Vector2 position, float scale);
    void fn_80095750(const char* name, CompositeIntensityTintMulti* compositor);  // 0x80095750: adds a texture
    Texture* fn_80095B08(const std::string& name);             // 0x80095B08: texture from mTextureOverrides
    void fn_80095CD0();                                        // 0x80095CD0: animates the materials
    void fn_80095D44(int nodeNo0, int nodeNo1);                // 0x80095D44: nodes that the bounding sphere belongs to
    void fn_80095F10(TextureProjectEffect& data);              // 0x80095F10: sets mUnk208

    bool TestAttribute(ATTRIBUTE_FLAG flag) const { return (mAttributes & flag) == flag; }
    void SetAttribute(unsigned int flags) { mAttributes |= flags; }
    void ClearAttribute(ATTRIBUTE_FLAG flags) { mAttributes &= ~flags; }
    // Matrix that the bounding sphere and the bounding box belong to. Both are inlined in 0x80094F98, whose stack shows that
    // one function is between it and the calculation; the names are descriptive.
    Matrix3x4 CalcBoundMatrix() const;
    Matrix3x4 GetBoundMatrix() const;
    Matrix3x4 GetSkinMatrix(int nodeNo);  // removed by the linker, see Model.cpp
    void CopyNodeMatrices(const ModelBase& model);  // removed by the linker, see Model.cpp

    // Inlined in 0x8008CD60 and 0x8008D78C; the names are descriptive.
    bool IsNotUnk1() const { return !TestAttribute(ATTRIBUTE_1); }  // inlined in 0x8008D78C, descriptive
    const OccluderChunk* GetOccluder() const { return mLod[0].mHandle.fn_80476194(); }
    const OccluderTree* GetOccluderTree() const { return mLod[0].mHandle.fn_804761B0(); }
    bool IsOccluder() const { return (mAttributes & ATTRIBUTE_2) == ATTRIBUTE_2 || GetOccluder(); }
    bool IsOccluderOrInverted() const { return IsOccluder() || GetOccluderTree(); }
    void RenderVisible(RenderManager* pParam);  // inlined in Render, the name is descriptive
    // Bounding sphere of the model for the shadow. Inlined in 0x8008D78C and 0x8008FA24; the name is descriptive.
    Sphere GetShadowSphere() const {
        Sphere sphere;
        sphere.mCenter = (mShadowLod.mChunk->GetMax() + mShadowLod.mChunk->GetMin()) * 0.5f;
        sphere.mRadius = 0.5f * (mShadowLod.mChunk->GetMax() - mShadowLod.mChunk->GetMin()).GetLength();
        Matrix3x4 matrix = GetBoundMatrix();
        sphere.mCenter = matrix * sphere.mCenter;
        return sphere;
    }
    bool IsSceneAutomatic() const { return !TestAttribute(ATTRIBUTE_10000); }
    unsigned int GetAttributes() const { return mAttributes; }  // inlined in 0x8009E6EC, the name is descriptive
    bool HasReflection() const { return TestAttribute(ATTRIBUTE_400) || TestAttribute(ATTRIBUTE_800); }
    bool IsReflectionEnabled() const { return GetScene()->mReflect != 0 || (mAttributes & ATTRIBUTE_1000) == ATTRIBUTE_1000; }
    bool IsReflected() const {
        bool reflected = false;
        if (HasReflection() && IsReflectionEnabled()) {
            reflected = true;
        }
        return reflected;
    }
    // 0x80096218: adds the CRC of every file of the model
    void fn_80096218(SimpleVector<unsigned int>& files, SimpleVector<CompositeIntensityTintMulti::Result*>& textures) const;
    void fn_801368A8() { mUnk208.reset(new (MEMORY_TAG_6, "", "", 0) TextureProjectEffect); }  // inlined there, name unknown
    void DrawRegister();                                    // 0x8008CD60: queues the model in the RenderManager

    // Weak at 0x803FAE38; the name is descriptive. Null if the model has no such node.
    const Matrix3x4* GetNodeMatrix(const char* name) const {
        return mPose.GetNodeMatrix(GetNodeNoByName(name, 0));
    }
    // Non-const overload, weak at 0x800132EC.
    Matrix3x4* GetNodeMatrix(const char* name) {
        return mPose.GetNodeMatrix(GetNodeNoByName(name, 0));
    }

    // The same by number, inlined in 0x80147B04.
    const Matrix3x4* GetNodeMatrix(int nodeNo) const { return nodeNo < 0 ? 0 : &mPose.mNodeMtx[nodeNo]; }
    // Non-const overload, inlined in 0x8043CF58.
    Matrix3x4* GetNodeMatrix(int nodeNo) { return mPose.GetNodeMatrix(nodeNo); }

    // Is another level of detail or the model for the shadow loading. Inlined in 0x8008B140, the name is descriptive.
    int IsLodLoading() {
        int loading = 0;
        for (int i = 1; i < mLodNum; i++) {
            if (mLod[i].mHandle.IsLoading()) {
                loading = 1;
            }
        }
        if (mHasShadowLod) {
            int shadowLoading = mShadowLod.mHandle.IsLoading();
            loading = loading || shadowLoading;
            if (!shadowLoading && mShadowLod.mHandle.GetState() == 4) {
                mHasShadowLod = 0;
            }
        }
        return loading;
    }
    int GetLodNum() const { return mLodNum; }                // inlined in 0x803FEC54, the name is descriptive
    int GetLodNo() const { return mPose.mLodNo; }            // inlined in 0x80145334, the name is descriptive
    float GetUnk0AC() const { return mBoundScale; }        // inlined in 0x8009EE30, the name is descriptive
    // Inlined in 0x8056BD38, the name is descriptive.
    void SetLodNo(int lodNo) {
        mSavedLodNo = mPose.mLodNo;
        mPose.mLodNo = lodNo;
    }
    int GetUnk20F_20() const { return mHasShadowLod; }  // inlined in 0x80145334
    const Matrix3x4& GetMatrix() const { return mPose.mMtx; }  // weak at 0x80266154, name descriptive
    const Color& fn_80417F14() const { return mPose.mColor; }  // weak at 0x80417F14, name unknown
    void fn_80417F1C(const Color& color) { mPose.mColor = color; }  // weak at 0x80417F1C, name unknown
    void SetScale(float scale) { mScale = scale; }  // the name is descriptive, inlined in 0x80316E38
    // Sets the matrix and the scale that belongs to it. Weak at 0x80316E38, name descriptive, inlined in about 60 functions.
    void SetMatrix(const Matrix3x4& matrix) {
        mPose.mMtx = matrix;
        Vector3 scale = GetScale(matrix);
        SetScale(MAX(scale.x, MAX(scale.y, scale.z)));
    }

    void RemoveAttribute(unsigned int value) { mAttributes &= ~value; }  // 0x802D8540, name descriptive, weak
    void AddAttribute(unsigned int value) { mAttributes |= value; }    // 0x804A893C, name descriptive
    bool IsUnk004_10() const { return (mAttributes & 0x10) == 0x10; }  // 0x804ABF08
    const ModelMaterialSet& GetMaterialSet() const { return mMaterialSet; }  // 0x804AC3C8

    // Inlined in 0x80145334, 0x80454D4C and 0x80454F08; the name is descriptive.
    void ResetLodNo() {
        mSavedLodNo = mPose.mLodNo;
        mPose.mLodNo = 0;
    }

    unsigned int mAttributes;             // +0x004: ATTRIBUTE_FLAG bits
    Pose mPose;                           // +0x008
    float mScale;                         // +0x054: 1
    Matrix3x4* mDrawMtx;                  // +0x058: 0x20-aligned buffer (0x8008C950)
    int mCacheLodNo;                      // +0x05C: LOD number the cached data belongs to
    Matrix3x4 mCacheView;                 // +0x060
    Matrix3x4* mUnk090;                   // +0x090: returned by 0x80476130(&mLod[0])
    int mUnk094;                          // +0x094: 6
    float mPriority;                      // +0x098: 0
    Vector3 mBoundCenter;                 // +0x09C
    float mBoundRadius;                   // +0x0A8
    float mBoundScale;                    // +0x0AC: 1
    int mBoundNodeNo;                     // +0x0B0: node number, -1 if none
    int mBoundNodeNo2;                    // +0x0B4: node number, -1 if none
    NodeCallback mNodeCallback;           // +0x0B8
    SimpleVector<unsigned int> mCallbackNodes;  // +0x0CC: node numbers, sorted
    SimpleVector<ModelNodeVariation> mNodeVariations; // +0x0D8
    SimpleArray<short> mNodeVariationNo;  // +0x0E4: node number -> index in mNodeVariations, -1 if none
    SimpleArray<bool> mNodeVisible;       // +0x0EC
    SimpleArray<bool> mMaterialVisible;   // +0x0F4
    LH_Material mMaterialHandle;          // +0x0FC
    ModelMaterialSet mMaterialSet;        // +0x104
    int mUnk134;                          // +0x134: 0
    ModelMaterialSet* mCurrentMaterialSet; // +0x138: replaces mMaterialSet if set (0x8008C828)
    SimpleArray<ShaderLod*> mShaderLods;  // +0x13C
    SimpleArray<ShaderLod*> mUsedShaderLods;  // +0x144: one per material, counted references
    Color mOutlineColor;                  // +0x14C: (1, 1, 0, 1)
    ModelMaterialSet* mOutlineMaterialSet;  // +0x15C: owned
    ModelMaterialSet* mOutlineColorMaterialSet;  // +0x160: owned
    Lod mLod[4];                          // +0x164
    Lod mShadowLod;                       // +0x1C4
    Scene* mScene;                        // +0x1DC: the RenderManager's scene is used if null
    CoverageMap* mLightCoverage;          // +0x1E0: 0, result of 0x800C258C (0x80565F38)
    SimpleVector<TextureOverride*> mTextureOverrides; // +0x1E4
    SwapParamPack mSwapParamPack;         // +0x1F0
    AABBTree::Handle mTreeHandle;         // +0x200: node in the tree of the map, tells whether the model is visible
    boost::scoped_ptr<TextureProjectEffect> mUnk208;  // +0x208
    signed int mLoadStep : 8;             // +0x20C: 8 once loaded; LoadStep in the RSO
    signed int mLodNum : 8;               // +0x20D: 1
    signed int mSavedLodNo : 8;           // +0x20E: 0, keeps mLodNo (0x80454F08)
    signed int mUnk20F_80 : 1;            // +0x20F: 0
    signed int mIsVisible : 1;            // +0x20F: visible, set
    signed int mHasShadowLod : 1;         //         clear
    signed int mUseShadowLod : 1;         //         clear
    signed int mSkipTextures : 1;         //         argument of 0x8008B978
    signed int mUnk20F_04 : 1;            //         clear
    signed int mKeepFirstLod : 1;         //         argument of 0x80093014
    unsigned int mHasMaterialAnimation : 1;  //         some material has a non-zero byte at +0x4B
    MindowsScopePtr mMindows;             // +0x210
};

}  // namespace atn

#endif  // ATN_MODELBASE_H
