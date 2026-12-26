#ifndef ATN_SCENECHUNK_H
#define ATN_SCENECHUNK_H

#include "atn/ChunkFile.h"

namespace atn {

struct CameraChunk;
struct LightChunk;

// Content of a scene file. The names are descriptive.
struct SceneChunk {
    ChunkHeader mHeader;    // +0x00
    int mCameraNum;         // +0x10
    CameraChunk** mCameras;  // +0x14
    int mUnk18;             // +0x18
    int mUnk1C;             // +0x1C
    int mLightNum;          // +0x20
    LightChunk** mLights;   // +0x24
};

} // namespace atn

#endif // ATN_SCENECHUNK_H
