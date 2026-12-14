#include "nw4hbm/lyt/Layout.h"

#include "nw4hbm/lyt/AnimTransformBasic.h"
#include "nw4hbm/lyt/Pane.h"
#include "nw4hbm/lyt/TextBox.h"
extern "C" const float lbl_80764550[3];
extern "C" const float lbl_80764554[3];
extern "C" const nw4hbm::lyt::detail::RuntimeTypeInfo lbl_807CA210[3];

namespace nw4hbm {
namespace lyt {
namespace {

static inline bool IsDerivedFrom(const detail::RuntimeTypeInfo* pInfo, const detail::RuntimeTypeInfo* pBase) {
    for (const detail::RuntimeTypeInfo* pIt = pInfo; pIt != 0; pIt = pIt->mParentTypeInfo) {
        if (pIt == pBase) {
            return true;
        }
    }
    return false;
}

static inline void SetTagProcessorImpl(Pane* pPane, ut::TagProcessorBase<wchar_t>* pTagProcessor) {
    if (IsDerivedFrom(pPane->GetRuntimeTypeInfo(), &lbl_807CA210[0])) {
        ((TextBox*)pPane)->SetTagProcessor(pTagProcessor);
    }
    for (ut::LinkList<Pane, 4>::Iterator it = pPane->GetChildList()->GetBeginIter();
         it != pPane->GetChildList()->GetEndIter(); ++it) {
        SetTagProcessorImpl(&*it, pTagProcessor);
    }
}

static inline unsigned int GetSignatureInt(const char* pKind) {
    return *(const unsigned int*)pKind;
}

} // namespace

Layout::~Layout() {
    DeleteObj(mpGroupContainer);
    if (mpRootPane && !mpRootPane->IsUserAllocated()) {
        DeleteObj(mpRootPane);
    }
    ut::LinkList<AnimTransform, 4>::Iterator it = mAnimTransList.GetBeginIter();
    while (it != mAnimTransList.GetEndIter()) {
        ut::LinkList<AnimTransform, 4>::Iterator currIt = it++;
        mAnimTransList.Erase(currIt);
        AnimTransform* pAnimTrans = &*currIt;
        DeleteObj(pAnimTrans);
    }
}

bool Layout::Build(const ResBuffer* pLytRes, ResourceAccessor* pResAcsr) {
    const res::BinaryFileHeader* pFileHead = (const res::BinaryFileHeader*)pLytRes;
    if (!detail::TestFileHeader(*pFileHead, 'RLYT')) {
        return false;
    }

    ResBlockSet resBlockSet = {0, 0, 0, pResAcsr};
    Pane* pParentPane = 0;
    Pane* pLastPane = 0;
    bool bReadRootGroup = false;
    int groupNestLevel = 0;

    const unsigned char* pBase = (const unsigned char*)pLytRes;
    const unsigned char* dataPtr = pBase + pFileHead->headerSize;
    for (int i = 0; i < pFileHead->dataBlocks; i++) {
        const res::DataBlockHeader* pDataBlockHead = (const res::DataBlockHeader*)dataPtr;
        switch (GetSignatureInt(pDataBlockHead->kind)) {
            case 'lyt1': {
                const res::Layout* pResLyt = (const res::Layout*)dataPtr;
                mLayoutSize = pResLyt->layoutSize;
                mbOriginCenter = pResLyt->originType != 0;
            } break;
            case 'txl1':
                resBlockSet.pTextureList = (const res::TextureList*)dataPtr;
                break;
            case 'fnl1':
                resBlockSet.pFontList = (const res::FontList*)dataPtr;
                break;
            case 'mat1':
                resBlockSet.pMaterialList = (const res::MaterialList*)dataPtr;
                break;
            case 'wnd1':
            case 'pan1':
            case 'pic1':
            case 'txt1':
            case 'bnd1': {
                Pane* pPane = BuildPaneObj((long)GetSignatureInt(pDataBlockHead->kind), (const ResBuffer*)dataPtr, resBlockSet);
                if (pPane) {
                    if (mpRootPane == 0) {
                        mpRootPane = pPane;
                    }
                    if (pParentPane) {
                        pParentPane->AppendChild(pPane);
                    }
                    pLastPane = pPane;
                }
            } break;
            case 'usd1':
                pLastPane->SetExtUserDataList(dataPtr);
                break;
            case 'pas1':
                pParentPane = pLastPane;
                break;
            case 'pae1':
                pLastPane = pParentPane;
                pParentPane = pLastPane->GetParent();
                break;
            case 'grp1':
                if (!bReadRootGroup) {
                    bReadRootGroup = true;
                    mpGroupContainer = NewObj<GroupContainer>();
                } else {
                    if (mpGroupContainer && groupNestLevel == 1) {
                        Group* pGroup = NewObj<Group>((const res::Group*)dataPtr, mpRootPane);
                        if (pGroup) {
                            mpGroupContainer->AppendGroup(pGroup);
                        }
                    }
                }
                break;
            case 'grs1':
                groupNestLevel++;
                break;
            case 'gre1':
                groupNestLevel--;
                break;
            default: break;
        }
        dataPtr = dataPtr + pDataBlockHead->size;
    }
    return true;
}

AnimTransform* Layout::CreateAnimTransform(const ResBuffer* pAnimRes, ResourceAccessor* pResAcsr) {
    const res::BinaryFileHeader* pFileHead = (const res::BinaryFileHeader*)pAnimRes;
    if (!detail::TestFileVersion(*pFileHead)) {
        return 0;
    }

    const unsigned char* pBase = (const unsigned char*)pAnimRes;
    const unsigned char* dataPtr = pBase + pFileHead->headerSize;
    AnimTransform* pAnimTrans = 0;
    for (int i = 0; i < pFileHead->dataBlocks; i++) {
        const res::DataBlockHeader* pDataBlockHead = (const res::DataBlockHeader*)dataPtr;
        if (GetSignatureInt(pDataBlockHead->kind) == 'pan1') {
            switch (GetSignatureInt(pFileHead->signature)) {
                case 'RLAN':
                case 'RLPA':
                case 'RLVI':
                case 'RLVC':
                case 'RLMC':
                case 'RLTS':
                case 'RLTP': {
                    AnimTransformBasic* pAnimBasic = NewObj<AnimTransformBasic>();
                    if (pAnimBasic) {
                        pAnimBasic->SetResource((const res::AnimationBlock*)dataPtr, pResAcsr);
                        pAnimTrans = pAnimBasic;
                    }
                } break;
                default: break;
            }
            if (pAnimTrans) {
                mAnimTransList.PushBack(pAnimTrans);
            }
        }
        dataPtr = dataPtr + pDataBlockHead->size;
    }
    return pAnimTrans;
}

void Layout::BindAnimation(AnimTransform* pAnimTrans) {
    if (!mpRootPane) {
        return;
    }
    mpRootPane->BindAnimation(pAnimTrans, true);
}

void Layout::UnbindAnimation(AnimTransform* pAnimTrans) {
    if (!mpRootPane) {
        return;
    }
    mpRootPane->UnbindAnimation(pAnimTrans, true);
}

void Layout::UnbindAllAnimation() {
    UnbindAnimation(0);
}

void Layout::SetAnimationEnable(AnimTransform* pAnimTrans, bool bEnable) {
    if (!mpRootPane) {
        return;
    }
    mpRootPane->SetAnimationEnable(pAnimTrans, bEnable, true);
}

void Layout::CalculateMtx(const DrawInfo& drawInfo) {
    if (!mpRootPane) {
        return;
    }
    mpRootPane->CalculateMtx(drawInfo);
}

void Layout::Draw(const DrawInfo& drawInfo) {
    if (!mpRootPane) {
        return;
    }
    mpRootPane->Draw(drawInfo);
}

void Layout::Animate(unsigned long option) {
    if (!mpRootPane) {
        return;
    }
    mpRootPane->Animate(option);
}

Rect Layout::GetLayoutRect() const {
    if (mbOriginCenter == 1) {
        return Rect(
            -mLayoutSize.width * lbl_80764554[0], mLayoutSize.height * lbl_80764554[0],
            mLayoutSize.width * lbl_80764554[0], -mLayoutSize.height * lbl_80764554[0]
        );
    }
    return Rect(lbl_80764550[0], lbl_80764550[0], mLayoutSize.width, mLayoutSize.height);
}

void Layout::SetTagProcessor(ut::TagProcessorBase<wchar_t>* pTagProcessor) {
    SetTagProcessorImpl(mpRootPane, pTagProcessor);
}

} // namespace lyt
} // namespace nw4hbm
