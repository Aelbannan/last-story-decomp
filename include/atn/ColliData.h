#pragma once
#ifndef ATN_COLLIDATA_H
#define ATN_COLLIDATA_H

#include "atn/AABB.h"
#include "atn/ColliBase.h"
#include "atn/ColliBox.h"
#include "atn/Vector4.h"

namespace atn {

// The files that ColliObject and ColliTree load, and the tests of a shape against them. The names are descriptive.

// sizeof 0x44.
struct ColliMeshTriangle : ColliTriangle {
    ColliTransform* mTransform;  // +0x40
};

// The triangles of a node with the sphere around them.
struct ColliMesh {
    int mUnk00;                     // +0x00
    unsigned int mTriangleNum;      // +0x04
    ColliMeshTriangle* mTriangles;  // +0x08, null: only the sphere is tested
    Vector3 mCenter;                // +0x0C
    float mRadius;                  // +0x18
};

// sizeof 0x68, at least; the box is only known from 0x8043F908.
struct ColliNode {
    enum {
        FLAG_TRANSLATE = 1,
        FLAG_ROTATE = 4,
        FLAG_SCALE = 8
    };

    int mUnk00[2];         // +0x00
    unsigned int mFlags;   // +0x08
    ColliMesh* mMesh;      // +0x0C, may be null
    Vector3 mTranslation;  // +0x10
    Vector4 mRotation;     // +0x1C, angles; four floats in the file (0x8043F908)
    Vector3 mScale;        // +0x2C
    ColliNode* mChild;     // +0x38
    ColliNode* mNext;      // +0x3C
    int mUnk40[4];         // +0x40
    AABB mBox;             // +0x50
};

struct ColliObjectData {
    int mUnk00[3];      // +0x00
    ColliNode* mNodes;  // +0x0C
};

struct ColliTreeItem {
    ColliTransform* mTransform;  // +0x00
    int mUnk04;                  // +0x04
    ColliTriangle mTriangle;     // +0x08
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

    int mUnk00;            // +0x00
    int mUnk04;            // +0x04
    Vector3 mUnk08;        // +0x08, three floats (0x8043FEE8)
    ColliTreeNode* mRoot;  // +0x14
};

// Fill up to count entries and return how many there are. Triangles with a flag of the mask are left out, and all
// triangles with another attribute id if the attribute is not negative.
int fn_80059660(ColliEntry* entry, int count, const Sphere& query, ColliMesh* mesh, const Matrix3x4& matrix,
                const Sphere& bound, unsigned int mask, int attribute, float scale);  // 0x80059660
int fn_80059784(ColliEntry* entry, int count, const ColliSegment& query, ColliMesh* mesh,
                const Matrix3x4& matrix, const Sphere& bound, unsigned int mask, int attribute,
                float scale);  // 0x80059784
int fn_80059A40(ColliEntry* entry, int count, const ColliCapsuleShape& query, ColliMesh* mesh,
                const Matrix3x4& matrix, const Sphere& bound, unsigned int mask, int attribute,
                float scale);  // 0x80059A40

int fn_80059B5C(ColliEntry* entry, int count, const Sphere& query, ColliObjectData* data,
                const Matrix3x4& matrix, unsigned int mask, int attribute);  // 0x80059B5C
int fn_80059BAC(ColliEntry* entry, int count, const Sphere& query, const ColliNode* node, const Matrix3x4& matrix,
                const Vector3& scale, unsigned int mask, int attribute);  // 0x80059BAC
int fn_8005A084(ColliEntry* entry, int count, const ColliSegment& query, ColliObjectData* data,
                const Matrix3x4& matrix, unsigned int mask, int attribute);  // 0x8005A084
int fn_8005A0D4(ColliEntry* entry, int count, const ColliSegment& query, const ColliNode* node,
                const Matrix3x4& matrix, const Vector3& scale, unsigned int mask, int attribute);  // 0x8005A0D4
int fn_8005A5AC(ColliEntry* entry, int count, const ColliCapsuleShape& query, ColliObjectData* data,
                const Matrix3x4& matrix, unsigned int mask, int attribute);  // 0x8005A5AC
int fn_8005A5FC(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliNode* node,
                const Matrix3x4& matrix, const Vector3& scale, unsigned int mask, int attribute);  // 0x8005A5FC

int fn_8005AAD4(ColliEntry* entry, int count, const Sphere& query, const ColliTreeData* data, unsigned int mask,
                int attribute);  // 0x8005AAD4
int fn_8005AADC(ColliEntry* entry, int count, const Sphere& query, const ColliTreeNode* node, unsigned int mask,
                int attribute);  // 0x8005AADC
int fn_8005AD74(ColliEntry* entry, int count, const ColliSegment& query, const ColliTreeData* data,
                unsigned int mask, int attribute);  // 0x8005AD74
int fn_8005AD7C(ColliEntry* entry, int count, const ColliSegment& query, const ColliTreeNode* node,
                unsigned int mask, int attribute);  // 0x8005AD7C
int fn_8005B05C(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliTreeData* data,
                unsigned int mask, int attribute);  // 0x8005B05C
int fn_8005B064(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliTreeNode* node,
                unsigned int mask, int attribute);  // 0x8005B064

}  // namespace atn

#endif  // ATN_COLLIDATA_H
