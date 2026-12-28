#ifndef ATN_LH_COLLITREE_H
#define ATN_LH_COLLITREE_H

#include "atn/LoadHandle.h"

namespace atn {

struct ColliTreeData;

class LH_ColliTree : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    ColliTreeData* GetTreeData() const;  // 0x80472D64, name descriptive
};

} // namespace atn

#endif // ATN_LH_COLLITREE_H
