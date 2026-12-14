#include "nw4hbm/lyt/AnimTransformBasic.h"

#include "nw4hbm/lyt/Layout.h"
#include "nw4hbm/lyt/Material.h"
#include "nw4hbm/lyt/Pane.h"
extern "C" const float lbl_80764534[3];

namespace nw4hbm {
namespace lyt {
namespace {

unsigned short GetStepCurveValue(float frame, const res::StepKey* keyArray, unsigned int keySize);
float GetHermiteCurveValue(float frame, const res::HermiteKey* keyArray, unsigned int keySize);

void AnimatePaneSRT(
    Pane* pPane, const res::AnimationInfo* pAnimInfo, const unsigned int* animTargetOffsets, float frame
) {
    for (int i = 0; i < pAnimInfo->num; i++) {
        const res::AnimationTarget* pAnimTarget =
            detail::ConvertOffsToPtr<res::AnimationTarget>((const unsigned char*)pAnimInfo, animTargetOffsets[i]);
        const res::HermiteKey* keys =
            detail::ConvertOffsToPtr<res::HermiteKey>((const unsigned char*)pAnimTarget, pAnimTarget->keyOffset);
        pPane->SetSRTElement(pAnimTarget->target, GetHermiteCurveValue(frame, keys, pAnimTarget->keyNum));
    }
}

void AnimateVisibility(
    Pane* pPane, const res::AnimationInfo* pAnimInfo, const unsigned int* animTargetOffsets, float frame
) {
    for (int i = 0; i < pAnimInfo->num; i++) {
        const res::AnimationTarget* pAnimTarget =
            detail::ConvertOffsToPtr<res::AnimationTarget>((const unsigned char*)pAnimInfo, animTargetOffsets[i]);
        const res::StepKey* keys =
            detail::ConvertOffsToPtr<res::StepKey>((const unsigned char*)pAnimTarget, pAnimTarget->keyOffset);
        pPane->SetVisible(GetStepCurveValue(frame, keys, pAnimTarget->keyNum) != 0);
    }
}

void AnimateVertexColor(
    Pane* pPane, const res::AnimationInfo* pAnimInfo, const unsigned int* animTargetOffsets, float frame
) {
    for (int i = 0; i < pAnimInfo->num; i++) {
        const res::AnimationTarget* pAnimTarget =
            detail::ConvertOffsToPtr<res::AnimationTarget>((const unsigned char*)pAnimInfo, animTargetOffsets[i]);
        const res::HermiteKey* keys =
            detail::ConvertOffsToPtr<res::HermiteKey>((const unsigned char*)pAnimTarget, pAnimTarget->keyOffset);
        float value = GetHermiteCurveValue(frame, keys, pAnimTarget->keyNum);
        value += lbl_80764534[0];
        unsigned char u8Val = (unsigned char)value;
        pPane->SetColorElement(pAnimTarget->target, u8Val);
    }
}

void AnimateMaterialColor(
    Material* pMaterial, const res::AnimationInfo* pAnimInfo, const unsigned int* animTargetOffsets, float frame
) {
    for (int i = 0; i < pAnimInfo->num; i++) {
        const res::AnimationTarget* pAnimTarget =
            detail::ConvertOffsToPtr<res::AnimationTarget>((const unsigned char*)pAnimInfo, animTargetOffsets[i]);
        const res::HermiteKey* keys =
            detail::ConvertOffsToPtr<res::HermiteKey>((const unsigned char*)pAnimTarget, pAnimTarget->keyOffset);
        float value = GetHermiteCurveValue(frame, keys, pAnimTarget->keyNum);
        value += lbl_80764534[0];
        short s16Val = (short)value;
        if (s16Val < -1024) {
            s16Val = -1024;
        }
        if (s16Val > 1023) {
            s16Val = 1023;
        }
        pMaterial->SetColorElement(pAnimTarget->target, s16Val);
    }
}

void AnimateTextureSRT(
    Material* pMaterial, const res::AnimationInfo* pAnimInfo, const unsigned int* animTargetOffsets, float frame
) {
    for (int i = 0; i < pAnimInfo->num; i++) {
        const res::AnimationTarget* pAnimTarget =
            detail::ConvertOffsToPtr<res::AnimationTarget>((const unsigned char*)pAnimInfo, animTargetOffsets[i]);
        if (pAnimTarget->id < pMaterial->GetTexSRTCap()) {
            const res::HermiteKey* keys =
                detail::ConvertOffsToPtr<res::HermiteKey>((const unsigned char*)pAnimTarget, pAnimTarget->keyOffset);
            pMaterial->SetTexSRTElement(
                pAnimTarget->id, pAnimTarget->target, GetHermiteCurveValue(frame, keys, pAnimTarget->keyNum)
            );
        }
    }
}

void AnimateTexturePattern(
    Material* pMaterial, const res::AnimationInfo* pAnimInfo, const unsigned int* animTargetOffsets, float frame,
    TPLPalette** tplFiles
) {
    for (int i = 0; i < pAnimInfo->num; i++) {
        const res::AnimationTarget* pAnimTarget =
            detail::ConvertOffsToPtr<res::AnimationTarget>((const unsigned char*)pAnimInfo, animTargetOffsets[i]);
        if (pAnimTarget->id < pMaterial->GetTextureNum()) {
            if (pAnimTarget->curveType == 0) {
                const res::StepKey* keys =
                    detail::ConvertOffsToPtr<res::StepKey>((const unsigned char*)pAnimTarget, pAnimTarget->keyOffset);
                unsigned short fileIdx = GetStepCurveValue(frame, keys, pAnimTarget->keyNum);
                pMaterial->ReplaceTexture(pAnimTarget->id, tplFiles[fileIdx]);
            }
        }
    }
}

void AnimateIndTexSRT(
    Material* pMaterial, const res::AnimationInfo* pAnimInfo, const unsigned int* animTargetOffsets, float frame
) {
    for (int i = 0; i < pAnimInfo->num; i++) {
        const res::AnimationTarget* pAnimTarget =
            detail::ConvertOffsToPtr<res::AnimationTarget>((const unsigned char*)pAnimInfo, animTargetOffsets[i]);
        if (pAnimTarget->id < pMaterial->GetIndTexSRTCap()) {
            const res::HermiteKey* keys =
                detail::ConvertOffsToPtr<res::HermiteKey>((const unsigned char*)pAnimTarget, pAnimTarget->keyOffset);
            pMaterial->SetIndTexSRTElement(
                pAnimTarget->id, pAnimTarget->target, GetHermiteCurveValue(frame, keys, pAnimTarget->keyNum)
            );
        }
    }
}

} // namespace

AnimTransformBasic::~AnimTransformBasic() {
    Layout::DeletePrimArray(mAnimLinkAry);
    Layout::DeletePrimArray(mpFileResAry);
}

void AnimTransformBasic::SetResource(const res::AnimationBlock* pRes, ResourceAccessor* pResAccessor) {
    mpRes = pRes;
    mpFileResAry = 0;
    if (mpRes->fileNum != 0) {
        mpFileResAry = (TPLPalette**)Layout::AllocMemory(mpRes->fileNum * sizeof(TPLPalette*));
        if (mpFileResAry) {
            const unsigned int* fileNameOffsets =
                detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)mpRes, sizeof(res::AnimationBlock));
            for (int i = 0; i < mpRes->fileNum; i++) {
                const char* fileName = detail::GetStrTableStr(fileNameOffsets, i);
                mpFileResAry[i] = (TPLPalette*)pResAccessor->GetResource('timg', fileName, 0);
            }
        }
    }

    mAnimLinkAry = (AnimationLink*)Layout::AllocMemory(pRes->animContNum * sizeof(AnimationLink));
    if (mAnimLinkAry) {
        mAnimLinkNum = pRes->animContNum;
        memset((unsigned char*)mAnimLinkAry, 0, pRes->animContNum * sizeof(AnimationLink));
        for (unsigned short i = 0; i < pRes->animContNum; i++) {
            new (&mAnimLinkAry[i]) AnimationLink();
        }
    }
}

void AnimTransformBasic::Bind(Pane* pPane, bool bRecursive) {
    const unsigned int* animContOffsets =
        detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)mpRes, mpRes->animContOffsetsOffset);
    for (unsigned short i = 0; i < mpRes->animContNum; i++) {
        const res::AnimationContent& animCont =
            *detail::ConvertOffsToPtr<res::AnimationContent>((const unsigned char*)mpRes, animContOffsets[i]);
        if (animCont.type == 0) {
            Pane* pFindPane = pPane->FindPaneByName(animCont.name, bRecursive);
            if (pFindPane) {
                AnimationLink* pAnimLink = &mAnimLinkAry[i];
                pAnimLink->mAnimTrans = this;
                pAnimLink->mIdx = i;
                pFindPane->AddAnimationLink(&mAnimLinkAry[i]);
            }
        } else {
            Material* pFindMat = pPane->FindMaterialByName(animCont.name, bRecursive);
            if (pFindMat) {
                AnimationLink* pAnimLink = &mAnimLinkAry[i];
                pAnimLink->mAnimTrans = this;
                pAnimLink->mIdx = i;
                pFindMat->AddAnimationLink(&mAnimLinkAry[i]);
            }
        }
    }
}

void AnimTransformBasic::Bind(Material* pMaterial) {
    const unsigned int* animContOffsets =
        detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)mpRes, mpRes->animContOffsetsOffset);
    for (unsigned short i = 0; i < mpRes->animContNum; i++) {
        const res::AnimationContent& animCont =
            *detail::ConvertOffsToPtr<res::AnimationContent>((const unsigned char*)mpRes, animContOffsets[i]);
        if (animCont.type == 1) {
            if (detail::EqualsMaterialName(pMaterial->GetName(), animCont.name)) {
                AnimationLink* pAnimLink = &mAnimLinkAry[i];
                pAnimLink->mAnimTrans = this;
                pAnimLink->mIdx = i;
                pMaterial->AddAnimationLink(pAnimLink);
            }
        }
    }
}

void AnimTransformBasic::Animate(unsigned long idx, Pane* pPane) {
    unsigned int animContOffset =
        detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)mpRes, mpRes->animContOffsetsOffset)[idx];
    const res::AnimationContent* pAnimCont =
        detail::ConvertOffsToPtr<res::AnimationContent>((const unsigned char*)mpRes, animContOffset);
    const unsigned int* animInfoOffsets =
        detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)pAnimCont, sizeof(res::AnimationContent));

    for (int i = 0; i < pAnimCont->num; i++) {
        const res::AnimationInfo* pAnimInfo =
            detail::ConvertOffsToPtr<res::AnimationInfo>((const unsigned char*)pAnimCont, animInfoOffsets[i]);
        const unsigned int* animTargetOffsets =
            detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)pAnimInfo, sizeof(res::AnimationInfo));
        switch (pAnimInfo->kind) {
            case 'RLPA': AnimatePaneSRT(pPane, pAnimInfo, animTargetOffsets, mFrame); break;
            case 'RLVI': AnimateVisibility(pPane, pAnimInfo, animTargetOffsets, mFrame); break;
            case 'RLVC': AnimateVertexColor(pPane, pAnimInfo, animTargetOffsets, mFrame); break;
            default: break;
        }
    }
}

void AnimTransformBasic::Animate(unsigned long idx, Material* pMaterial) {
    unsigned int animContOffset =
        detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)mpRes, mpRes->animContOffsetsOffset)[idx];
    const res::AnimationContent* pAnimCont =
        detail::ConvertOffsToPtr<res::AnimationContent>((const unsigned char*)mpRes, animContOffset);
    const unsigned int* animInfoOffsets =
        detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)pAnimCont, sizeof(res::AnimationContent));

    for (int i = 0; i < pAnimCont->num; i++) {
        const res::AnimationInfo* pAnimInfo =
            detail::ConvertOffsToPtr<res::AnimationInfo>((const unsigned char*)pAnimCont, animInfoOffsets[i]);
        const unsigned int* animTargetOffsets =
            detail::ConvertOffsToPtr<unsigned int>((const unsigned char*)pAnimInfo, sizeof(res::AnimationInfo));
        switch (pAnimInfo->kind) {
            case 'RLMC': AnimateMaterialColor(pMaterial, pAnimInfo, animTargetOffsets, mFrame); break;
            case 'RLTS': AnimateTextureSRT(pMaterial, pAnimInfo, animTargetOffsets, mFrame); break;
            case 'RLTP':
                if (mpFileResAry) {
                    AnimateTexturePattern(pMaterial, pAnimInfo, animTargetOffsets, mFrame, mpFileResAry);
                }
                break;
            case 'RLIM': AnimateIndTexSRT(pMaterial, pAnimInfo, animTargetOffsets, mFrame); break;
            default: break;
        }
    }
}

} // namespace lyt
} // namespace nw4hbm
