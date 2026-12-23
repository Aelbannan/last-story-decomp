#pragma once
#ifndef ATN_MODELCHUNK_H
#define ATN_MODELCHUNK_H

#include "atn/NodeChunk.h"
#include "atn/Vector3.h"

namespace atn {

class MaterialChunk;
class MeshChunk;

// One matrix of a skinned mesh made from the matrices of up to Num nodes (0x800910D4).
template <int Num>
struct MatrixBlend {
    struct Weight {
        int mNodeNo;    // +0x00
        float mWeight;  // +0x04
    };

    int mUnk00;            // +0x00
    Weight mWeights[Num];  // +0x04
};

// Matrices that a model draws with, one table for each number of nodes. The class name is unknown (0x80091684).
struct MatrixPalette {
    struct Rigid {
        int mUnk00;   // +0x00
        int mNodeNo;  // +0x04
    };

    unsigned char mUnk00[0x10];  // +0x00
    int mMatrixCount;            // +0x10
    int mRigidCount;             // +0x14
    Rigid* mRigids;              // +0x18
    int mBlend2Count;            // +0x1C
    MatrixBlend<2>* mBlend2s;    // +0x20
    int mBlend3Count;            // +0x24
    MatrixBlend<3>* mBlend3s;    // +0x28
    int mBlend4Count;            // +0x2C
    MatrixBlend<4>* mBlend4s;    // +0x30
};

// Content of a model file, returned by LH_Model. Only the members used so far are listed.
class ModelChunk {
public:
    // Both weak, the names are descriptive.
    Vector3 GetMax() const { return mMax; }  // 0x8008CCC0
    Vector3 GetMin() const { return mMin; }  // 0x8008CCD4
    Vector3 GetCenter() const { return (GetMax() + GetMin()) * 0.5f; }
    float GetRadius() const { return 0.5f * (GetMax() - GetMin()).fn_8000D3A4(); }

    // Node with the CRC of its name.
    struct NodeName {
        int mNodeNo;         // +0x00
        unsigned int mCrc;   // +0x04
    };

    unsigned char mUnk00[0x10];     // +0x00
    Vector3 mMin;                   // +0x10: bounding box
    Vector3 mMax;                   // +0x1C
    unsigned char mUnk28[4];        // +0x28
    MeshChunk** mMeshes;            // +0x2C (0x800B4694)
    int mMaterialCount;             // +0x30
    MaterialChunk** mMaterials;     // +0x34: may be null
    MatrixPalette* mPalette;        // +0x38
    unsigned char mUnk3C[8];        // +0x3C
    int mNodeCount;                 // +0x44 (0x80091CEC)
    NodeChunk** mNodes;             // +0x48: one per node (0x805686F4)
    NodeName* mNodeNames;           // +0x4C: one per node, in the order of the CRCs (0x800A09D0)
    const char* mMaterialNames[1];  // +0x50: mMaterialCount entries
};

}  // namespace atn

#endif  // ATN_MODELCHUNK_H
