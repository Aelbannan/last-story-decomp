#pragma once
#ifndef GMK_SCRIPTPARAM_H
#define GMK_SCRIPTPARAM_H

#include "atn/Vector3.h"

class CharaTask;

namespace gmk {

// Argument of GimmickCommon::ScriptTrigger. sizeof 0x20. The RSO names the type and both constructors.
// Names of members and nested types: a word of the csv file or of the debug menu is real,
// every other one is descriptive.
// The same is true for the functions, apart from those that the RSO names.
struct ScriptParam {
    ScriptParam() : mState(0), mUnk04(0), mUnk08(0), mIsRemote(0), mChara(0), mPosition(0.0f, 0.0f, 0.0f) {}
    ScriptParam(int state)
        : mState(state), mUnk04(0), mUnk08(0), mIsRemote(0), mChara(0), mPosition(0.0f, 0.0f, 0.0f) {}

    int mState;              // +0x00, requested state
    int mUnk04;              // +0x04, by gimmick: time of a Cannonball, item of a DropItem
    int mUnk08;              // +0x08, by gimmick: -1 for a request of a Cannonball, number of the items of a DropItem
    int mIsRemote;           // +0x0C
    CharaTask* mChara;       // +0x10, 0x80151448 stores the character itself
    atn::Vector3 mPosition;  // +0x14
};

}  // namespace gmk

#endif  // GMK_SCRIPTPARAM_H
