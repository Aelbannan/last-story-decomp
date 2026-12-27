#pragma once
#ifndef ATN_COLLICAPSULE_H
#define ATN_COLLICAPSULE_H
#include "atn/ColliBase.h"

namespace atn {
class ColliCapsule : public ColliBase {
public:
    ColliCapsule() : ColliBase(1) {}  // 0x802AC550
    virtual ~ColliCapsule() {}
    virtual int Collide1(ColliEntry* entry, int count, Sphere* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliSegment* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update(int arg0, int arg1, int arg2, int arg3);
    virtual void GetGridPos(const ColliVec* vec);

    // Inlined, names unknown.
    const Vector3& GetStart() const { return mShape.mStart; }
    const Vector3& GetEnd() const { return mShape.mEnd; }
    const ColliCapsuleShape& GetShape() const { return mShape; }  // 0x80315644, weak
    float GetRadius() const { return mShape.mRadius; }
    void Set(const Vector3& start, const Vector3& end, float radius) {
        mShape.mStart = start;
        mShape.mEnd = end;
        mShape.mRadius = radius;
    }

    // Public: the code of 0x802BA5E0 is only the same with a direct access.
    ColliCapsuleShape mShape;  // +0x3C
};
}  // namespace atn
#endif  // ATN_COLLICAPSULE_H
