#pragma once
#ifndef ATN_COLLIOBJECT_H
#define ATN_COLLIOBJECT_H
#include "atn/ColliBase.h"
#include "atn/LH_ColliObject.h"
#include "atn/Matrix3x4.h"

namespace atn {
struct ColliNode;
struct ColliObjectData;

class ColliObject : public ColliBase {
public:
    ColliObject();
    virtual int Collide1(ColliEntry* entry, int count, Sphere* query,
                         unsigned int mask, unsigned int attribute);
    virtual int Collide2(ColliEntry* entry, int count, ColliSegment* query,
                         unsigned int mask, unsigned int attribute);
    virtual int Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query,
                         unsigned int mask, unsigned int attribute);
    virtual void Update(int arg0, int arg1, int arg2, int arg3);
    virtual void GetGridPos(const ColliVec* vec);

    void LoadRequest(const char* name);
    int IsLoading();
    int DrawEdges(int arg0, int arg1, int arg2);  // 0x800584B4, name descriptive: draws the edges, returns the vertex count
    void UpdateBound();  // 0x800588FC, name descriptive: updates the bounding sphere from the matrix

    void SetMatrix(const Matrix3x4& mtx) {
        mMatrix = mtx;
        UpdateBound();
    }

private:
    int DrawNodeEdges(int arg0, int arg1, int count, ColliNode* node, int arg4, int attrColor, int arg6);  // 0x800584D8, name descriptive

    LH_ColliObject mHandle;   // +0x3C
    ColliObjectData* mData44; // +0x44
    Matrix3x4 mMatrix;  // +0x48
    Sphere mBound;    // +0x78
};
}  // namespace atn
#endif  // ATN_COLLIOBJECT_H
