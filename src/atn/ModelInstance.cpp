extern "C" char lbl_80778958[];
#include "atn/ModelInstance.h"

namespace atn {
struct ModelInstanceGlobal2 {
    unsigned char pad0[0x1D0];
    ModelInstanceMatrix* mMatrixPtr;  // +0x1D0
};
}  // namespace atn

extern "C" {
extern atn::ModelInstanceGlobal* lbl_8087EFB4;
extern atn::ModelInstanceMatrix* lbl_8087EF40;
extern atn::ModelInstanceGlobal2* lbl_8087EFA8;
int fn_800C0A50(atn::RenderParam* pParam, atn::ModelInstanceSubData* pSub);
atn::ModelInstanceMatrix* fn_800C122C(atn::ModelInstanceGlobal* pGlobal, float* pPos);
int fn_8009F4AC(atn::ModelInstance* pInstance, atn::ModelInstanceInner* pInner);
}  // extern "C"

extern "C" int fn_8009F444(atn::ModelInstance* pInstance, atn::ModelInstanceInner* pInner) {
    return fn_8009F4AC(pInstance, pInner);
}

extern "C" int fn_8009F448(atn::ModelInstance* pInstance, atn::ModelInstanceInner* pInner) {
    (void)pInstance;
    atn::ModelInstanceMatrix* pDst = pInner->mEntries;
    atn::ModelInstanceMatrix* pSrc = lbl_8087EF40;
    int offset = 0;
    for (int i = 0; i < pInner->mEntryCount; i++) {
        *pDst = *pSrc;
        pDst++;
        pSrc++;
        offset += 0x30;
    }
    return offset;
}

namespace atn {

ModelInstance::~ModelInstance() {
    ((char**)this)[0] = lbl_80778958;
    m_pTarget->mRefCount--;
}

int ModelInstance::VFunc01() {
    return 1;
}

int ModelInstance::VFunc03() {
    return 1;
}

void ModelInstance::VFunc05() {}

void ModelInstance::VFunc04(RenderParam* pParam) {
    if (m_pTarget->mInner.mTypeWord.mType == 8) {
        if (mFlagByte.mBit7 != 0) {
            if (lbl_8087EFA8->mMatrixPtr != 0) {
                mFlagByte.mBit7 = fn_800C0A50(pParam, &mSubData) & 1;
            }
        }
    }
}

void ModelInstance::Render(RenderParam* pParam) {
    ModelInstanceInner* pInner = &m_pTarget->mInner;
    switch (pParam->mKind) {
    case 0:
        if (mFlagByte.mBit6 == 0) {
            return;
        }
        break;
    case 4:
        if (mFlagByte.mBit5 == 0) {
            return;
        }
        break;
    case 6:
    case 8:
        if (mFlagByte.mBit7 == 0) {
            return;
        }
        break;
    default:
        break;
    }

    ModelInstanceCallbackBlock block;
    if (pInner->mTypeWord.mType == 8) {
        block.mPfn1 = &fn_8009F444;
        block.mPfn2 = &fn_8009F448;
        block.mInstance = this;
        block.mInner = pInner;
        pInner->mFlags |= mFlags;
        pInner->mMtx = mMtx;
        pInner->mCallbackPfn[0] = block.mPfn1;
        pInner->mCallbackPfn[1] = block.mPfn2;
        pInner->mCallbackInstance = block.mInstance;
        pInner->mCallbackInner = block.mInner;
        pInner->mDrawCount = mDrawNum;
        if (mDrawNum >= pInner->mTypeWord.mSubType) {
            pInner->mDrawCount = pInner->mTypeWord.mSubType - 1;
        }
        if (pInner == &m_pTarget->mInner) {
            ModelInstanceMatrix* pMat = pInner->mMatrixPtr;
            if (pMat == 0) {
                pMat = lbl_8087EFB4->mDefaultMatrixPtr;
            }
            mMatrixPtr3 = pMat;
            ModelInstanceMatrix* pNew = mMatrixPtr2;
            if (mMatrixPtr2 == 0) {
                ModelInstanceVec4 tmp = mPosVec;
                pNew = fn_800C122C(lbl_8087EFB4, (float*)&tmp);
                mMatrixPtr2 = pNew;
            }
            pInner->mMatrixPtr = pNew;
        }
    }

    pInner->Render(pParam);
    pInner->mCallbackPfn[0] = 0;
    pInner->mCallbackPfn[1] = 0;
    pInner->mCallbackInstance = 0;
    pInner->mCallbackInner = 0;
    block.mPad[0] = 0;
    block.mPad[1] = 0;
    block.mPad[2] = 0;
    block.mPad[3] = 0;
    if (pInner == &m_pTarget->mInner) {
        pInner->mMatrixPtr = mMatrixPtr3;
    }
    pInner->mFlags &= ~mFlags;
}

}  // namespace atn
