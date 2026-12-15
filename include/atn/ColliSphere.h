#pragma once
#ifndef ATN_COLLISPHERE_H
#define ATN_COLLISPHERE_H
#include "atn/ColliBase.h"

namespace atn {
class ColliSphere : public ColliBase {
public:
    virtual ~ColliSphere();
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);
private:
    unsigned char mPad0[12];
    int mGridX;
    int mGridY;
    int mGridZ;
    ColliTransform mData;
    ColliShape mShape;
};

}  // namespace atn
#endif  // ATN_COLLISPHERE_H
