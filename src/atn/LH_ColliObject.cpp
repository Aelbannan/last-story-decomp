#include "atn/LH_ColliObject.h"
#include "atn/ColliData.h"
#include "atn/LoadColliObject.h"
#include "atn/Loader.h"
#include "atn/MatrixUtil.h"
#include "atn/Vector3.h"

#include "atn/MathConstant.h"
#include "HcColliObjectReader.h"

namespace atn {

LoadColliObject::LoadColliObject(const char* name) : LoadCore(name), mObjectData(0) {
    mBound.mCenter.x = 0.0f;
    mBound.mCenter.y = 0.0f;
    mBound.mCenter.z = 0.0f;
    mBound.mRadius = 0.0f;
}

LoadColliObject::~LoadColliObject() {}

void LoadColliObject::VFunc01() {
    if (mState == 2) {
        HcColliObjectReader reader(mBuffer);
        mObjectData = reader.mObjectData;
        fn_80472424(mObjectData->mNodes, lbl_807C7060, Vector3(1.0f, 1.0f, 1.0f));
        SetState(3);
    }
}

void LoadColliObject::fn_80472424(const ColliNode* node, const Matrix3x4& matrix, const Vector3& scale) {
    for (; node != 0; node = node->mNext) {
        const ColliMesh* mesh = node->mMesh;
        Vector3 nodeScale = scale;
        Matrix3x4 nodeMatrix = matrix;
        if (node->mFlags & ColliNode::FLAG_TRANSLATE) {
            nodeMatrix.Translate(node->mTranslation[0], node->mTranslation[1], node->mTranslation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_ROTATE) {
            nodeMatrix.fn_801496A8(node->mRotation[0], node->mRotation[1], node->mRotation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_SCALE) {
            nodeMatrix.Scale(node->mScale[0], node->mScale[1], node->mScale[2]);
            nodeScale.x *= node->mScale[0];
            nodeScale.y *= node->mScale[1];
            nodeScale.z *= node->mScale[2];
        }
        if (mesh != 0) {
            // The same size as in 0x80059BAC.
            float size = 1.01f * (0.57735027f * nodeScale.fn_8000D3A4());
            Sphere bound;
            Vector3 center;
            center.x = mesh->mCenter[0];
            center.y = mesh->mCenter[1];
            center.z = mesh->mCenter[2];
            center.fn_80011410(nodeMatrix);
            bound.mCenter = center;
            bound.mRadius = mesh->mRadius * size;
            // Extends the bounding sphere so that it contains this one.
            if (bound.mRadius > 0.0f) {
                if (fabsf(mBound.mRadius) < FLT_EPSILON) {
                    mBound = bound;
                } else {
                    float rate = mBound.mRadius / (mBound.mRadius + bound.mRadius);
                    Vector3 boundCenter = Lerp(bound.mCenter, mBound.mCenter, rate);
                    float radius = MAX(bound.mRadius + (bound.mCenter - boundCenter).fn_8000D3A4(),
                                       mBound.mRadius + (mBound.mCenter - boundCenter).fn_8000D3A4());
                    mBound.mCenter = boundCenter;
                    mBound.mRadius = radius;
                }
            }
        }
        if (node->mChild != 0) {
            fn_80472424(node->mChild, nodeMatrix, nodeScale);
        }
    }
}

ColliObjectData* LH_ColliObject::fn_80472A34() const {
    return mCore != 0 ? ((LoadColliObject*)mCore)->mObjectData : 0;
}

void LH_ColliObject::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadColliObject>(name, 1);
}

Sphere* LH_ColliObject::fn_80472C90() const {
    return mCore != 0 ? &((LoadColliObject*)mCore)->mBound : 0;
}

} // namespace atn
