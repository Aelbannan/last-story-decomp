#pragma once
#ifndef ATN_COLLISPHERE_H
#define ATN_COLLISPHERE_H
#include "atn/ColliBase.h"

namespace atn {
class ColliSphere : public ColliBase {
public:
    virtual ~ColliSphere() {}
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);
private:
    ColliShape mShape;
};

}  // namespace atn
#endif  // ATN_COLLISPHERE_H
