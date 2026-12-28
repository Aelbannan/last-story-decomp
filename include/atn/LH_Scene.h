#ifndef ATN_LH_SCENE_H
#define ATN_LH_SCENE_H

#include "atn/LoadHandle.h"

namespace atn {

class Camera;
class Light;
struct AmbientLightChunk;

class LH_Scene : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    Light* fn_80477FA4() const;  // 0x80477FA4
    Camera* fn_80477FC0() const;  // 0x80477FC0
    int fn_80477FDC() const;  // 0x80477FDC
    int fn_80477FF8() const;  // 0x80477FF8
    int fn_80478014() const;  // 0x80478014: SceneChunk::mAmbientLightNum
    AmbientLightChunk** fn_80478034() const;  // 0x80478034: SceneChunk::mAmbientLights
};

} // namespace atn

#endif // ATN_LH_SCENE_H
