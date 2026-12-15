#include "atn/D3AnimeInstance.h"

extern "C" {
void memcpy(float* dst, float* src, unsigned int size);
void PSMTXScale(float mtx[3][4], float x, float y, float z);
void PSMTXConcat(float a[3][4], float b[3][4], float c[3][4]);
}

namespace atn {

extern int* gD3AnimeGlobal;

D3AnimeInstance::~D3AnimeInstance() {
}

int D3AnimeInstance::CheckState() {
    int result;

    if (mWord104.bits.mState == 1 && mModel != 0) {
        if ((mModel->mFlags & 2) == 2) {
            mModel->SetTaskPause(0);
            mModel->mFlags |= 4;
            mWord104.bits.mState = 2;
            result = 0;
        } else {
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}

int D3AnimeInstance::Start() {
    mWord104.bits.mState = 1;
    mModel = D3InstanceCreateModel(this, mName);
    mModel->mField4E = 0;
    mModel->SetTaskPause(1);
    return 1;
}

D3AnimeInstanceTask* D3AnimeInstance::GetModel() {
    if (mWord104.bits.mState == 1) {
        return 0;
    }
    return mModel;
}

bool D3AnimeInstance::Query() {
    bool paused;
    if (mWord104.bits.mState == 1 && mModel != 0) {
        if ((mModel->mFlags & 2) == 2) {
            mModel->SetTaskPause(0);
            mModel->mFlags |= 4;
            mWord104.bits.mState = 2;
            paused = false;
        } else {
            paused = true;
        }
    } else {
        paused = false;
    }
    return !paused;
}

void D3AnimeInstance::LoopExecute() {
    bool paused;
    if (mWord104.bits.mState == 1 && mModel != 0) {
        if ((mModel->mFlags & 2) == 2) {
            mModel->SetTaskPause(0);
            mModel->mFlags |= 4;
            mWord104.bits.mState = 2;
            paused = false;
        } else {
            paused = true;
        }
    } else {
        paused = false;
    }
    if (paused) return;
}

void D3AnimeInstance::Draw() {
    D3InstanceMtx scaleMtx;
    D3InstanceMtx concatMtx;
    float vec[4];
    float vec4[4];
    double angle;

    if (CheckState()) {
        return;
    }

    memcpy(&mMtx.m[0][0], &mRotMtx.m[0][0], sizeof(mMtx.m));
    mMtx.m[0][3] = mTrans[0];
    mMtx.m[1][3] = mTrans[1];
    mMtx.m[2][3] = mTrans[2];

    PSMTXScale(scaleMtx.m, mScale[0], mScale[1], mScale[2]);
    PSMTXConcat(mMtx.m, scaleMtx.m, concatMtx.m);
    memcpy(&mMtx.m[0][0], &concatMtx.m[0][0], sizeof(mMtx.m));

    if (mModel != 0) {
        D3InstanceApplyMatrix(mModel, &concatMtx.m[0][0]);
    }

    if (mWord104.bits.mFieldA == 0) {
        return;
    }
    vec[0] = mTrans[0] + 300.0f;
    vec[1] = mTrans[1] + 300.0f;
    vec[2] = mTrans[2] + 0.0f;
    vec4[0] = vec[0];
    vec4[1] = vec[1];
    vec4[2] = vec[2];
    angle = D3CalcAngle(180000.0, gD3AnimeGlobal, vec);
    vec4[3] = (float)angle;
    if (!D3CheckVisible(gD3AnimeGlobal + 0x81, vec4)) {
        DrawSub();
    }
}

} // namespace atn
