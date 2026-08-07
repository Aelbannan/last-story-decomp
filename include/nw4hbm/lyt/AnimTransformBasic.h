// Auto-generated scaffold for nw4hbm::lyt::AnimTransformBasic
// primary vtable: 0x80798DF8  (6 virtuals)
// base:    nw4hbm::lyt::AnimTransform
#pragma once
#ifndef SCAFFOLD_NW4HBM_LYT_ANIMTRANSFORMBASIC
#define SCAFFOLD_NW4HBM_LYT_ANIMTRANSFORMBASIC

#include "nw4hbm/lyt/AnimTransform.h"

namespace nw4hbm {
    namespace lyt {
        class Material;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace lyt {
        class Pane;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace lyt {
        class ResourceAccessor;
    }  // namespace lyt
}  // namespace nw4hbm
namespace nw4hbm {
    namespace lyt {
        namespace res {
            class AnimationBlock;
        }  // namespace res
    }  // namespace lyt
}  // namespace nw4hbm

namespace nw4hbm {
namespace lyt {
class AnimTransformBasic : public nw4hbm::lyt::AnimTransform {
public:
    virtual ~AnimTransformBasic();  // slot 0 0x805CCBF0
    virtual void SetResource(const nw4hbm::lyt::res::AnimationBlock* p0, nw4hbm::lyt::ResourceAccessor* p1);  // slot 1 0x805CCC80
    virtual void Bind(nw4hbm::lyt::Pane* p0, bool p1);  // slot 2 0x805CCDD0
    virtual void Bind(nw4hbm::lyt::Material* p0);  // slot 3 0x805CCED0
    virtual int Animate(unsigned long p0, nw4hbm::lyt::Pane* p1);  // slot 4 0x805CCF90
    virtual int Animate(unsigned long p0, nw4hbm::lyt::Material* p1);  // slot 5 0x805CD170
};
}  // namespace lyt
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_LYT_ANIMTRANSFORMBASIC
