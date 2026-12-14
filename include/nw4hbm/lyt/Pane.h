#pragma once
#ifndef NW4HBM_LYT_PANE_H
#define NW4HBM_LYT_PANE_H

#include "nw4hbm/lyt/AnimTransform.h"
#include "nw4hbm/lyt/detail/PaneBase.h"

namespace nw4hbm {
namespace ut {
class Color;
class Rect;
} // namespace ut

namespace lyt {


namespace detail {
struct RuntimeTypeInfo {
    const RuntimeTypeInfo* mParentTypeInfo; // at 0x0
};
} // namespace detail
class DrawInfo;
class Material;

namespace detail {
class PaneLink;
} // namespace detail

class Pane : public detail::PaneBase {
public:
    virtual ~Pane();
    virtual const detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const;
    virtual void CalculateMtx(const DrawInfo& pInfo);
    virtual void Draw(const DrawInfo& pInfo);
    virtual void DrawSelf(const DrawInfo& pInfo);
    virtual void Animate(unsigned long option);
    virtual void AnimateSelf(unsigned long option);
    virtual ut::Color GetVtxColor(unsigned long idx) const;
    virtual void SetVtxColor(unsigned long idx, ut::Color color);
    virtual unsigned char GetColorElement(unsigned long idx) const;
    virtual void SetColorElement(unsigned long idx, unsigned char value);
    virtual unsigned char GetVtxColorElement(unsigned long idx) const;
    virtual void SetVtxColorElement(unsigned long idx, unsigned char value);
    virtual Pane* FindPaneByName(const char* pName, bool bRecursive);
    virtual Material* FindMaterialByName(const char* pName, bool bRecursive);
    virtual void BindAnimation(AnimTransform* pAnimTrans, bool bRecursive);
    virtual void UnbindAnimation(AnimTransform* pAnimTrans, bool bRecursive);
    virtual void UnbindAllAnimation(bool bRecursive);
    virtual void UnbindAnimationSelf(AnimTransform* pAnimTrans);
    virtual AnimationLink* FindAnimationLink(AnimTransform* pAnimTrans);
    virtual void SetAnimationEnable(AnimTransform* pAnimTrans, bool bEnable, bool bRecursive);
    virtual Material* GetMaterial() const;
    virtual void LoadMtx(const DrawInfo& pInfo);

    void AddAnimationLink(AnimationLink* pAnimLink);
    inline ut::LinkList<Pane, 4>* GetChildList() { return &mChildList; }
    inline const ut::LinkList<Pane, 4>* GetChildList() const { return &mChildList; }
    void AppendChild(Pane* pChild);
    void SetExtUserDataList(const unsigned char* pRes);
    AnimationLink* FindAnimationLinkSelf(AnimTransform* pAnimTrans);
    bool IsUserAllocated() const { return mbUserAllocated; }

    void SetSRTElement(unsigned int idx, float f) {
        ((float*)&mTranslate)[idx] = f;
    }
    void SetVisible(bool bVisible) {
        mFlag = (unsigned char)((mFlag & ~1) | (bVisible ? 1 : 0));
    }
    bool IsVisible() const { return (mFlag & 1) != 0; }
    const char* GetName() const { return mName; }
    Pane* GetParent() const { return mpParent; }

protected:
    unsigned int mField4;        // at 0x4
    unsigned int mField8;        // at 0x8
    Pane* mpParent;              // at 0xC
    ut::LinkList<Pane, 4> mChildList;             // at 0x10
    ut::LinkList<AnimationLink, 0> mAnimList;     // at 0x1C
public:
    Material* mpMaterial;        // at 0x28
protected:
    float mTranslate[3];         // at 0x2C
    float mRotate[3];            // at 0x38
    float mScale[2];             // at 0x44
    float mSize[2];              // at 0x4C
    unsigned char mMatrixPad[0x60]; // at 0x54
    char mName[16];              // at 0xB4
    char mUserData[8];           // at 0xC4
    unsigned char mBasePosition; // at 0xCC
    unsigned char mPaddingCD;    // at 0xCD
    unsigned char mPaddingCE;    // at 0xCE
    unsigned char mFlag;         // at 0xCF
    bool mbUserAllocated;        // at 0xD0
    unsigned char mPaddingD1[3]; // at 0xD1
};

} // namespace lyt
} // namespace nw4hbm

#endif // NW4HBM_LYT_PANE_H
