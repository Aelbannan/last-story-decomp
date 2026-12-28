#pragma once
#ifndef ATN_COLLIBOX_H
#define ATN_COLLIBOX_H
#include "atn/ColliBase.h"
#include "atn/Matrix3x4.h"

namespace atn {
// Box around the twelve triangles, sizeof 0x3C.
struct ColliBoxBound {
    Vector3 mHalfSize;  // +0x00
    Matrix3x4 mMatrix;  // +0x0C
};
// sizeof 0x40, filled by 0x80057A78.
struct ColliTriangle {
    Vector3 mVertex0;    // +0x00
    Vector3 mVertex1;    // +0x0C
    Vector3 mVertex2;    // +0x18
    Vector3 mNormal;     // +0x24, length 1
    Vector3 mCenter;     // +0x30
    float mRadius;       // +0x3C, distance of the center from the first vertex
};

class ColliBox : public ColliBase {
public:
    ColliBox() : ColliBase(2) {}
    virtual int Collide1(ColliEntry* entry, int count, Sphere* query,
                         unsigned int mask, unsigned int attribute);
    virtual int Collide2(ColliEntry* entry, int count, ColliSegment* query,
                         unsigned int mask, unsigned int attribute);
    virtual int Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query,
                         unsigned int mask, unsigned int attribute);
    virtual void Update(int arg0, int arg1, int arg2, int arg3);
    virtual void GetGridPos(const ColliVec* vec);

    void SetBox(const Vector3& position, const Vector3& rotation, const Vector3& halfSize);  // 0x800575BC, name descriptive
    void CreateTriangles();  // 0x800577D8, name descriptive: makes the triangles from the box
    void SetTriangle(ColliTriangle* triangle, const Vector3& vertex0, const Vector3& vertex1,
                     const Vector3& vertex2);  // 0x80057A78, name descriptive

    // Inlined in 0x803F8324; the name is descriptive.
    void SetBound(const ColliBoxBound& bound) {
        mBound = bound;
        CreateTriangles();
    }
    // Inlined in 0x8042C780; the name is descriptive.
    const ColliBoxBound& GetBound() const { return mBound; }

private:
    ColliBoxBound mBound;    // +0x3C
    ColliTriangle mParts[12]; // +0x78
};
}  // namespace atn
#endif  // ATN_COLLIBOX_H
