#pragma once
#ifndef ATN_COLLICAPSULE_H
#define ATN_COLLICAPSULE_H
#include "atn/ColliBase.h"

namespace atn {
struct ColliCapsuleShape {
    ColliPoint mStart; // +0x00
    ColliPoint mEnd;   // +0x0C
    float mRadius;     // +0x18
};

class ColliCapsule : public ColliBase {
public:
    virtual ~ColliCapsule() {}
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);

private:
    ColliCapsuleShape mShape; // +0x3C
};
}  // namespace atn
#endif  // ATN_COLLICAPSULE_H
