#pragma once
#ifndef NW4HBM_LYT_ANIMTRANSFORMBASIC_H
#define NW4HBM_LYT_ANIMTRANSFORMBASIC_H

#include "nw4hbm/lyt/AnimTransform.h"
#include "nw4hbm/lyt/ResourceAccessor.h"


namespace nw4hbm {
namespace lyt {

namespace res {

struct AnimationBlock {
    DataBlockHeader blockHeader;       // at 0x0
    unsigned short frameSize;          // at 0x8
    unsigned char loop;                // at 0xA
    unsigned char padding1;            // at 0xB
    unsigned short fileNum;            // at 0xC
    unsigned short animContNum;        // at 0xE
    unsigned int animContOffsetsOffset; // at 0x10
};

struct HermiteKey {
    float frame; // at 0x0
    float value; // at 0x4
    float slope; // at 0x8
};

struct StepKey {
    float frame;          // at 0x0
    unsigned short value; // at 0x4
    unsigned short padding; // at 0x6
};

struct AnimationInfo {
    unsigned int kind;     // at 0x0
    unsigned char num;     // at 0x4
    unsigned char padding[3]; // at 0x5
};

struct AnimationTarget {
    unsigned char id;         // at 0x0
    unsigned char target;     // at 0x1
    unsigned char curveType;  // at 0x2
    unsigned char padding1;   // at 0x3
    unsigned short keyNum;    // at 0x4
    unsigned short padding2;  // at 0x6
    unsigned int keyOffset;   // at 0x8
};

struct AnimationContent {
    char name[20];      // at 0x0
    unsigned char num;  // at 0x14
    unsigned char type; // at 0x15
    unsigned char padding[2]; // at 0x16
};

} // namespace res

namespace detail {

template <typename T>
inline T* ConvertOffsToPtr(unsigned char* pBase, unsigned int offset) {
    return (T*)(pBase + offset);
}
template <typename T>
inline const T* ConvertOffsToPtr(const unsigned char* pBase, unsigned int offset) {
    return (const T*)(pBase + offset);
}

inline const char* GetStrTableStr(const unsigned int* pStrTable, int idx) {
    return ConvertOffsToPtr<char>((const unsigned char*)pStrTable, pStrTable[idx]);
}

bool EqualsMaterialName(const char* pName1, const char* pName2);

} // namespace detail

class AnimTransformBasic : public AnimTransform {
public:
    AnimTransformBasic();
    virtual ~AnimTransformBasic();
    virtual void SetResource(const res::AnimationBlock* pRes, ResourceAccessor* pResAccessor);
    virtual void Bind(Pane* pPane, bool bRecursive);
    virtual void Bind(Material* pMaterial);
    virtual void Animate(unsigned long idx, Pane* pPane);
    virtual void Animate(unsigned long idx, Material* pMaterial);

    AnimationLink* GetAnimLinkAry() const { return mAnimLinkAry; }

protected:
    TPLPalette** mpFileResAry;   // at 0x14
    AnimationLink* mAnimLinkAry; // at 0x18
    unsigned short mAnimLinkNum; // at 0x1C
    unsigned short mPadding;     // at 0x1E
};

} // namespace lyt
} // namespace nw4hbm

#endif // NW4HBM_LYT_ANIMTRANSFORMBASIC_H
