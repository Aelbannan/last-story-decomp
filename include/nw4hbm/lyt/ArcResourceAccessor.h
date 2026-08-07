// Auto-generated scaffold for nw4hbm::lyt::ArcResourceAccessor
// primary vtable: 0x80798E80  (3 virtuals)
// base:    nw4hbm::lyt::ResourceAccessor
#pragma once
#ifndef SCAFFOLD_NW4HBM_LYT_ARCRESOURCEACCESSOR
#define SCAFFOLD_NW4HBM_LYT_ARCRESOURCEACCESSOR

#include "nw4hbm/lyt/ResourceAccessor.h"

namespace nw4hbm {
namespace lyt {
class ArcResourceAccessor : public nw4hbm::lyt::ResourceAccessor {
public:
    virtual ~ArcResourceAccessor();  // slot 0 0x805C4570
    virtual void* GetResource(unsigned long p0, const char* p1, unsigned long* p2);  // slot 1 0x805CD7A0
    virtual void* GetFont(const char* p0);  // slot 2 0x805CD7C0
};
}  // namespace lyt
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_LYT_ARCRESOURCEACCESSOR
