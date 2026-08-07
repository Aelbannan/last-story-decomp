// Auto-generated scaffold for nw4hbm::lyt::Bounding
// primary vtable: 0x80798EF8  (23 virtuals)
// base:    nw4hbm::lyt::detail::PaneBase
#pragma once
#ifndef SCAFFOLD_NW4HBM_LYT_BOUNDING
#define SCAFFOLD_NW4HBM_LYT_BOUNDING

#include "nw4hbm/lyt/detail/PaneBase.h"

namespace nw4hbm {
    namespace lyt {
        class AnimTransform;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace lyt {
        class DrawInfo;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace ut {
        class Color;
    }  // namespace ut
}  // namespace nw4hbm

namespace nw4hbm {
namespace lyt {
class Bounding : public nw4hbm::lyt::detail::PaneBase {
public:
    virtual ~Bounding();  // slot 0 0x805CD870
    virtual void* GetRuntimeTypeInfo(void) const;  // slot 1 0x805CD980
    virtual void CalculateMtx(const nw4hbm::lyt::DrawInfo& p0);  // slot 2 0x805D3170
    virtual void Draw(const nw4hbm::lyt::DrawInfo& p0);  // slot 3 0x805D3470
    virtual void DrawSelf(const nw4hbm::lyt::DrawInfo& p0);  // slot 4 0x805CD8D0
    virtual int Animate(unsigned long p0);  // slot 5 0x805D3650
    virtual int AnimateSelf(unsigned long p0);  // slot 6 0x805D36E0
    virtual void* GetVtxColor(unsigned long p0) const;  // slot 7 0x805D2F60
    virtual void SetVtxColor(unsigned long p0, nw4hbm::ut::Color p1);  // slot 8 0x805D2F70
    virtual void* GetColorElement(unsigned long p0) const;  // slot 9 0x805D2F80
    virtual void SetColorElement(unsigned long p0, unsigned char p1);  // slot 10 0x805D2FB0
    virtual void* GetVtxColorElement(unsigned long p0) const;  // slot 11 0x805D2FE0
    virtual void SetVtxColorElement(unsigned long p0, unsigned char p1);  // slot 12 0x805D2FF0
    virtual void* FindPaneByName(const char* p0, bool p1);  // slot 13 0x805D3000
    virtual void* FindMaterialByName(const char* p0, bool p1);  // slot 14 0x805D30B0
    virtual void BindAnimation(nw4hbm::lyt::AnimTransform* p0, bool p1);  // slot 15 0x805D37A0
    virtual void UnbindAnimation(nw4hbm::lyt::AnimTransform* p0, bool p1);  // slot 16 0x805D37C0
    virtual void UnbindAllAnimation(bool p0);  // slot 17 0x805D3850
    virtual void UnbindAnimationSelf(nw4hbm::lyt::AnimTransform* p0);  // slot 18 0x805D3870
    virtual void* FindAnimationLink(nw4hbm::lyt::AnimTransform* p0);  // slot 19 0x805D3950
    virtual void SetAnimationEnable(nw4hbm::lyt::AnimTransform* p0, bool p1, bool p2);  // slot 20 0x805D39D0
    virtual void* GetMaterial(void) const;  // slot 21 0x805D3C80
    virtual void LoadMtx(const nw4hbm::lyt::DrawInfo& p0);  // slot 22 0x805D3A90
};
}  // namespace lyt
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_LYT_BOUNDING
