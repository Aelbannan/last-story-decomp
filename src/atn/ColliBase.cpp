#include "atn/ColliBase.h"

#include "atn/ColliBox.h"
#include "atn/ColliCapsule.h"
#include "atn/ColliObject.h"
#include "atn/ColliSphere.h"
#include "atn/ColliTree.h"
#include "atn/ColliUtil.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"

// Starts at the constructor of ColliBase (0x80056DB8). The classes share one source file: their dtors are
// emitted together at the end (0x800593F4-0x80059660) and their vtables sit in reverse class
// order at 0x80777588-0x807776C8. Functions that are not written yet are left out.
extern "C" {
int fn_80059B5C(atn::ColliEntry* entry, int count, atn::Sphere* query, atn::ColliObjectData* data,
                atn::Matrix3x4* matrix, unsigned int mask, unsigned int arg4);
int fn_8005A084(atn::ColliEntry* entry, int count, atn::ColliSegment* query, atn::ColliObjectData* data,
                atn::Matrix3x4* matrix, unsigned int mask, unsigned int arg4);
int fn_8005A5AC(atn::ColliEntry* entry, int count, atn::ColliCapsuleShape* query, atn::ColliObjectData* data,
                atn::Matrix3x4* matrix, unsigned int mask, unsigned int arg4);
int fn_8005AAD4(atn::ColliEntry* entry, int count, atn::Sphere* query, atn::ColliTreeData* data);
int fn_8005AD74(atn::ColliEntry* entry, int count, atn::ColliSegment* query, atn::ColliTreeData* data);
int fn_8005B05C(atn::ColliEntry* entry, int count, atn::ColliCapsuleShape* query, atn::ColliTreeData* data);
void fn_8006471C(atn::DrawHelper* helper, const atn::Vector3* start, const atn::Vector3* end,
                 unsigned int color, float radius, float zero);
}

namespace atn {

ColliBase::ColliBase(int type)
    : mType(type), mFlags(0), mOwner(0), mGridX(-1), mGridY(-1), mGridZ(-1) {
    if (lbl_8087EE98 != 0) {
        lbl_8087EE98->Add(this);
    }
}

ColliBase::~ColliBase() {
    if (lbl_8087EE98 != 0) {
        lbl_8087EE98->Remove(this);
    }
}

bool ColliBase::fn_80056EB0(const ColliGridPos& position) const {
    if (mGridX == -1 || position.mX == -1) {
        return true;
    }
    int size = position.mSize + MAX(0, mGridZ - 1);
    if (position.mX - size <= mGridX && mGridX <= position.mX + size && position.mY - size <= mGridY &&
        mGridY <= position.mY + size) {
        return true;
    }
    return false;
}

int ColliSphere::Collide1(ColliEntry* entry, int count, Sphere* query, unsigned int mask,
                          unsigned int arg4) {
    if (count > 0 && fn_800523A0(entry, *query, mShape)) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

int ColliSphere::Collide2(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask,
                          unsigned int arg4) {
    if (count > 0 && fn_8005361C(entry, *query, mShape)) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

int ColliSphere::Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query, unsigned int mask,
                          unsigned int arg4) {
    if (count > 0 && fn_800551BC(entry, *query, mShape)) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

void ColliSphere::Update() {
    DrawHelper::instance_->DrawLineSphere(mShape.mCenter, mShape.mRadius, 0.0f, 0xFF00FF00);
}

void ColliSphere::GetGridPos(ColliVec* vec) {
    float width = vec->mW;
    float scale = 1.0f / width;
    Vector3 grid = mShape.mCenter - vec->mOrigin;
    grid *= scale;
    int size;
    int y;
    int x;
    x = (int)grid.x;
    y = (int)grid.z;
    size = (int)(mShape.mRadius / width);
    mGridX = x;
    mGridY = y;
    mGridZ = size + 1;
}

int ColliCapsule::Collide1(ColliEntry* entry, int count, Sphere* query, unsigned int mask,
                           unsigned int arg4) {
    if (count > 0) {
        if ((mFlags & 2) == 2 && 3.0f * mShape.mRadius < query->mRadius) {
            return 0;
        }
        ColliCapsuleShape shape = mShape;
        if ((mFlags & 0x80000000) == 0x80000000) {
            Vector3 diff = shape.mEnd - shape.mStart;
            float length = diff.fn_8000D3A4();
            shape.mEnd = shape.mStart;
            if (length < 0.0001f) {
                length = 0.0001f;
            }
            shape.mEnd.y += length;
        }
        if (fn_8005256C(entry, *query, shape)) {
            entry->mTransform = &mData;
            entry->mOwner = this;
            return 1;
        }
    }
    return 0;
}

int ColliCapsule::Collide2(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask, unsigned int arg4) {
    if (count > 0) {
        if ((mask & 0x800000) == 0x800000 && (mFlags & 0x80000000) == 0x80000000) {
            ColliCapsuleShape shape = mShape;
            float length = (shape.mEnd - shape.mStart).fn_8000D3A4();
            shape.mEnd = shape.mStart;
            if (length < 0.0001f) {
                length = 0.0001f;
            }
            shape.mEnd.y += length;
            if (fn_80053BD0(entry, *query, shape)) {
                entry->mTransform = &mData;
                entry->mOwner = this;
                return 1;
            }
        } else if (fn_80053BD0(entry, *query, mShape)) {
            entry->mTransform = &mData;
            entry->mOwner = this;
            return 1;
        }
    }
    return 0;
}

int ColliCapsule::Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query, unsigned int mask,
                           unsigned int arg4) {
    if (count > 0 && fn_80055810(entry, *query, mShape)) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

void ColliCapsule::Update() {
    fn_8006471C(atn::DrawHelper::instance_, &mShape.mStart, &mShape.mEnd, 0xFF00FF00, mShape.mRadius,
                0.0f);
}

void ColliCapsule::GetGridPos(ColliVec* vec) {
    float scale = 1.0f / vec->mW;
    Vector3 start = mShape.mStart - vec->mOrigin;
    Vector3 end = mShape.mEnd - vec->mOrigin;
    Vector3 grid = (start + end) * 0.5f;
    grid *= scale;
    mGridX = (int)grid.x;
    mGridY = (int)grid.z;
    mGridZ = (int)((mShape.mRadius + (end - start).fn_8000D3A4()) / vec->mW) + 1;
}

void ColliBox::fn_800575BC(const Vector3& position, const Vector3& rotation, const Vector3& halfSize) {
    Matrix3x4 matrix;
    PSMTXTrans(matrix.m, position.x, position.y, position.z);
    matrix = matrix * EulerMatrix(rotation);
    mBound.mMatrix = matrix;
    mBound.mHalfSize = halfSize;
    fn_800577D8();
}

void ColliBox::fn_80057A78(ColliTriangle* triangle, const Vector3& vertex0, const Vector3& vertex1,
                           const Vector3& vertex2) {
    triangle->mVertex[0] = vertex0;
    triangle->mVertex[1] = vertex1;
    triangle->mVertex[2] = vertex2;
    Vector3 edge1 = vertex1 - vertex0;
    Vector3 edge2 = vertex2 - vertex0;
    Vector3 cross;
    PSVECCrossProduct((const Vec*)&edge1, (const Vec*)&edge2, (Vec*)&cross);
    triangle->mNormal = cross;
    triangle->mNormal.fn_800F7FF0();
    triangle->mCenter.Set(0.5f * (vertex1.x + vertex2.x), 0.5f * (vertex1.y + vertex2.y),
                          0.5f * (vertex1.z + vertex2.z));
    triangle->mRadius = (vertex0 - triangle->mCenter).fn_8000D3A4();
}

int ColliBox::Collide1(ColliEntry* entry, int count, Sphere* query, unsigned int mask,
                       unsigned int arg4) {
    if (count > 0 && fn_80051CD8(*query, mBound)) {
        int hits = 0;
        for (int i = 0; i < 12; i++) {
            if (fn_80053254(entry, *query, mParts[i])) {
                entry->mTransform = &mData;
                entry->mOwner = this;
                entry++;
                hits++;
                if (hits >= count) {
                    break;
                }
            }
        }
        return hits;
    }
    return 0;
}

int ColliBox::Collide2(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask,
                       unsigned int arg4) {
    if (count > 0 && fn_80051E90(*query, mBound)) {
        int hits = 0;
        for (int i = 0; i < 12; i++) {
            if (fn_80054038(entry, *query, mParts[i])) {
                entry->mTransform = &mData;
                entry->mOwner = this;
                entry++;
                hits++;
                if (hits >= count) {
                    break;
                }
            }
        }
        return hits;
    }
    return 0;
}

int ColliBox::Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query, unsigned int mask,
                       unsigned int arg4) {
    if (count > 0 && fn_800520F0(*query, mBound)) {
        int hits = 0;
        for (int i = 0; i < 12; i++) {
            if (fn_8005691C(entry, *query, mParts[i])) {
                entry->mTransform = &mData;
                entry->mOwner = this;
                entry++;
                hits++;
                if (hits >= count) {
                    break;
                }
            }
        }
        return hits;
    }
    return 0;
}

void ColliBox::GetGridPos(ColliVec* vec) {
    Sphere bound;
    bound.mCenter = mBound.mMatrix.GetTranslation();
    bound.mRadius = mBound.mHalfSize.fn_8000D3A4();
    float width = vec->mW;
    float scale = 1.0f / width;
    Vector3 grid = bound.mCenter - vec->mOrigin;
    grid *= scale;
    int size;
    int y;
    int x;
    x = (int)grid.x;
    y = (int)grid.z;
    size = (int)(bound.mRadius / width);
    mGridX = x;
    mGridY = y;
    mGridZ = size + 1;
}

ColliObject::ColliObject() : ColliBase(3), mData44(0) {
    mMatrix.SetIdentity();
}

void ColliObject::LoadRequest(const char* name) {
    mHandle.VFunc01(name);
    mData44 = 0;
}

int ColliObject::IsLoading() {
    if (mData44 != 0) {
        return 0;
    }
    if (mHandle.IsLoading() != 0) {
        return 1;
    }
    mData44 = mHandle.fn_80472A34();
    return 0;
}

int ColliObject::Collide1(ColliEntry* entry, int count, Sphere* query, unsigned int mask,
                          unsigned int arg4) {
    if (!fn_80051A88(*query, mBound)) {
        return 0;
    }
    int hits = fn_80059B5C(entry, count, query, mData44, &mMatrix, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliObject::Collide2(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask,
                          unsigned int arg4) {
    if (!fn_80051B70(*query, mBound)) {
        return 0;
    }
    int hits = fn_8005A084(entry, count, query, mData44, &mMatrix, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliObject::Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query, unsigned int mask,
                          unsigned int arg4) {
    if (!fn_80051C10(*query, mBound)) {
        return 0;
    }
    int hits = fn_8005A5AC(entry, count, query, mData44, &mMatrix, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

void ColliObject::GetGridPos(ColliVec* vec) {
    float width = vec->mW;
    float scale = 1.0f / width;
    Vector3 grid = mBound.mCenter - vec->mOrigin;
    grid *= scale;
    int size;
    int y;
    int x;
    x = (int)grid.x;
    y = (int)grid.z;
    size = (int)(mBound.mRadius / width);
    mGridX = x;
    mGridY = y;
    mGridZ = size + 1;
}

void ColliObject::fn_800588FC() {
    const Sphere* bound = mHandle.fn_80472C90();
    if (bound != 0) {
        mBound.mCenter = bound->mCenter;
        mBound.mRadius = bound->mRadius;
        PSMTXMultVec(mMatrix.m, (const Vec*)&mBound.mCenter, (Vec*)&mBound.mCenter);
        mBound.mRadius *= GetScale(mMatrix).fn_8000D3A4();
    } else {
        mBound.mCenter.x = 0.0f;
        mBound.mCenter.y = 0.0f;
        mBound.mCenter.z = 0.0f;
        mBound.mRadius = 0.0f;
    }
}

ColliTree::ColliTree() : ColliBase(4), mData44(0) {
    mFlags |= 4;
    mMatrix.SetIdentity();
}

void ColliTree::LoadRequest(const char* name) {
    mHandle.VFunc01(name);
    mData44 = 0;
}

int ColliTree::IsLoading() {
    if (mData44 != 0) {
        return 0;
    }
    if (mHandle.IsLoading() != 0) {
        return 1;
    }
    mData44 = mHandle.fn_80472D64();
    return 0;
}

int ColliTree::Collide1(ColliEntry* entry, int count, Sphere* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005AAD4(entry, count, query, mData44);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliTree::Collide2(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005AD74(entry, count, query, mData44);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliTree::Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005B05C(entry, count, query, mData44);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

}  // namespace atn
