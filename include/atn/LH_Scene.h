#ifndef ATN_LH_SCENE_H
#define ATN_LH_SCENE_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Scene : public LoadHandle {
public:
    virtual ~LH_Scene() {}
    virtual void VFunc01(const char* name);
};

} // namespace atn

#endif // ATN_LH_SCENE_H
