#ifndef ATN_LOADMOTION_H
#define ATN_LOADMOTION_H

#include "atn/LoadCore.h"

namespace atn {

class LoadMotion : public LoadCore {
public:
    explicit LoadMotion(const char* name);  // 0x80476220
    virtual ~LoadMotion();
    virtual void VFunc01();

    unsigned int mMotionCrc;  // +0x5C: of the name without directory and extension
    int mUnk60;               // +0x60: 4 if the name begins with "fc_", else -1
};

} // namespace atn

#endif // ATN_LOADMOTION_H
