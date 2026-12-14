#pragma once
#ifndef NW4HBM_LYT_RESOURCEACCESSOR_H
#define NW4HBM_LYT_RESOURCEACCESSOR_H

namespace nw4hbm {
namespace ut {
class Font;
} // namespace ut

namespace lyt {

class ResourceAccessor {
public:
    ResourceAccessor();
    virtual ~ResourceAccessor();
    virtual unsigned char* GetResource(unsigned int type, const char* pName, unsigned int* pSize) = 0;
    virtual ut::Font* GetFont(const char* pName);
};

} // namespace lyt
} // namespace nw4hbm

#endif // NW4HBM_LYT_RESOURCEACCESSOR_H
