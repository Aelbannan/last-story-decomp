#ifndef ATN_SCENECHUNK_H
#define ATN_SCENECHUNK_H

#include "atn/ChunkFile.h"
#include "atn/MotionChunk.h"

namespace atn {

struct CameraChunk;
struct LightChunk;

// Ambient light of a scene file, read by 0x800C2274.
struct AmbientChunk {
    unsigned char mUnk00[0x18];  // +0x00: unknown
    MotionCurve mColor[4];       // +0x18: red, green, blue and alpha from 0 to 255
};

// Content of a scene file. The names are descriptive.
struct SceneChunk {
    ChunkHeader mHeader;    // +0x00
    int mCameraNum;         // +0x10
    CameraChunk** mCameras;  // +0x14
    int mAmbientNum;        // +0x18
    AmbientChunk** mAmbients;  // +0x1C
    int mLightNum;          // +0x20
    LightChunk** mLights;   // +0x24
};

} // namespace atn

#endif // ATN_SCENECHUNK_H
