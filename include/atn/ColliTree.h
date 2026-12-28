#pragma once
#ifndef ATN_COLLITREE_H
#define ATN_COLLITREE_H
#include "atn/ColliBase.h"
#include "atn/LH_ColliTree.h"
#include "atn/Matrix3x4.h"

namespace atn {
struct ColliTreeData;
struct ColliTreeNode;

class ColliTree : public ColliBase {
public:
    ColliTree();
    virtual int Collide1(ColliEntry* entry, int count, Sphere* query,
                         unsigned int mask, unsigned int attribute);
    virtual int Collide2(ColliEntry* entry, int count, ColliSegment* query,
                         unsigned int mask, unsigned int attribute);
    virtual int Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query,
                         unsigned int mask, unsigned int attribute);
    virtual void Update(int arg0, int arg1, int arg2, int arg3);

    void LoadRequest(const char* name);
    int IsLoading();
    int DrawEdges(int arg0, int arg1, int arg2);  // 0x80059240, name descriptive: draws the edges, returns the vertex count
    void InitGrid(ColliVec* grid);  // 0x80058EE4, name descriptive, called for the active trees by 0x8004D124

private:
    int DrawNodeEdges(int arg0, int arg1, int count, ColliTreeNode* node, int arg4, int attrColor, int arg6);  // 0x80059264, name descriptive

    LH_ColliTree mHandle;   // +0x3C
    // Inlined in 0x80058EE4, the name is descriptive.
    ColliTreeData* GetData() const { return mData44; }
    ColliTreeData* mData44; // +0x44
    Matrix3x4 mMatrix;    // +0x48
};
}  // namespace atn
#endif  // ATN_COLLITREE_H
