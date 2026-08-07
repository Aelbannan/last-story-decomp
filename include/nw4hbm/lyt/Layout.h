// Auto-generated scaffold for nw4hbm::lyt::Layout
// primary vtable: 0x80799038  (11 virtuals)
// base:    unknown
#pragma once
#ifndef SCAFFOLD_NW4HBM_LYT_LAYOUT
#define SCAFFOLD_NW4HBM_LYT_LAYOUT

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
        class ResourceAccessor;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace ut {
        template <class T> class TagProcessorBase;
    }  // namespace ut
}  // namespace nw4hbm

namespace nw4hbm {
namespace lyt {
class Layout {
public:
    virtual ~Layout();  // slot 0 0x805CEE20
    virtual void Build(const void* p0, nw4hbm::lyt::ResourceAccessor* p1);  // slot 1 0x805CEF50
    virtual void CreateAnimTransform(const void* p0, nw4hbm::lyt::ResourceAccessor* p1);  // slot 2 0x805CF260
    virtual void BindAnimation(nw4hbm::lyt::AnimTransform* p0);  // slot 3 0x805CF3B0
    virtual void UnbindAnimation(nw4hbm::lyt::AnimTransform* p0);  // slot 4 0x805CF3E0
    virtual void UnbindAllAnimation(void);  // slot 5 0x805CF410
    virtual void SetAnimationEnable(nw4hbm::lyt::AnimTransform* p0, bool p1);  // slot 6 0x805CF430
    virtual void CalculateMtx(const nw4hbm::lyt::DrawInfo& p0);  // slot 7 0x805CF460
    virtual void Draw(const nw4hbm::lyt::DrawInfo& p0);  // slot 8 0x805CF480
    virtual int Animate(unsigned long p0);  // slot 9 0x805CF4A0
    virtual void SetTagProcessor(nw4hbm::ut::TagProcessorBase<wchar_t>* p0);  // slot 10 0x805CF530
};
}  // namespace lyt
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_LYT_LAYOUT
