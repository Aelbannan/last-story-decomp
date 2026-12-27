#pragma once
#ifndef ATN_COLLISPHERE_H
#define ATN_COLLISPHERE_H
#include "atn/ColliBase.h"

namespace atn {
class ColliSphere : public ColliBase {
public:
    ColliSphere() : ColliBase(0) {}
    virtual ~ColliSphere() {}
    virtual int Collide1(ColliEntry* entry, int count, Sphere* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliSegment* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update(int arg0, int arg1, int arg2, int arg3);
    virtual void GetGridPos(const ColliVec* vec);

    void Set(const Vector3& center, float radius) {  // inlined in 0x80248F08
        mShape.mCenter = center;
        mShape.mRadius = radius;
    }
    void SetShape(const Sphere& shape) { mShape = shape; }
    const Sphere& GetShape() const { return mShape; }
    Sphere& GetShape() { return mShape; }  // gives the debug menu its pointers (0x8041B1D8)
    const Vector3& GetCenter() const { return mShape.mCenter; }
    float GetRadius() const { return mShape.mRadius; }  // 0x805A5150

private:
    Sphere mShape;  // +0x3C
};

}  // namespace atn
#endif  // ATN_COLLISPHERE_H
