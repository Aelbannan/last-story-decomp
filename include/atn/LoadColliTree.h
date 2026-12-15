#ifndef ATN_LOADCOLLITREE_H
#define ATN_LOADCOLLITREE_H

#include "atn/LoadCore.h"

namespace atn {

struct ColliTreeData;

class LoadColliTree : public LoadCore {
public:
    virtual ~LoadColliTree();
    virtual void VFunc01();

    ColliTreeData* mTreeData; // +0x5C
};

} // namespace atn

#endif // ATN_LOADCOLLITREE_H
