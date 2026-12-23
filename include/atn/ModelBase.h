#pragma once
#ifndef ATN_MODELBASE_H
#define ATN_MODELBASE_H

#include "MemoryTag.h"
#include "atn/CompositeIntensityTintMulti.h"
#include "atn/Camera.h"
#include "atn/Color.h"
#include "atn/IRender.h"
#include "atn/LH_Material.h"
#include "atn/LH_Model.h"
#include "atn/Matrix3x4.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsScopePtr.h"
#include "atn/ModelMaterialSet.h"
#include "atn/ModelNodeVariation.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"
#include "atn/Vector3.h"
#include "boost/function.h"
#include <boost/scoped_ptr.hpp>

class Unk800C16C0;

namespace atn {

class Material;
class ModelChunk;
class ModelInstance;
class MotionBuffer;
class NodeChunk;
class Scene;
class ShaderLod;
class Texture;
struct ModelNodeCallbackContext;
class ModelBase;

}  // namespace atn

// Node number of a node ID in one level of detail, -1 if there is none.
extern "C" int fn_800928B0(const atn::ModelBase* model, unsigned int nodeId, int lodNo);

namespace atn {

// Drawable model without motions, sizeof 0x214 (allocated at 0x8043F028).
// Vtable 0x807788D0, constructor 0x8008A4E0, destructor 0x8008A76C.
class ModelBase : public IRender {
public:
    typedef boost::function<void(Matrix3x4*, const NodeChunk&, const ModelNodeCallbackContext&)> NodeCallback;

    // One level of detail, sizeof 0x18 (constructor 0x80089C28, destructor 0x80089CE4).
    class Lod {
    public:
        Lod();
        ~Lod();

        LH_Model mHandle;        // +0x00
        ModelChunk* mChunk;      // +0x08: null until the file is loaded
        float mUnk0C;            // +0x0C: set by 0x80092F1C
        SimpleArray<int> mUnk10; // +0x10: node remap table
    };

    // Allocated size 0x18: std::string, name CRC (+0x0C), owned object (+0x10), texture handle (+0x14).
    // Not defined because std::string and the handle have no header yet.
    class TextureOverride;

    // Lets a ModelInstance replace two steps of Render. sizeof 0x10.
    class SwapParamPack {
    public:
        typedef void (*Func)(ModelInstance* pInstance, ModelBase* pModel);

        SwapParamPack() : mFunc0(0), mFunc1(0), mInstance(0), mModel(0) {}
        SwapParamPack(Func func0, Func func1, ModelInstance* pInstance, ModelBase* pModel)
            : mFunc0(func0), mFunc1(func1), mInstance(pInstance), mModel(pModel) {}

        Func mFunc0;               // +0x00
        Func mFunc1;               // +0x04
        ModelInstance* mInstance;  // +0x08
        ModelBase* mModel;         // +0x0C
    };

    // Built by its own inline constructor, which sets the matrix to identity. The name is unknown.
    struct Unk008 {
        Matrix3x4 mMtx;                  // +0x00
        SimpleArray<Matrix3x4> mNodeMtx; // +0x30: one matrix per node (0x8008C950)
    };

    class Unk144;  // starts with a reference count (0x8008AA90)
    class Unk200;  // has a table pointer at +0x0C (0x8008D78C)
    // Copied by 0x80095F10, sizeof 0x1FC (0x801368A8).
    class Unk208 {
    public:
        Unk208() : mUnk00(0) {}

        int mUnk00;      // +0x00
        const Texture* mUnk04;  // +0x04, not set by the constructor
        Camera mCamera;  // +0x08
    };

    ModelBase(unsigned int attributes = 9);  // the default argument is seen at 0x803165E4, which constructs an array
    virtual ~ModelBase();                          // slot 0, 0x8008A76C
    virtual int VFunc01();                         // slot 1, 0x80099F68: returns 0
    virtual void Render(RenderManager* pParam);      // slot 2, 0x8008E304
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box);  // slot 3, 0x8008FA24
    virtual void VFunc04(RenderManager* pParam);     // slot 4, 0x8008D6C0
    virtual void VFunc05();                        // slot 5, 0x800902BC: empty
    virtual int VFunc06();                         // slot 6, 0x8008B96C: returns 0; Model: is a motion loading
    virtual void VFunc07();                        // slot 7, 0x8008B974: empty; Model: allocates motion buffers

    // Out of line at 0x80551D94.
    Matrix3x4* GetNodeMtx(unsigned int nodeId) {
        int nodeNo = fn_800928B0(this, nodeId, 0);
        return nodeNo < 0 ? 0 : &mUnk008.mNodeMtx[nodeNo];
    }

    void LoadRequest(const char* name, const char* arg1);  // 0x8008AD4C
    const char* fn_8008B130() const;  // 0x8008B130: the name of the loaded file, that of mLod[0].mHandle
    // Calculates the node matrices from the motion buffer, which may be null. The callback may change the buffer.
    void fn_800902C0(MotionBuffer* buffer, boost::function<void(MotionBuffer*, int)> callback);  // 0x800902C0
    int IsLoading();                                        // 0x8008B140
    int GetNodeNoByName(const char* name, int lodNo) const;  // 0x80092814, -1 if there is none
    void fn_8009373C(const char* materialName, int visible);  // 0x8009373C
    void fn_80091CFC(const char* nodeName);                 // 0x80091CFC: the callback is called for this node
    // Weak at 0x800F29D0. The name is descriptive.
    void SetNodeCallback(NodeCallback callback) { mUnk0B8 = callback; }
    // Material whose name has this CRC in mMaterialSet, null if there is none. The name is unknown.
    Material* fn_80092954(const char* name) const;     // 0x80092954
    // The same by CRC.
    Material* fn_800929C0(unsigned int crc) const;          // 0x800929C0
    int fn_80093E90(unsigned int crc) const;                // 0x80093E90: is the material with this CRC visible
    ModelChunk* fn_8000DD04() const;                        // 0x8000DD04: returns mLod[0].mChunk
    // Adds a level of detail that is used from this distance on.
    void fn_80092F1C(const char* name, const char* arg1, float distance);  // 0x80092F1C
    // Uses this scene instead of the RenderManager's. Inlined in 0x803ED9B0, for example; the name is descriptive.
    void SetScene(Scene* scene) {
        mScene = scene;
        mAttributes |= 0x10000;
    }
    // The scene it is drawn in. Inlined in 0x80565F38 and 0x80147240, for example; the name is descriptive.
    Scene* GetScene() const { return mScene == 0 ? RenderManager::instance_->mScene : mScene; }
    // 0x800902C0: calculates the node matrices; a null matrix keeps mUnk008.mMtx
    void fn_800902C0(const Matrix3x4* matrix, const NodeCallback& callback);
    void fn_80094BD8(int a);                                 // 0x80094BD8: changes the materials, 4 or 1
    // 0x80096218: adds the CRC of every file of the model
    void fn_80096218(SimpleVector<unsigned int>& files, SimpleVector<CompositeIntensityTintMulti::Result*>& textures) const;
    void fn_801368A8() { mUnk208.reset(new (MEMORY_TAG_6, "", "", 0) Unk208); }  // inlined there, name unknown
    void DrawRegister();                                    // 0x8008CD60: queues the model in the RenderManager

    // Also out of line at 0x800132EC; the name is descriptive. Null if the model has no such node.
    const Matrix3x4* GetNodeMatrix(const char* name) const {
        int nodeNo = GetNodeNoByName(name, 0);
        return nodeNo < 0 ? 0 : &mUnk008.mNodeMtx[nodeNo];
    }

    void fn_800F29D0(NodeCallback callback) { mUnk0B8 = callback; }  // weak at 0x800F29D0, name unknown

    // The same by number, inlined in 0x80147B04.
    const Matrix3x4* GetNodeMatrix(int nodeNo) const { return nodeNo < 0 ? 0 : &mUnk008.mNodeMtx[nodeNo]; }

    int GetLodNo() const { return mLodNo; }          // inlined in 0x80145334, the name is descriptive
    // Goes back to the first level of detail. Inlined in 0x80145334, the name is descriptive.
    void ResetLod() {
        mUnk20E = mLodNo;
        mLodNo = 0;
    }
    int GetUnk20F_20() const { return mUnk20F_20; }  // inlined in 0x80145334
    const Matrix3x4& fn_80266154() const { return mUnk008.mMtx; }  // weak at 0x80266154, name unknown
    // Sets the matrix and the scale that belongs to it. Weak at 0x80316E38, inlined in about 60 functions.
    void fn_80316E38(const Matrix3x4& matrix) {
        mUnk008.mMtx = matrix;
        Vector3 scale = GetScale(matrix);
        mUnk054 = MAX(scale.x, MAX(scale.y, scale.z));
    }

    void fn_804A893C(unsigned int value) { mAttributes |= value; }     // 0x804A893C
    bool IsUnk004_10() const { return (mAttributes & 0x10) == 0x10; }  // 0x804ABF08
    ModelMaterialSet& GetMaterialSet() { return mMaterialSet; }        // 0x804AC3C8

    // Inlined in 0x80454D4C and 0x80454F08; the name is descriptive.
    void ResetLodNo() {
        mUnk20E = mLodNo;
        mLodNo = 0;
    }

    unsigned int mAttributes;             // +0x004: ATTRIBUTE_FLAG bits
    Unk008 mUnk008;                       // +0x008
    Color mUnk040;                        // +0x040: all 1
    int mLodNo;                           // +0x050
    float mUnk054;                        // +0x054: 1
    Matrix3x4* mDrawMtx;                  // +0x058: 0x20-aligned buffer (0x8008C950)
    int mUnk05C;                          // +0x05C: LOD number the cached data belongs to
    Matrix3x4 mUnk060;                    // +0x060
    Matrix3x4* mUnk090;                   // +0x090: returned by 0x80476130(&mLod[0])
    int mUnk094;                          // +0x094: 6
    float mUnk098;                        // +0x098: 0
    Vector3 mBoundCenter;                 // +0x09C
    float mBoundRadius;                   // +0x0A8
    float mUnk0AC;                        // +0x0AC: 1
    int mUnk0B0;                          // +0x0B0: node number, -1 if none
    int mUnk0B4;                          // +0x0B4: node number, -1 if none
    NodeCallback mUnk0B8;                 // +0x0B8
    SimpleVector<int> mUnk0CC;            // +0x0CC: node numbers
    SimpleVector<ModelNodeVariation> mNodeVariations; // +0x0D8
    SimpleArray<short> mNodeVariationNo;  // +0x0E4: node number -> index in mNodeVariations, -1 if none
    SimpleArray<bool> mNodeVisible;       // +0x0EC
    SimpleArray<bool> mMaterialVisible;   // +0x0F4
    LH_Material mMaterialHandle;          // +0x0FC
    ModelMaterialSet mMaterialSet;        // +0x104
    int mUnk134;                          // +0x134: 0
    ModelMaterialSet* mCurrentMaterialSet; // +0x138: replaces mMaterialSet if set (0x8008C828)
    SimpleArray<ShaderLod*> mShaderLods;  // +0x13C
    SimpleArray<Unk144*> mUnk144;         // +0x144: one per material
    float mUnk14C;                        // +0x14C: 1
    float mUnk150;                        // +0x150: 1
    float mUnk154;                        // +0x154: 0
    float mUnk158;                        // +0x158: 1
    ModelMaterialSet* mUnk15C;            // +0x15C: owned
    ModelMaterialSet* mUnk160;            // +0x160: owned
    Lod mLod[4];                          // +0x164
    Lod mUnk1C4;                          // +0x1C4
    Scene* mScene;                        // +0x1DC: the RenderManager's scene is used if null
    Unk800C16C0* mUnk1E0;                 // +0x1E0: 0, result of 0x800C258C (0x80565F38)
    SimpleVector<TextureOverride*> mTextureOverrides; // +0x1E4
    SwapParamPack mSwapParamPack;         // +0x1F0
    Unk200* mUnk200;                      // +0x200
    int* mUnk204;                         // +0x204: index into the table of mUnk200
    boost::scoped_ptr<Unk208> mUnk208;    // +0x208
    signed int mLoadStep : 8;             // +0x20C: 8 once loaded; LoadStep in the RSO
    signed int mLodNum : 8;               // +0x20D: 1
    signed int mUnk20E : 8;               // +0x20E: 0, keeps mLodNo (0x80454F08)
    unsigned int mUnk20F_80 : 1;          // +0x20F: 0
    signed int mUnk20F_40 : 1;            // +0x20F: visible, set
    signed int mUnk20F_20 : 1;            //         clear
    signed int mUnk20F_10 : 1;            //         clear
    signed int mUnk20F_08 : 1;            //         argument of 0x8008B978
    signed int mUnk20F_04 : 1;            //         clear
    signed int mUnk20F_02 : 1;            //         argument of 0x80093014
    signed int mUnk20F_01 : 1;            //         some material has a non-zero byte at +0x4B
    MindowsScopePtr mMindows;             // +0x210
};

}  // namespace atn

#endif  // ATN_MODELBASE_H
