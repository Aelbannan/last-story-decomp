#ifndef ATN_LH_MOTIONCOMMANDDATA_H
#define ATN_LH_MOTIONCOMMANDDATA_H

#include "atn/LoadHandle.h"
#include "atn/LoadMotionCommandData.h"

namespace atn {

class LH_MotionCommandData : public LoadHandle {
public:
    virtual ~LH_MotionCommandData() {}
    virtual void VFunc01(const char* name);

    void SetHoldBuffer(int holdBuffer);

protected:
    MotionCommandCallback mLoadParam; // +0x08, copied into the core at +0x60
};

} // namespace atn

#endif // ATN_LH_MOTIONCOMMANDDATA_H
