#pragma once
#ifndef ATN_COLLIDATA_H
#define ATN_COLLIDATA_H

#include "atn/AABB.h"
#include "atn/ColliBase.h"
#include "atn/ColliBox.h"
#include "atn/Vector4.h"

namespace atn {

// The files that ColliObject and ColliTree load, and the tests of a shape against them. The names are descriptive.

// ColliTriangle as it is in the files, plain floats: the readers (0x8043F694, 0x80440280) index them in loops.
struct ColliTriangleData {
    float mVertex0[3];  // +0x00
    float mVertex1[3];  // +0x0C
    float mVertex2[3];  // +0x18
    float mNormal[3];   // +0x24
    float mCenter[3];   // +0x30
    float mRadius;      // +0x3C
};

// ColliMeshTriangle as it is in the files, sizeof 0x44.
struct ColliMeshTriangleData : ColliTriangleData {
    unsigned int mTransform;  // +0x40, index
};

// sizeof 0x44.
struct ColliMeshTriangle : ColliTriangle {
    ColliTransform* mTransform;  // +0x40
};

// The triangles of a node with the sphere around them.
struct ColliMesh {
    unsigned int mUnk00;            // +0x00
    unsigned int mTriangleNum;      // +0x04
    ColliMeshTriangle* mTriangles;  // +0x08, null: only the sphere is tested
    float mCenter[3];               // +0x0C
    float mRadius;                  // +0x18
};

// sizeof 0x68, at least; the box is only known from 0x8043F908.
struct ColliNode {
    enum {
        FLAG_TRANSLATE = 1,
        FLAG_ROTATE = 4,
        FLAG_SCALE = 8
    };

    unsigned int mUnk00[2];  // +0x00
    unsigned int mFlags;     // +0x08
    ColliMesh* mMesh;        // +0x0C, may be null
    float mTranslation[3];   // +0x10
    float mRotation[4];      // +0x1C, angles
    float mScale[3];         // +0x2C
    ColliNode* mChild;       // +0x38
    ColliNode* mNext;        // +0x3C
    int mUnk40[4];           // +0x40, never used
    float mBoxMin[3];        // +0x50
    float mBoxMax[3];        // +0x5C
};

struct ColliObjectData {
    unsigned int mUnk00[3];  // +0x00
    ColliNode* mNodes;       // +0x0C
};

struct ColliTreeItem {
    ColliTransform* mTransform;  // +0x00
    unsigned int mUnk04;         // +0x04, never used
    ColliTriangle mTriangle;     // +0x08
};

// ColliTreeItem as it is in the files, sizeof 0x48.
struct ColliTreeItemData {
    unsigned int mTransform;      // +0x00, offset, 1: none
    unsigned int mUnk04;          // +0x04
    ColliTriangleData mTriangle;  // +0x08
};

// Box with the triangles inside it. The first four children are in the lower half (z), the others in the upper half.
struct ColliTreeNode {
    // Inlined in 0x80058EE4, the names are descriptive.
    Vector3 GetMin() const { return Vector3(&mBox.mMin.x); }
    Vector3 GetMax() const { return Vector3(&mBox.mMax.x); }

    int mItemNum;                // +0x00
    AABB mBox;                   // +0x04
    ColliTreeNode* mChildren[8]; // +0x1C
    ColliTreeItem** mItems;      // +0x3C
};

struct ColliTreeData {
    // Inlined in 0x80058EE4, the name is descriptive.
    Vector3 GetPosition() const { return Vector3(&mUnk08.x); }

    unsigned int mUnk00;   // +0x00
    unsigned int mUnk04;   // +0x04
    Vector3 mUnk08;        // +0x08, three floats (0x8043FEE8)
    ColliTreeNode* mRoot;  // +0x14
};

// Fill up to count entries and return how many there are. Triangles with a flag of the mask are left out, and all
// triangles with another attribute id if the attribute is not negative.
int HitSphereMesh(ColliEntry* entry, int count, const Sphere& query, ColliMesh* mesh, const Matrix3x4& matrix,
                  const Sphere& bound, unsigned int mask, int attribute, float scale);  // 0x80059660, name descriptive
int HitSegmentMesh(ColliEntry* entry, int count, const ColliSegment& query, ColliMesh* mesh,
                   const Matrix3x4& matrix, const Sphere& bound, unsigned int mask, int attribute,
                   float scale);  // 0x80059784, name descriptive
int HitCapsuleMesh(ColliEntry* entry, int count, const ColliCapsuleShape& query, ColliMesh* mesh,
                   const Matrix3x4& matrix, const Sphere& bound, unsigned int mask, int attribute,
                   float scale);  // 0x80059A40, name descriptive

int HitSphereObject(ColliEntry* entry, int count, const Sphere& query, ColliObjectData* data,
                    const Matrix3x4& matrix, unsigned int mask, int attribute);  // 0x80059B5C, name descriptive
int HitSphereNodes(ColliEntry* entry, int count, const Sphere& query, const ColliNode* node, const Matrix3x4& matrix,
                   const Vector3& scale, unsigned int mask, int attribute);  // 0x80059BAC, name descriptive
int HitSegmentObject(ColliEntry* entry, int count, const ColliSegment& query, ColliObjectData* data,
                     const Matrix3x4& matrix, unsigned int mask, int attribute);  // 0x8005A084, name descriptive
int HitSegmentNodes(ColliEntry* entry, int count, const ColliSegment& query, const ColliNode* node,
                    const Matrix3x4& matrix, const Vector3& scale, unsigned int mask, int attribute);  // 0x8005A0D4, name descriptive
int HitCapsuleObject(ColliEntry* entry, int count, const ColliCapsuleShape& query, ColliObjectData* data,
                     const Matrix3x4& matrix, unsigned int mask, int attribute);  // 0x8005A5AC, name descriptive
int HitCapsuleNodes(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliNode* node,
                    const Matrix3x4& matrix, const Vector3& scale, unsigned int mask, int attribute);  // 0x8005A5FC, name descriptive

int HitSphereTree(ColliEntry* entry, int count, const Sphere& query, const ColliTreeData* data, unsigned int mask,
                  int attribute);  // 0x8005AAD4, name descriptive
int HitSphereTreeNode(ColliEntry* entry, int count, const Sphere& query, const ColliTreeNode* node, unsigned int mask,
                      int attribute);  // 0x8005AADC, name descriptive
int HitSegmentTree(ColliEntry* entry, int count, const ColliSegment& query, const ColliTreeData* data,
                   unsigned int mask, int attribute);  // 0x8005AD74, name descriptive
int HitSegmentTreeNode(ColliEntry* entry, int count, const ColliSegment& query, const ColliTreeNode* node,
                       unsigned int mask, int attribute);  // 0x8005AD7C, name descriptive
int HitCapsuleTree(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliTreeData* data,
                   unsigned int mask, int attribute);  // 0x8005B05C, name descriptive
int HitCapsuleTreeNode(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliTreeNode* node,
                       unsigned int mask, int attribute);  // 0x8005B064, name descriptive

}  // namespace atn

#endif  // ATN_COLLIDATA_H
