#pragma once
#ifndef ATN_COLLICAPSULE_H
#define ATN_COLLICAPSULE_H
#include "atn/ColliBase.h"

namespace atn {
struct ColliCapsuleShape {
    Vector3 mStart;  // +0x00, copied as a Vector3 by the constructor of BattleCharaTask (0x800E2C64)
    Vector3 mEnd;    // +0x0C
    float mRadius;   // +0x18
};

class ColliCapsule : public ColliBase {
public:
    ColliCapsule() : ColliBase(1) {}  // 0x802AC550
    virtual ~ColliCapsule() {}
    virtual int Collide1(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide2(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual int Collide3(ColliEntry* entry, int count, ColliQuery* query,
                         unsigned int mask, unsigned int arg4);
    virtual void Update();
    virtual void GetGridPos(ColliVec* vec);

    // Inlined, names unknown.
    const Vector3& GetStart() const { return mShape.mStart; }
    const Vector3& GetEnd() const { return mShape.mEnd; }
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
