#ifndef ATN_LH_MOTION_H
#define ATN_LH_MOTION_H

#include "atn/LoadHandle.h"

namespace atn {

class AnimationChunk;

class LH_Motion : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    AnimationChunk* GetChunk() const;  // 0x80476884, name descriptive: content of the file, null until it is loaded
    unsigned int GetNameCrc() const;   // 0x804768B4
    int fn_804768D0() const;           // 0x804768D0: 4 if it moves single nodes only ("fc_"), else -1
};

} // namespace atn

#endif // ATN_LH_MOTION_H
