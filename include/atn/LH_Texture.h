#ifndef ATN_LH_TEXTURE_H
#define ATN_LH_TEXTURE_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Texture : public LoadHandle {
public:
    virtual ~LH_Texture() {}
    virtual void VFunc01(const char* name);

    unsigned int GetNumMipLevels() const;
};

} // namespace atn

#endif // ATN_LH_TEXTURE_H
