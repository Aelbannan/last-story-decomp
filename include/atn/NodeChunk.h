#pragma once
#ifndef ATN_NODECHUNK_H
#define ATN_NODECHUNK_H

#include "atn/Vector3.h"

namespace atn {

// One node of a model file; ModelBase::NodeCallback gets it as well. Only the members used so far are listed.
class NodeChunk {
public:
    unsigned char mUnk00[0x10];  // +0x00
    const char* mName;           // +0x10, compared with "head" at 0x802CFEAC (0x8010D854)
    unsigned int mNodeId;        // +0x14, CRC of the name (0x805660A4)
    int mNodeNo;                 // +0x18, index of its matrix (0x80091C38)
    unsigned char mUnk1C[0x24];  // +0x1C, unknown
    Vector3 mRotation;           // +0x40, around x, y and z (0x80148CC4)
};

}  // namespace atn

#endif  // ATN_NODECHUNK_H
