#include "atn/D3AnimeInstance.h"

#include "MemoryTag.h"
#include "atn/DrawHelper.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/Sphere.h"

#include <float.h>
#include <math.h>
#include <string.h>

namespace atn {

D3AnimeInstance* D3AnimeInstance::SetTask(Task* parent, const char* name, int noWait) {
    if (parent != 0) {
        return new (MEMORY_TAG_8, "", "", 0) D3AnimeInstance(parent, name, noWait);
    }
    return 0;
}

D3AnimeInstance::D3AnimeInstance(Task* parent, const char* name, int flag)
    : Task(parent), mModel(0), mTrans(0.0f, -10000.0f, 0.0f), mScale(1.0f, 1.0f, 1.0f) {
    mWord104.bits.mState = 0;
    mWord104.bits.mVisible = 1;
    mWord104.bits.mFlag9 = 0;
    mWord104.bits.mFlag10 = 1;
    memset(mName, 0, sizeof(mName));
    mRotMtx.SetIdentity();
    mMtx.SetIdentity();
    strcpy(mName, name);
    if (flag != 0) {
        Start(0);
    }
}

D3AnimeInstance::~D3AnimeInstance() {
}

int D3AnimeInstance::CheckState() {
    if (mWord104.bits.mState == 1 && mModel != 0) {
        if (mModel->IsQueriedTask()) {
            mModel->SetTaskPause(0);
            mModel->FreezeTask();
            mWord104.bits.mState = 2;
            return 0;
        }
        return 1;
    }
    return 0;
}

int D3AnimeInstance::Start(int) {
    mWord104.bits.mState = 1;
    mModel = D2A_TaskInstanceBase<32, 8>::SetTask(this, mName);
    mModel->mVisible = 0;
    mModel->SetTaskPause(1);
    return 1;
}

D2A_TaskInstanceBase<32, 8>* D3AnimeInstance::GetModel() {
    if (mWord104.bits.mState == 1) {
        return 0;
    }
    return mModel;
}

bool D3AnimeInstance::Query() {
    return !CheckState();
}

void D3AnimeInstance::LoopExecute() {
    if (CheckState()) {
        return;
    }
}

void D3AnimeInstance::Draw() {
    if (CheckState()) {
        return;
    }

    mMtx = mRotMtx;
    mMtx.SetTranslation(mTrans);
    mMtx.fn_80372754(mScale);

    if (mModel != 0) {
        mModel->AdvanceTimer();
    }

    if (mWord104.bits.mVisible == 0) {
        return;
    }

    const Frustum& frustum = RenderManager::instance_->GetCamera().GetFrustum();
    Vector3 offset(300.0f, 300.0f, 0.0f);
    Vector3 center = mTrans + offset;
    Sphere sphere;
    sphere.mCenter = center;
    sphere.mRadius = (float)sqrt(180000.0);
    bool outside = frustum.fn_8004FF58(sphere) == 0;
    if (!outside) {
        fn_80203328();
    }
}

void D3AnimeInstance::fn_8020303C(const Matrix3x4& matrix) {
    mScale = GetScale(matrix);
    mTrans = GetTranslation(matrix);
    mRotMtx = matrix;
    mRotMtx.fn_8010F668();

    Vector3 invScale;
    invScale.x = fabsf(mScale.x) < FLT_EPSILON ? 0.0f : 1.0f / mScale.x;
    invScale.y = fabsf(mScale.y) < FLT_EPSILON ? 0.0f : 1.0f / mScale.y;
    invScale.z = fabsf(mScale.z) < FLT_EPSILON ? 0.0f : 1.0f / mScale.z;
    mRotMtx.fn_80372754(invScale);
}

void D3AnimeInstance::fn_80203260() {
    mMtx = mRotMtx;
    mMtx.SetTranslation(mTrans);
    mMtx.fn_80372754(mScale);
}

void D3AnimeInstance::fn_80203328() {
    float width = (float)GraphicsDevice::GetInstance()->GetWidth();
    float height = (float)GraphicsDevice::GetInstance()->GetHeight();

    Matrix3x4 savedView = DrawHelper::GetInstance()->mUnkD4;
    Matrix3x4 viewMtx = RenderManager::GetInstance()->GetCamera().mViewMtx;
    DrawHelper::GetInstance()->mUnkD4 = viewMtx;

    int savedLayer = DrawHelper::GetInstance()->mUnkA0;
    Matrix3x4 savedMatrix = DrawHelper::GetInstance()->mMatrix;

    Matrix3x4 mat;
    if (mWord104.bits.mFlag9 != 0) {
        mat = ScaleMatrix(1.0f, -1.0f, 1.0f);
        mat.Translate(0.5f * -width, 0.5f * -height, -0.001f);
    } else {
        mat = ScaleMatrix(1.0f, -1.0f, 1.0f);
    }
    mat.fn_801495E8(mMtx);

    if (mWord104.bits.mFlag9 != 0) {
        mat = ScaleMatrix(1.0f, -1.0f, 1.0f);
        mat.Translate(0.5f * -width, 0.5f * -height, 0.0f);
    } else {
        mat = ScaleMatrix(1.0f, -1.0f, 1.0f);
    }
    mat.fn_801495E8(mMtx);

    Vector3 verts[4];
    verts[0] = Vector3(0.0f, 0.0f, 0.0f) * mat;
    verts[1] = Vector3(1.0f, 0.0f, 0.0f) * mat;
    verts[2] = Vector3(0.0f, 1.0f, 0.0f) * mat;
    verts[3] = Vector3(1.0f, 1.0f, 0.0f) * mat;

    DrawHelper::GetInstance()->mUnkA0 = 13;
    DrawHelper::GetInstance()->mMatrix = mat;

    if (mModel != 0) {
        mModel->DrawTask();
    }

    DrawHelper::GetInstance()->mUnkA0 = savedLayer;
    DrawHelper::GetInstance()->mMatrix = savedMatrix;
    DrawHelper::GetInstance()->mUnkD4 = savedView;
}

} // namespace atn
