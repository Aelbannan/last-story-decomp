#ifndef ATN_LH_MOTIONSET_H
#define ATN_LH_MOTIONSET_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_MotionSet : public LoadHandle {
public:
    virtual ~LH_MotionSet() {}
    virtual void VFunc01(const char* name);

protected:
    unsigned int mLoadParam; // +0x08, copied into the core at +0x64
};

} // namespace atn

#endif // ATN_LH_MOTIONSET_H
