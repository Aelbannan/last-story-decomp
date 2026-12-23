#ifndef ATN_LH_MOTION_H
#define ATN_LH_MOTION_H

#include "atn/LoadHandle.h"

namespace atn {

class MotionChunk;

class LH_Motion : public LoadHandle {
public:
    virtual void VFunc01(const char* name);

    MotionChunk* fn_80476884() const;  // 0x80476884: content of the file, null until it is loaded
    unsigned int GetNameCrc() const;   // 0x804768B4
};

} // namespace atn

#endif // ATN_LH_MOTION_H
