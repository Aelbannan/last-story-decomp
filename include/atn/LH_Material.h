#ifndef ATN_LH_MATERIAL_H
#define ATN_LH_MATERIAL_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Material : public LoadHandle {
public:
    virtual ~LH_Material() {}
    virtual void VFunc01(const char* name);
};

} // namespace atn

#endif // ATN_LH_MATERIAL_H
