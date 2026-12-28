#pragma once
#ifndef ATN_MODELCHUNK_H
#define ATN_MODELCHUNK_H

#include <revolution/GX.h>

#include "atn/NodeChunk.h"
#include "atn/Vector3.h"

namespace atn {

class MaterialChunk;
class VertexChunk;

// One matrix of a skinned mesh made from the matrices of up to Num nodes (0x800910D4).
template <int Num>
struct MatrixBlend {
    struct Weight {
        int mNodeNo;    // +0x00
        float mWeight;  // +0x04
    };

    int mUnk00;            // +0x00, never used
    Weight mWeights[Num];  // +0x04
};

// Matrices that a model draws with, one table for each number of nodes. The class name is unknown (0x80091684).
struct MatrixPalette {
    struct Rigid {
        int mUnk00;   // +0x00, never used
        int mNodeNo;  // +0x04
    };

    unsigned char mUnk00[0x10];  // +0x00, never used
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

// Vertex array for GX, sizeof 0xC. The last one of a list is 0xFF. The names are descriptive.
struct VertexArray {
    GXAttr mAttr;          // +0x00
    const unsigned char* mData;  // +0x04
    unsigned int mStride;  // +0x08
};

// Commands for the GPU. The names are descriptive.
struct DisplayList {
    unsigned char mUnk00[0x10];  // +0x00, never used
    unsigned int mSize;          // +0x10
    unsigned char* mData;        // +0x14
};

// Part of a mesh that needs ten matrices or less. The names are descriptive.
struct SubMeshChunk {
    unsigned char mUnk00[0x10];  // +0x00, never used
    int mMatrixNo[10];           // +0x10: -1 after the last one (0x8009B9E8)
    DisplayList* mDisplayList;   // +0x38
};

// One mesh of a model file. The names are descriptive; only the members used so far are listed.
struct MeshChunk {
    // One entry of the vertex description that GX gets for the mesh (LH_Model.cpp). The name is descriptive.
    struct VertexAttribute {
        unsigned char mUnk00[4];    // +0x00, never used
        int mType;                  // +0x04
        int mIndex;                 // +0x08
        int mIndexSize;             // +0x0C, 2: 8 bits, else 16 bits
        unsigned char mUnk10[0xC];  // +0x10, never used
    };

    // Which attributes the vertices of the mesh have. The name is descriptive.
    struct VertexLayoutInfo {
        unsigned char mUnk00[0x18];  // +0x00, never used
        int mCount;                  // +0x18
        VertexAttribute* mElems;          // +0x1C
    };

    unsigned char mUnk00[4];        // +0x00, never used
    unsigned int mType;             // +0x04: from 2 on it has its own vertex arrays (0x8009D58C)
    unsigned char mUnk08[8];        // +0x08, never used
    const char* mName;              // +0x10
    int mMatrixNo;                  // +0x14: -1 if the parts have their own matrices (0x8009B9E8)
    VertexLayoutInfo* mLayout;                 // +0x18
    int mPositionNo;                // +0x1C: -1 for none (0x80474F0C)
    int mNormalNo;                  // +0x20: -1 selects the simple kind of shadow (0x8009DE60)
    int mColorNos[2];               // +0x24: -1 for none (0x804749C8, 0x80474F0C)
    int mTexCoordNos[8];            // +0x2C: -1 for none (0x80474F0C)
    int mSubMeshNum;                // +0x4C
    SubMeshChunk** mSubMeshes;      // +0x50
    VertexArray* mArrays;           // +0x54
};

// Content of a model file, returned by LH_Model. Only the members used so far are listed.
class ModelChunk {
public:
    // Both weak, the names are descriptive.
    Vector3 GetMax() const { return mMax; }  // 0x8008CCC0
    Vector3 GetMin() const { return mMin; }  // 0x8008CCD4
    Vector3 GetCenter() const { return (GetMax() + GetMin()) * 0.5f; }
    float GetRadius() const { return 0.5f * (GetMax() - GetMin()).GetLength(); }

    // Node with the CRC of its name.
    struct NodeName {
        int mNodeNo;         // +0x00
        unsigned int mCrc;   // +0x04
    };

    unsigned char mUnk00[0x10];     // +0x00, never used
    Vector3 mMin;                   // +0x10: bounding box
    Vector3 mMax;                   // +0x1C
    int mVertexCount;               // +0x28 (0x80470D40)
    VertexChunk** mVertices;        // +0x2C (0x800B4694)
    int mMaterialCount;             // +0x30
    MaterialChunk** mMaterials;     // +0x34: may be null
    MatrixPalette* mPalette;        // +0x38
    int mMeshNum;                   // +0x3C
    MeshChunk** mMeshes;            // +0x40 (0x8009D58C)
    int mNodeCount;                 // +0x44 (0x80091CEC)
    NodeChunk** mNodes;             // +0x48: one per node (0x805686F4)
    NodeName* mNodeNames;           // +0x4C: one per node, in the order of the CRCs (0x800A09D0)
    const char* mMaterialNames[1];  // +0x50: mMaterialCount entries
};

}  // namespace atn

#endif  // ATN_MODELCHUNK_H
