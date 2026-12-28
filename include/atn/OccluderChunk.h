#pragma once
#ifndef ATN_OCCLUDERCHUNK_H
#define ATN_OCCLUDERCHUNK_H

#include "atn/AABB.h"

namespace atn {

// Parts of a model file that LayerOcclusionCPU reads. All names are descriptive; only the members used so far are
// listed.

// How the positions of a mesh are stored.
struct VertexFormat {
    enum Type {
        TYPE_S16 = 1,  // three shorts, fixed point
        TYPE_F32 = 4   // a Vector3
    };

    unsigned char mUnk00[0xC];  // +0x00, never used
    int mType;                  // +0x0C
    unsigned char mUnk10[4];    // +0x10, never used
    int mFraction;              // +0x14: bits behind the point
};

struct VertexLayout {
    unsigned char mUnk00[0x1C];     // +0x00, never used
    const VertexFormat* mPosition;  // +0x1C
};

// Vertices of a mesh, element of ModelChunk::mVertices.
class VertexChunk {
public:
    unsigned char mUnk00[0x10];       // +0x00, never used
    const char* mName;                // +0x10
    const VertexLayout* mLayout;      // +0x14
    unsigned char mUnk18[4];          // +0x18, never used
    const unsigned char* mPositions;  // +0x1C
};

// Triangles that hide what is behind them, LoadModel +0x60 (0x800B4694).
class OccluderChunk {
public:
    struct Part {
        unsigned char mUnk00[0x10];      // +0x00, never used
        const char* mName;               // +0x10
        int mNodeNo;                     // +0x14: node that moves it, -1 for none
        int mMeshNo;                     // +0x18: mesh with the vertices
        int mIndexCount;                 // +0x1C
        const unsigned short* mIndices;  // +0x20
    };

    unsigned char mUnk00[0x10];  // +0x00, never used
    int mPartCount;              // +0x10
    Part** mParts;               // +0x14
};

// The same as a tree of boxes in the world, for maps, LoadModel +0x64 (0x800B448C).
class OccluderTree {
public:
    struct Node {
        AABB mBox;                   // +0x00
        short mChildren[4];          // +0x18: numbers of the nodes, -1 for none
        unsigned short mStart;       // +0x20: triangles of the node and all below it
        unsigned short mCount;       // +0x22
        unsigned short mOwnStart;    // +0x24: triangles that belong to none of the children
        unsigned short mOwnCount;    // +0x26
    };

    unsigned char mUnk00[0x14];       // +0x00, never used
    Node* mNodes;                     // +0x14
    unsigned char mUnk18[4];          // +0x18, never used
    const unsigned short* mIndices;   // +0x1C: three for each triangle
    unsigned char mUnk20[4];          // +0x20, never used
    int mFraction;                    // +0x24: bits behind the point of the vertices, -1 for floats
    const unsigned char* mPositions;  // +0x28
};

}  // namespace atn

#endif  // ATN_OCCLUDERCHUNK_H
