#include "atn/ColliBase.h"

#include "atn/ColliBox.h"
#include "atn/ColliCapsule.h"
#include "atn/ColliData.h"
#include "atn/ColliObject.h"
#include "atn/ColliSphere.h"
#include "atn/ColliTree.h"
#include "atn/ColliUtil.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"

#include <revolution/GX.h>

// Starts at the constructor of ColliBase (0x80056DB8). The classes share one source file: their dtors are
// emitted together at the end (0x800593F4-0x80059660) and their vtables sit in reverse class
// order at 0x80777588-0x807776C8. Functions that are not written yet are left out.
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

void ColliSphere::Update(int arg0, int arg1, int arg2, int arg3) {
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

void ColliCapsule::Update(int arg0, int arg1, int arg2, int arg3) {
    atn::DrawHelper::instance_->fn_8006471C(mShape.mStart, mShape.mEnd, mShape.mRadius, 0.0f, 0xFF00FF00);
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
    matrix.Rotate(rotation);
    mBound.mMatrix = matrix;
    mBound.mHalfSize = halfSize;
    fn_800577D8();
}

void ColliBox::fn_800577D8() {
    Vector3 vertices[8];
    vertices[0].Set(-mBound.mHalfSize.x, -mBound.mHalfSize.y, -mBound.mHalfSize.z);
    vertices[1].Set(-mBound.mHalfSize.x, mBound.mHalfSize.y, -mBound.mHalfSize.z);
    vertices[2].Set(mBound.mHalfSize.x, -mBound.mHalfSize.y, -mBound.mHalfSize.z);
    vertices[3].Set(mBound.mHalfSize.x, mBound.mHalfSize.y, -mBound.mHalfSize.z);
    vertices[4].Set(-mBound.mHalfSize.x, -mBound.mHalfSize.y, mBound.mHalfSize.z);
    vertices[5].Set(-mBound.mHalfSize.x, mBound.mHalfSize.y, mBound.mHalfSize.z);
    vertices[6].Set(mBound.mHalfSize.x, -mBound.mHalfSize.y, mBound.mHalfSize.z);
    vertices[7].Set(mBound.mHalfSize.x, mBound.mHalfSize.y, mBound.mHalfSize.z);
    for (int i = 0; i < 8; i++) {
        vertices[i].fn_80011410(mBound.mMatrix);
    }
    fn_80057A78(&mParts[0], vertices[0], vertices[1], vertices[2]);
    fn_80057A78(&mParts[1], vertices[3], vertices[2], vertices[1]);
    fn_80057A78(&mParts[2], vertices[2], vertices[3], vertices[6]);
    fn_80057A78(&mParts[3], vertices[7], vertices[6], vertices[3]);
    fn_80057A78(&mParts[4], vertices[1], vertices[0], vertices[5]);
    fn_80057A78(&mParts[5], vertices[4], vertices[5], vertices[0]);
    fn_80057A78(&mParts[6], vertices[5], vertices[4], vertices[7]);
    fn_80057A78(&mParts[7], vertices[6], vertices[7], vertices[4]);
    fn_80057A78(&mParts[8], vertices[4], vertices[0], vertices[6]);
    fn_80057A78(&mParts[9], vertices[2], vertices[6], vertices[0]);
    fn_80057A78(&mParts[10], vertices[7], vertices[3], vertices[5]);
    fn_80057A78(&mParts[11], vertices[1], vertices[5], vertices[3]);
}

void ColliBox::fn_80057A78(ColliTriangle* triangle, const Vector3& vertex0, const Vector3& vertex1,
                           const Vector3& vertex2) {
    triangle->mVertex0 = vertex0;
    triangle->mVertex1 = vertex1;
    triangle->mVertex2 = vertex2;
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

void ColliBox::Update(int arg0, int arg1, int arg2, int arg3) {
    DrawHelper::instance_->fn_800629F0(Vector3(0.0f, 0.0f, 0.0f), mBound.mHalfSize, 0.0f, 0xFF00FF00, &mBound.mMatrix);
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
    int hits = fn_80059B5C(entry, count, *query, mData44, mMatrix, mask, arg4);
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
    int hits = fn_8005A084(entry, count, *query, mData44, mMatrix, mask, arg4);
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
    int hits = fn_8005A5AC(entry, count, *query, mData44, mMatrix, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

void ColliObject::Update(int arg0, int arg1, int arg2, int arg3) {
    if (mData44 != 0) {
        DrawHelper::instance_->fn_80062908(this, arg0, arg1, arg2, arg3, 0.0f);
    }
}

int ColliObject::fn_800584B4(int arg0, int arg1, int arg2) {
    return fn_800584D8(0, 0, 0, mData44->mNodes, arg0, arg1, arg2);
}

int ColliObject::fn_800584D8(int arg0, int arg1, int count, ColliNode* node, int arg4, int arg5, int arg6) {
    if (node->mMesh != 0 && node->mMesh->mTriangles != 0) {
        for (unsigned int i = 0; i < node->mMesh->mTriangleNum; i++) {
            const ColliTriangle& triangle = node->mMesh->mTriangles[i];
            Vector3 vertex0;
            Vector3 vertex1;
            Vector3 vertex2;
            vertex0.x = triangle.mVertex0.x;
            vertex0.y = triangle.mVertex0.y;
            vertex0.z = triangle.mVertex0.z;
            vertex1.x = triangle.mVertex1.x;
            vertex1.y = triangle.mVertex1.y;
            vertex1.z = triangle.mVertex1.z;
            vertex2.x = triangle.mVertex2.x;
            vertex2.y = triangle.mVertex2.y;
            vertex2.z = triangle.mVertex2.z;
            Matrix3x4 matrix(mMatrix);
            Vector3 translation = matrix.GetTranslation();
            matrix.fn_8010F668();
            vertex0 = translation + vertex0 * matrix;
            vertex1 = translation + vertex1 * matrix;
            vertex2 = translation + vertex2 * matrix;
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, 4);
            GXPosition3f32(vertex0.x, vertex0.y, vertex0.z);
            GXPosition3f32(vertex1.x, vertex1.y, vertex1.z);
            GXPosition3f32(vertex2.x, vertex2.y, vertex2.z);
            GXPosition3f32(vertex0.x, vertex0.y, vertex0.z);
            GXEnd();
            count += 3;
        }
    }
    if (node->mNext != 0) {
        count = fn_800584D8(arg0, arg1, count, node->mNext, arg4, arg5, arg6);
    }
    if (node->mChild != 0) {
        count = fn_800584D8(arg0, arg1, count, node->mChild, arg4, arg5, arg6);
    }
    return count;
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
    int hits = fn_8005AAD4(entry, count, *query, mData44, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliTree::Collide2(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005AD74(entry, count, *query, mData44, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

int ColliTree::Collide3(ColliEntry* entry, int count, ColliCapsuleShape* query, unsigned int mask,
                        unsigned int arg4) {
    int hits = fn_8005B05C(entry, count, *query, mData44, mask, arg4);
    for (int i = 0; i < hits; i++) {
        entry[i].mOwner = this;
    }
    return hits;
}

void ColliTree::Update(int arg0, int arg1, int arg2, int arg3) {
    if (mData44 != 0 && mData44->mRoot != 0) {
        DrawHelper::instance_->fn_8006297C(this, arg0, arg1, arg2, arg3, 1.0f);
    }
}

// Smaller and larger components of two vectors, inlined in 0x80058EE4. The names are descriptive.
inline Vector3 MinVector(const Vector3& a, const Vector3& b) {
    return Vector3(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z);
}

inline Vector3 MaxVector(const Vector3& a, const Vector3& b) {
    return Vector3(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z);
}

void ColliTree::fn_80058EE4(ColliVec* grid) {
    if (grid->mIsEnabled == 0) {
        grid->mIsEnabled = this;
        grid->mOrigin = mData44->mRoot->GetMin() + mData44->GetPosition();
        grid->mMax = mData44->mRoot->GetMax() + mData44->GetPosition();
        grid->mW = 20.0f;
        grid->mNum = (int)((grid->mMax.x - grid->mOrigin.x) / grid->mW) + 1;
    } else {
        Vector3 gridMin = grid->mOrigin;
        Vector3 gridMax = grid->mMax;
        Vector3 min = mData44->mRoot->GetMin() + mData44->GetPosition();
        Vector3 max = mData44->mRoot->GetMax() + mData44->GetPosition();
        grid->mOrigin = MinVector(gridMin, min);
        grid->mMax = MaxVector(gridMax, max);
        grid->mW = 20.0f;
        grid->mNum = (int)((grid->mMax.x - grid->mOrigin.x) / grid->mW) + 1;
    }
}

int ColliTree::fn_80059240(int arg0, int arg1, int arg2) {
    return fn_80059264(0, 0x30, 0, mData44->mRoot, arg0, arg1, arg2);
}

int ColliTree::fn_80059264(int arg0, int arg1, int count, ColliTreeNode* node, int arg4, int arg5, int arg6) {
    if (RenderManager::instance_->mCamera.mFrustum.fn_800502A8(node->mBox) == 0) {
        return count;
    }
    ColliTreeItem** items = node->mItems;
    if (items != 0) {
        unsigned int color = 0xFFFFFFFF;
        for (int i = 0; i < node->mItemNum; items++, i++) {
            const ColliTreeItem* item = *items;
            if (arg5 != 0) {
                if (item->mTransform != 0) {
                    color = item->mTransform->mField08;
                } else {
                    color = 0xFFFFFFFF;
                }
            }
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, 4);
            GXPosition3f32(item->mTriangle.mVertex0.x, item->mTriangle.mVertex0.y, item->mTriangle.mVertex0.z);
            GXColor1u32(color << 8 | color >> 24);
            GXPosition3f32(item->mTriangle.mVertex1.x, item->mTriangle.mVertex1.y, item->mTriangle.mVertex1.z);
            GXColor1u32(color << 8 | color >> 24);
            GXPosition3f32(item->mTriangle.mVertex2.x, item->mTriangle.mVertex2.y, item->mTriangle.mVertex2.z);
            GXColor1u32(color << 8 | color >> 24);
            GXPosition3f32(item->mTriangle.mVertex0.x, item->mTriangle.mVertex0.y, item->mTriangle.mVertex0.z);
            GXColor1u32(color << 8 | color >> 24);
            GXEnd();
            count += 3;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (node->mChildren[i] != 0) {
            count = fn_80059264(arg0, arg1, count, node->mChildren[i], arg4, arg5, arg6);
        }
    }
    return count;
}

}  // namespace atn
