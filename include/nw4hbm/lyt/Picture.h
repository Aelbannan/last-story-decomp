// Auto-generated scaffold for nw4hbm::lyt::Picture
// primary vtable: 0x80799178  (25 virtuals)
// base:    nw4hbm::lyt::detail::PaneBase
#pragma once
#ifndef SCAFFOLD_NW4HBM_LYT_PICTURE
#define SCAFFOLD_NW4HBM_LYT_PICTURE

#include "nw4hbm/lyt/detail/PaneBase.h"

class TPLPalette;
class _GXTexObj;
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
class Picture : public nw4hbm::lyt::detail::PaneBase {
public:
    virtual ~Picture();  // slot 0 0x805D3DD0
    virtual void* GetRuntimeTypeInfo(void) const;  // slot 1 0x805D41D0
    virtual void CalculateMtx(const nw4hbm::lyt::DrawInfo& p0);  // slot 2 0x805D3170
    virtual void Draw(const nw4hbm::lyt::DrawInfo& p0);  // slot 3 0x805D3470
    virtual void DrawSelf(const nw4hbm::lyt::DrawInfo& p0);  // slot 4 0x805D40F0
    virtual int Animate(unsigned long p0);  // slot 5 0x805D3650
    virtual int AnimateSelf(unsigned long p0);  // slot 6 0x805D36E0
    virtual void* GetVtxColor(unsigned long p0) const;  // slot 7 0x805D4060
    virtual void SetVtxColor(unsigned long p0, nw4hbm::ut::Color p1);  // slot 8 0x805D4080
    virtual void* GetColorElement(unsigned long p0) const;  // slot 9 0x805D2F80
    virtual void SetColorElement(unsigned long p0, unsigned char p1);  // slot 10 0x805D2FB0
    virtual void* GetVtxColorElement(unsigned long p0) const;  // slot 11 0x805D40B0
    virtual void SetVtxColorElement(unsigned long p0, unsigned char p1);  // slot 12 0x805D40D0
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
    virtual int Append(TPLPalette* p0);  // slot 23 0x805D3EA0
    virtual int Append(const _GXTexObj& p0);  // slot 24 0x805D3EF0
};
}  // namespace lyt
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_LYT_PICTURE
