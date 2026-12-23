#ifndef ATN_LH_MOTION_H
#define ATN_LH_MOTION_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Motion : public LoadHandle {
public:
    virtual ~LH_Motion() {}
    virtual void VFunc01(const char* name);

    unsigned int GetNameCrc() const;
};

} // namespace atn

#endif // ATN_LH_MOTION_H
