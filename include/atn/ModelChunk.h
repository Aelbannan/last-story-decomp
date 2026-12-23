#pragma once
#ifndef ATN_MODELCHUNK_H
#define ATN_MODELCHUNK_H

#include "atn/NodeChunk.h"

namespace atn {

// Content of a model file, returned by LH_Model. Only the members used so far are listed.
class ModelChunk {
public:
    unsigned char mUnk00[0x30];     // +0x00
    int mMaterialCount;             // +0x30
    unsigned char mUnk34[0x10];     // +0x34
    int mNodeCount;                 // +0x44 (0x80091CEC)
    NodeChunk** mNodes;             // +0x48: one per node (0x805686F4)
    unsigned char mUnk4C[0x4];      // +0x4C
    const char* mMaterialNames[1];  // +0x50: mMaterialCount entries
};

}  // namespace atn

#endif  // ATN_MODELCHUNK_H
