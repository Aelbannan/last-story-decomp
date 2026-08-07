// Auto-generated header for auto_03_805D56A4_text
// 19 functions
#pragma once
#ifndef TU_AUTO_03_805D56A4_TEXT
#define TU_AUTO_03_805D56A4_TEXT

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

// fn_805D56B0 @ 0x805d56b0 size 0x210
void fn_805D56B0();

namespace nw4hbm {
// __dt__Q36nw4hbm3lyt6WindowFv @ 0x805d58c0 size 0x144
void __dt__Q36nw4hbm3lyt6WindowFv();

// FindMaterialByName__Q36nw4hbm3lyt6WindowFPCcb @ 0x805d5a10 size 0xfc
void* FindMaterialByName__Q36nw4hbm3lyt6WindowFPCcb(const char* p0, bool p1);

// FindAnimationLink__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransform @ 0x805d5b10 size 0xa4
void* FindAnimationLink__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransform(nw4hbm::lyt::AnimTransform* p0);

// SetAnimationEnable__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransformbb @ 0x805d5bc0 size 0x94
void SetAnimationEnable__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransformbb(nw4hbm::lyt::AnimTransform* p0, bool p1, bool p2);

// GetVtxColor__Q36nw4hbm3lyt6WindowCFUl @ 0x805d5c60 size 0x14
void* GetVtxColor__Q36nw4hbm3lyt6WindowCFUl(unsigned long p0) const;

// SetVtxColor__Q36nw4hbm3lyt6WindowFUlQ36nw4hbm2ut5Color @ 0x805d5c80 size 0x2c
void SetVtxColor__Q36nw4hbm3lyt6WindowFUlQ36nw4hbm2ut5Color(unsigned long p0, nw4hbm::ut::Color p1);

// GetVtxColorElement__Q36nw4hbm3lyt6WindowCFUl @ 0x805d5cb0 size 0x18
void* GetVtxColorElement__Q36nw4hbm3lyt6WindowCFUl(unsigned long p0) const;

// SetVtxColorElement__Q36nw4hbm3lyt6WindowFUlUc @ 0x805d5cd0 size 0x18
void SetVtxColorElement__Q36nw4hbm3lyt6WindowFUlUc(unsigned long p0, unsigned char p1);

// DrawSelf__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm3lyt8DrawInfo @ 0x805d5cf0 size 0x1d8
void DrawSelf__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm3lyt8DrawInfo(const nw4hbm::lyt::DrawInfo& p0);

// AnimateSelf__Q36nw4hbm3lyt6WindowFUl @ 0x805d5ed0 size 0x90
int AnimateSelf__Q36nw4hbm3lyt6WindowFUl(unsigned long p0);

// UnbindAnimationSelf__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransform @ 0x805d5f60 size 0x90
void UnbindAnimationSelf__Q36nw4hbm3lyt6WindowFPQ36nw4hbm3lyt13AnimTransform(nw4hbm::lyt::AnimTransform* p0);

// DrawContent__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt15WindowFrameSizeUc @ 0x805d5ff0 size 0x10c
void DrawContent__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt15WindowFrameSizeUc(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::WindowFrameSize& p1, unsigned char p2);

// DrawFrame__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc @ 0x805d6100 size 0x624
void DrawFrame__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::Window::Frame& p1, const nw4hbm::lyt::WindowFrameSize& p2, unsigned char p3);

// DrawFrame4__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc @ 0x805d6730 size 0x728
void DrawFrame4__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::Window::Frame* p1, const nw4hbm::lyt::WindowFrameSize& p2, unsigned char p3);

// DrawFrame8__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc @ 0x805d6e60 size 0xe10
void DrawFrame8__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc(const nw4hbm::math::VEC2& p0, const nw4hbm::lyt::Window::Frame* p1, const nw4hbm::lyt::WindowFrameSize& p2, unsigned char p3);

// GetFrameMaterial__Q36nw4hbm3lyt6WindowCFUl @ 0x805d7c70 size 0x28
void* GetFrameMaterial__Q36nw4hbm3lyt6WindowCFUl(unsigned long p0) const;

// GetContentMaterial__Q36nw4hbm3lyt6WindowCFv @ 0x805d7ca0 size 0x10
void* GetContentMaterial__Q36nw4hbm3lyt6WindowCFv() const;

// GetRuntimeTypeInfo__Q36nw4hbm3lyt6WindowCFv @ 0x805d7cb0 size 0xc
void* GetRuntimeTypeInfo__Q36nw4hbm3lyt6WindowCFv() const;

}  // namespace nw4hbm

#endif  // TU_AUTO_03_805D56A4_TEXT
