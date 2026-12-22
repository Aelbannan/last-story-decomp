#include "atn/ColliBase.h"
#include "atn/ColliSphere.h"
#include "atn/ColliCapsule.h"
#include "atn/ColliBox.h"
#include "atn/ColliObject.h"
#include "atn/ColliTree.h"

namespace atn {
struct ColliDrawContext;
}

// Covers 0x8004CF34-0x80059660. The collision classes share one source file: their dtors are
// emitted together at the end (0x800593F4-0x80059660) and their vtables sit in reverse class
// order at 0x80777588-0x807776C8. Functions that are not written yet are left out.
extern "C" {
extern atn::ColliList* lbl_8087EE98;
extern atn::ColliDrawContext* lbl_8087EEB0;
extern float lbl_80880960;  // 0.0f
extern float lbl_80880964;  // 1.0f
int fn_800523A0(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliShape* shape);
int fn_8005361C(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliShape* shape);
int fn_800551BC(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliShape* shape);
int fn_8005256C(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliCapsuleShape* shape);
int fn_80051CD8(atn::ColliQuery* query, atn::ColliBoxBound* bound);
int fn_80051E90(atn::ColliQuery* query, atn::ColliBoxBound* bound);
int fn_800520F0(atn::ColliQuery* query, atn::ColliBoxBound* bound);
int fn_80053254(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliBoxPart* part);
int fn_80054038(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliBoxPart* part);
int fn_8005691C(atn::ColliEntry* entry, atn::ColliQuery* query, atn::ColliBoxPart* part);
int fn_80051A88(atn::ColliQuery* query, atn::ColliShape* bound);
int fn_80051B70(atn::ColliQuery* query, atn::ColliShape* bound);
int fn_80051C10(atn::ColliQuery* query, atn::ColliShape* bound);
int fn_80059B5C(atn::ColliEntry* entry, int count, atn::ColliQuery* query, atn::ColliObjectData* data,
                atn::Matrix3x4* matrix, unsigned int mask, unsigned int arg4);
int fn_8005A084(atn::ColliEntry* entry, int count, atn::ColliQuery* query, atn::ColliObjectData* data,
                atn::Matrix3x4* matrix, unsigned int mask, unsigned int arg4);
int fn_8005A5AC(atn::ColliEntry* entry, int count, atn::ColliQuery* query, atn::ColliObjectData* data,
                atn::Matrix3x4* matrix, unsigned int mask, unsigned int arg4);
int fn_8005AAD4(atn::ColliEntry* entry, int count, atn::ColliQuery* query, atn::ColliTreeData* data);
int fn_8005AD74(atn::ColliEntry* entry, int count, atn::ColliQuery* query, atn::ColliTreeData* data);
int fn_8005B05C(atn::ColliEntry* entry, int count, atn::ColliQuery* query, atn::ColliTreeData* data);
void fn_80063D3C(atn::ColliDrawContext* context, atn::ColliShape* shape, unsigned int color,
                 float radius, float zero, atn::ColliBase* owner);
void fn_8006471C(atn::ColliDrawContext* context, atn::ColliPoint* start, atn::ColliPoint* end,
                 unsigned int color, float radius, float zero);
float PSVECMag(const atn::ColliPoint* vec);
int IsLoading__Q23atn10LoadHandleCFv(atn::LoadHandle* handle);
atn::ColliObjectData* fn_80472A34(atn::LH_ColliObject* handle);
atn::ColliTreeData* fn_80472D64(atn::LH_ColliTree* handle);
}

namespace atn {

int ColliBase::Collide1(ColliEntry*, int, ColliQuery*, unsigned int, unsigned int) {
    return 0;
}

int ColliBase::Collide2(ColliEntry*, int, ColliQuery*, unsigned int, unsigned int) {
    return 0;
}

int ColliBase::Collide3(ColliEntry*, int, ColliQuery*, unsigned int, unsigned int) {
    return 0;
}

void ColliBase::GetGridPos(ColliVec*) {}

void ColliBase::Update() {}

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

int ColliSphere::Collide1(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                          unsigned int arg4) {
    if (count > 0 && fn_800523A0(entry, query, &mShape) != 0) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

int ColliSphere::Collide2(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                          unsigned int arg4) {
    if (count > 0 && fn_8005361C(entry, query, &mShape) != 0) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

int ColliSphere::Collide3(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                          unsigned int arg4) {
    if (count > 0 && fn_800551BC(entry, query, &mShape) != 0) {
        entry->mTransform = &mData;
        entry->mOwner = this;
        return 1;
    }
    return 0;
}

void ColliSphere::Update() {
    fn_80063D3C(lbl_8087EEB0, &mShape, 0xFF00FF00, mShape.mRadius, lbl_80880960, this);
}

void ColliSphere::GetGridPos(ColliVec* vec) {
    struct Delta {
        float mX;
        float mY;
        float mZ;
    };
    float invW = lbl_80880964 / vec->mW;
    int gridZ = (int)(mShape.mRadius / vec->mW);
    Delta diff;
    diff.mZ = (mShape.mCenter.z - vec->mZ) * invW;
    diff.mX = (mShape.mCenter.x - vec->mX) * invW;
    diff.mY = (mShape.mCenter.y - vec->mY) * invW;
    mGridX = (int)diff.mX;
    mGridY = (int)diff.mZ;
    mGridZ = gridZ + 1;
}

int ColliCapsule::Collide1(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                           unsigned int arg4) {
    if (count > 0) {
        if ((mFlags & 2) == 2 && 3.0f * mShape.mRadius < query->mField0C) {
            return 0;
        }
        ColliCapsuleShape shape = mShape;
        if ((mFlags & 0x80000000) == 0x80000000) {
            ColliPoint diff;
            diff.mX = shape.mEnd.mX - shape.mStart.mX;
            diff.mY = shape.mEnd.mY - shape.mStart.mY;
            diff.mZ = shape.mEnd.mZ - shape.mStart.mZ;
            float length = PSVECMag(&diff);
            shape.mEnd = shape.mStart;
            shape.mEnd.mY += length < 0.0001f ? 0.0001f : length;
        }
        if (fn_8005256C(entry, query, &shape) != 0) {
            entry->mTransform = &mData;
            entry->mOwner = this;
            return 1;
        }
    }
    return 0;
}

void ColliCapsule::Update() {
    fn_8006471C(lbl_8087EEB0, &mShape.mStart, &mShape.mEnd, 0xFF00FF00, mShape.mRadius,
                lbl_80880960);
}

int ColliBox::Collide1(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                       unsigned int arg4) {
    if (count > 0 && fn_80051CD8(query, &mBound) != 0) {
        int hits = 0;
        for (int i = 0; i < 12; i++) {
            if (fn_80053254(entry, query, &mParts[i]) != 0) {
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

int ColliBox::Collide2(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                       unsigned int arg4) {
    if (count > 0 && fn_80051E90(query, &mBound) != 0) {
        int hits = 0;
        for (int i = 0; i < 12; i++) {
            if (fn_80054038(entry, query, &mParts[i]) != 0) {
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

int ColliBox::Collide3(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                       unsigned int arg4) {
    if (count > 0 && fn_800520F0(query, &mBound) != 0) {
        int hits = 0;
        for (int i = 0; i < 12; i++) {
            if (fn_8005691C(entry, query, &mParts[i]) != 0) {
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
    if (IsLoading__Q23atn10LoadHandleCFv(&mHandle) != 0) {
        return 1;
    }
    mData44 = fn_80472A34(&mHandle);
    return 0;
}

int ColliObject::Collide1(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                          unsigned int arg4) {
    if (fn_80051A88(query, &mBound) == 0) {
        return 0;
    }
    int hits = fn_80059B5C(entry, count, query, mData44, &mMatrix, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliObject::Collide2(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                          unsigned int arg4) {
    if (fn_80051B70(query, &mBound) == 0) {
        return 0;
    }
    int hits = fn_8005A084(entry, count, query, mData44, &mMatrix, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliObject::Collide3(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                          unsigned int arg4) {
    if (fn_80051C10(query, &mBound) == 0) {
        return 0;
    }
    int hits = fn_8005A5AC(entry, count, query, mData44, &mMatrix, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

void ColliObject::GetGridPos(ColliVec* vec) {
    struct Delta {
        float mX;
        float mY;
        float mZ;
    };
    float invW = lbl_80880964 / vec->mW;
    int gridZ = (int)(mBound.mRadius / vec->mW);
    Delta diff;
    diff.mZ = (mBound.mCenter.z - vec->mZ) * invW;
    diff.mX = (mBound.mCenter.x - vec->mX) * invW;
    diff.mY = (mBound.mCenter.y - vec->mY) * invW;
    mGridX = (int)diff.mX;
    mGridY = (int)diff.mZ;
    mGridZ = gridZ + 1;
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
    if (IsLoading__Q23atn10LoadHandleCFv(&mHandle) != 0) {
        return 1;
    }
    mData44 = fn_80472D64(&mHandle);
    return 0;
}

int ColliTree::Collide1(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005AAD4(entry, count, query, mData44);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliTree::Collide2(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005AD74(entry, count, query, mData44);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliTree::Collide3(ColliEntry* entry, int count, ColliQuery* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005B05C(entry, count, query, mData44);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

}  // namespace atn
