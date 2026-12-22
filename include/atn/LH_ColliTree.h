#ifndef ATN_LH_COLLITREE_H
#define ATN_LH_COLLITREE_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_ColliTree : public LoadHandle {
public:
    virtual ~LH_ColliTree() {}
    virtual void VFunc01(const char* name);
};

} // namespace atn

#endif // ATN_LH_COLLITREE_H
