#pragma once
#ifndef ATN_MODELCHUNK_H
#define ATN_MODELCHUNK_H

namespace atn {

// Content of a model file, returned by LH_Model. Only the members used so far are listed.
class ModelChunk {
public:
    unsigned char mUnk00[0x30];     // +0x00
    int mMaterialCount;             // +0x30
    unsigned char mUnk34[0x1C];     // +0x34
    const char* mMaterialNames[1];  // +0x50: mMaterialCount entries
};

}  // namespace atn

#endif  // ATN_MODELCHUNK_H
