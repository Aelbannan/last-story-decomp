#pragma once
#ifndef ATN_MODELCHUNK_H
#define ATN_MODELCHUNK_H

namespace atn {

// One node of a model file. Only the member used so far is listed.
class NodeChunk {
public:
    unsigned char mUnk00[0x10];  // +0x00
    const char* mName;           // +0x10
};

// Content of a model file, returned by LH_Model. Only the members used so far are listed.
class ModelChunk {
public:
    unsigned char mUnk00[0x30];     // +0x00
    int mMaterialCount;             // +0x30
    unsigned char mUnk34[0x14];     // +0x34
    NodeChunk** mNodes;             // +0x48
    unsigned char mUnk4C[4];        // +0x4C
    const char* mMaterialNames[1];  // +0x50: mMaterialCount entries
};

}  // namespace atn

#endif  // ATN_MODELCHUNK_H
