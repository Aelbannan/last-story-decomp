#include "atn/ColliSphere.h"
extern "C" {
extern atn::ColliGlobalContext* lbl_8087EEB0;
extern float lbl_80880960;  // 0.0f
extern float lbl_80880964;  // 1.0f
int fn_800523A0(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliShape* shape);
int fn_8005361C(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliShape* shape);
int fn_800551BC(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliShape* shape);
void fn_80063D3C(atn::ColliGlobalContext* context, atn::ColliShape* shape, unsigned int mask, float value, float zero, atn::ColliBase* owner);
}

namespace atn {
ColliSphere::~ColliSphere() {}

int ColliSphere::Collide1(ColliEntry* entry, int count, ColliQuery* query) {
    if (count > 0 && fn_800523A0(entry, query, &mShape) != 0) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

int ColliSphere::Collide2(ColliEntry* entry, int count, ColliQuery* query) {
    if (count > 0 && fn_8005361C(entry, query, &mShape) != 0) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

int ColliSphere::Collide3(ColliEntry* entry, int count, ColliQuery* query) {
    if (count > 0 && fn_800551BC(entry, query, &mShape) != 0) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

void ColliSphere::Update() {
    fn_80063D3C(lbl_8087EEB0, &mShape, 0xFF00FF00, mShape.mW, lbl_80880960, this);
}

void ColliSphere::GetGridPos(ColliVec* vec) {
    struct Delta {
        float mX;
        float mY;
        float mZ;
    };
    float invW = lbl_80880964 / vec->mW;
    int gridZ = (int)(mShape.mW / vec->mW);
    Delta diff;
    diff.mZ = (mShape.mZ - vec->mZ) * invW;
    diff.mX = (mShape.mX - vec->mX) * invW;
    diff.mY = (mShape.mY - vec->mY) * invW;
    mGridX = (int)diff.mX;
    mGridY = (int)diff.mZ;
    mGridZ = gridZ + 1;
}

}  // namespace atn
