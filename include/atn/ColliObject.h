#pragma once
#ifndef ATN_COLLIOBJECT_H
#define ATN_COLLIOBJECT_H
#include "atn/ColliBase.h"
#include "atn/LH_ColliObject.h"

namespace atn {
struct ColliObjectData;

class ColliObject : public ColliBase {
public:
    ColliObject();
    virtual ~ColliObject() {}
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);

    void LoadRequest(const char* name);
    int IsLoading();

private:
    LH_ColliObject mHandle;   // +0x3C
    ColliObjectData* mData44; // +0x44
    ColliMatrix mMatrix;  // +0x48
    ColliShape mBound;    // +0x78
};
}  // namespace atn
#endif  // ATN_COLLIOBJECT_H
