#pragma once
#ifndef NW4HBM_LYT_TEXTBOX_H
#define NW4HBM_LYT_TEXTBOX_H

#include "nw4hbm/lyt/Pane.h"

namespace nw4hbm {
namespace ut {
template <typename T> class TagProcessorBase;
} // namespace ut

namespace lyt {

class TextBox : public Pane {
public:
    virtual ~TextBox();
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
    inline void SetTagProcessor(ut::TagProcessorBase<wchar_t>* pTagProcessor) {
        mpTagProcessor = pTagProcessor;
    }
    virtual void SetString(const wchar_t* pStr, unsigned short len);
    virtual void SetString(const wchar_t* pStr, unsigned short len, unsigned short pos);

    ut::TagProcessorBase<wchar_t>* GetTagProcessor() const { return mpTagProcessor; }

protected:
    unsigned char mTextBoxPad[0xF4 - 0xD4]; // at 0xD4
    ut::TagProcessorBase<wchar_t>* mpTagProcessor; // at 0xF4
};

} // namespace lyt
} // namespace nw4hbm

#endif // NW4HBM_LYT_TEXTBOX_H
