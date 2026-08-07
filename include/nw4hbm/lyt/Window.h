// Auto-generated scaffold for nw4hbm::lyt::Window
// primary vtable: 0x8079931C  (29 virtuals)
// base:    nw4hbm::lyt::detail::PaneBase
#pragma once
#ifndef SCAFFOLD_NW4HBM_LYT_WINDOW
#define SCAFFOLD_NW4HBM_LYT_WINDOW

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
    namespace lyt {
        namespace Window {
            class Frame;
        }  // namespace Window
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace lyt {
        class WindowFrameSize;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace math {
        class VEC2;
    }  // namespace math
}  // namespace nw4hbm
namespace nw4hbm {
    namespace ut {
        class Color;
    }  // namespace ut
}  // namespace nw4hbm

namespace nw4hbm {
namespace lyt {
class Window : public nw4hbm::lyt::detail::PaneBase {
public:
    virtual ~Window();  // slot 0 0x805D58C0
    virtual void* GetRuntimeTypeInfo(void) const;  // slot 1 0x805D7CB0
    virtual void CalculateMtx(const nw4hbm::lyt::DrawInfo& p0);  // slot 2 0x805D3170
    virtual void Draw(const nw4hbm::lyt::DrawInfo& p0);  // slot 3 0x805D3470
    virtual void DrawSelf(const nw4hbm::lyt::DrawInfo& p0);  // slot 4 0x805D5CF0
    virtual int Animate(unsigned long p0);  // slot 5 0x805D3650
    virtual int AnimateSelf(unsigned long p0);  // slot 6 0x805D5ED0
    virtual void* GetVtxColor(unsigned long p0) const;  // slot 7 0x805D5C60
    virtual void SetVtxColor(unsigned long p0, nw4hbm::ut::Color p1);  // slot 8 0x805D5C80
    virtual void* GetColorElement(unsigned long p0) const;  // slot 9 0x805D2F80
    virtual void SetColorElement(unsigned long p0, unsigned char p1);  // slot 10 0x805D2FB0
    virtual void* GetVtxColorElement(unsigned long p0) const;  // slot 11 0x805D5CB0
    virtual void SetVtxColorElement(unsigned long p0, unsigned char p1);  // slot 12 0x805D5CD0
    virtual void* FindPaneByName(const char* p0, bool p1);  // slot 13 0x805D3000
    virtual void* FindMaterialByName(const char* p0, bool p1);  // slot 14 0x805D5A10
    virtual void BindAnimation(nw4hbm::lyt::AnimTransform* p0, bool p1);  // slot 15 0x805D37A0
    virtual void UnbindAnimation(nw4hbm::lyt::AnimTransform* p0, bool p1);  // slot 16 0x805D37C0
    virtual void UnbindAllAnimation(bool p0);  // slot 17 0x805D3850
    virtual void UnbindAnimationSelf(nw4hbm::lyt::AnimTransform* p0);  // slot 18 0x805D5F60
    virtual void* FindAnimationLink(nw4hbm::lyt::AnimTransform* p0);  // slot 19 0x805D5B10
    virtual void SetAnimationEnable(nw4hbm::lyt::AnimTransform* p0, bool p1, bool p2);  // slot 20 0x805D5BC0
    virtual void* GetMaterial(void) const;  // slot 21 0x805D3C80
    virtual void LoadMtx(const nw4hbm::lyt::DrawInfo& p0);  // slot 22 0x805D3A90
    virtual void* GetContentMaterial(void) const;  // slot 23 0x805D7CA0
    virtual void* GetFrameMaterial(unsigned long p0) const;  // slot 24 0x805D7C70
    virtual void DrawContent(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::WindowFrameSize& p1, unsigned char p2);  // slot 25 0x805D5FF0
    virtual void DrawFrame(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::Window::Frame& p1, const nw4hbm::lyt::WindowFrameSize& p2, unsigned char p3);  // slot 26 0x805D6100
    virtual void DrawFrame4(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::Window::Frame* p1, const nw4hbm::lyt::WindowFrameSize& p2, unsigned char p3);  // slot 27 0x805D6730
    virtual void DrawFrame8(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::Window::Frame* p1, const nw4hbm::lyt::WindowFrameSize& p2, unsigned char p3);  // slot 28 0x805D6E60
};
}  // namespace lyt
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_LYT_WINDOW
