#ifndef ATN_SCENECHUNK_H
#define ATN_SCENECHUNK_H

#include "atn/ChunkFile.h"
#include "atn/AnimationChunk.h"

namespace atn {

// Parts of a scene file with values over the time.
// LightChunk is in LastWorld_tools.rso, the other names are descriptive.
struct CameraChunk {
    ChunkHeader mHeader;      // +0x00
    const char* mName;        // +0x10
    int mHasTarget;           // +0x14: 1 with a target and a roll, otherwise a rotation (0x80477A80)
    int mIsPerspective;       // +0x18: 1 for a perspective camera (0x80477B74)
    int mUnk1C;               // +0x1C, never used
    AnimationCurve mCurves[15];  // +0x20
};

struct LightChunk {
    ChunkHeader mHeader;      // +0x00
    const char* mName;        // +0x10
    int mType;                // +0x14: Light::mType (0x800790AC)
    int mUnk18[4];            // +0x18, never used
    AnimationCurve mCurves[17];  // +0x28
};

// Read by Scene::InitFromFile.
struct AmbientLightChunk {
    ChunkHeader mHeader;     // +0x00
    const char* mName;       // +0x10
    int mUnk14;              // +0x14, never used
    AnimationCurve mCurves[4];  // +0x18: red, green, blue and alpha from 0 to 255 (0x800C22FC)
};

// Content of a scene file. The names are descriptive.
struct SceneChunk {
    ChunkHeader mHeader;    // +0x00
    int mCameraNum;         // +0x10
    CameraChunk** mCameras;  // +0x14
    int mAmbientLightNum;   // +0x18
    AmbientLightChunk** mAmbientLights;  // +0x1C
    int mLightNum;          // +0x20
    LightChunk** mLights;   // +0x24
};

} // namespace atn

#endif // ATN_SCENECHUNK_H
