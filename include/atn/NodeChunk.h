#pragma once
#ifndef ATN_NODECHUNK_H
#define ATN_NODECHUNK_H

#include "atn/Vector3.h"

namespace atn {

// Node of a model file, given to the node callbacks. Only the member used so far is listed.
// One node of a model file; ModelBase::NodeCallback gets it as well. Only the members used so far are listed.
class NodeChunk {
public:
    unsigned char mUnk00[0x10];  // +0x00
    const char* mName;           // +0x10, compared with "head" at 0x802CFEAC
    unsigned char mUnk14[0x2C];  // +0x14, unknown
    Vector3 mRotation;           // +0x40, around x, y and z (0x80148CC4)
};

}  // namespace atn

#endif  // ATN_NODECHUNK_H
