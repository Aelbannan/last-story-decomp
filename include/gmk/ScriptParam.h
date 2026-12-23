#pragma once
#ifndef GMK_SCRIPTPARAM_H
#define GMK_SCRIPTPARAM_H

#include "atn/Vector3.h"

namespace atn {
class Task;
}

namespace gmk {

// Argument of GimmickCommon::ScriptTrigger. sizeof 0x20. The RSO names the type and both constructors.
struct ScriptParam {
    ScriptParam() : mState(0), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(0), mUnk14(0.0f, 0.0f, 0.0f) {}
    ScriptParam(int state) : mState(state), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(0), mUnk14(0.0f, 0.0f, 0.0f) {}

    int mState;           // +0x00, requested state
    int mUnk04;           // +0x04
    int mUnk08;           // +0x08
    int mUnk0C;           // +0x0C
    atn::Task* mUnk10;    // +0x10, a CharaTask that lets go of a gmk::Cannonball (0x801750FC)
    atn::Vector3 mUnk14;  // +0x14
};

}  // namespace gmk

#endif  // GMK_SCRIPTPARAM_H
