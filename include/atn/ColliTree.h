#pragma once
#ifndef ATN_COLLITREE_H
#define ATN_COLLITREE_H
#include "atn/ColliBase.h"
#include "atn/LH_ColliTree.h"
#include "atn/Matrix3x4.h"

namespace atn {
struct ColliTreeData;

class ColliTree : public ColliBase {
public:
    ColliTree();
    virtual ~ColliTree() {}
    virtual int Collide1(ColliEntry* entry, int count, Sphere* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliSegment* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();

    void LoadRequest(const char* name);
    int IsLoading();

private:
    LH_ColliTree mHandle;   // +0x3C
    ColliTreeData* mData44; // +0x44
    Matrix3x4 mMatrix;    // +0x48
};
}  // namespace atn
#endif  // ATN_COLLITREE_H
