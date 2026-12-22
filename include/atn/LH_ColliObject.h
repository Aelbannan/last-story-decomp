#ifndef ATN_LH_COLLIOBJECT_H
#define ATN_LH_COLLIOBJECT_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_ColliObject : public LoadHandle {
public:
    virtual ~LH_ColliObject() {}
    virtual void VFunc01(const char* name);
};

} // namespace atn

#endif // ATN_LH_COLLIOBJECT_H
