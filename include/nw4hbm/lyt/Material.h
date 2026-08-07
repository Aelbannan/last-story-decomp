// Auto-generated scaffold for nw4hbm::lyt::Material
// primary vtable: 0x807990C8  (8 virtuals)
// base:    unknown
#pragma once
#ifndef SCAFFOLD_NW4HBM_LYT_MATERIAL
#define SCAFFOLD_NW4HBM_LYT_MATERIAL

namespace nw4hbm {
    namespace lyt {
        class AnimTransform;
    }  // namespace lyt
}  // namespace nw4hbm

namespace nw4hbm {
namespace lyt {
class Material {
public:
    virtual ~Material();  // slot 0 0x805D0DB0
    virtual void SetupGX(bool p0, unsigned char p1);  // slot 1 0x805D1A40
    virtual void BindAnimation(nw4hbm::lyt::AnimTransform* p0);  // slot 2 0x805D2860
    virtual void UnbindAnimation(nw4hbm::lyt::AnimTransform* p0);  // slot 3 0x805D2880
    virtual void UnbindAllAnimation(void);  // slot 4 0x805D2900
    virtual int Animate(void);  // slot 5 0x805D2920
    virtual void* FindAnimationLink(nw4hbm::lyt::AnimTransform* p0);  // slot 6 0x805D29E0
    virtual void SetAnimationEnable(nw4hbm::lyt::AnimTransform* p0, bool p1);  // slot 7 0x805D29F0
};
}  // namespace lyt
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_LYT_MATERIAL
