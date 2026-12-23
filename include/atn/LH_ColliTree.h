#ifndef ATN_LH_COLLITREE_H
#define ATN_LH_COLLITREE_H

#include "atn/LoadHandle.h"
#include "atn/LoadColliTree.h"

namespace atn {

class LH_ColliTree : public LoadHandle {
public:
    virtual void VFunc01(const char* name);

    ColliTreeData* fn_80472D64() const;  // 0x80472D64
};

} // namespace atn

#endif // ATN_LH_COLLITREE_H
