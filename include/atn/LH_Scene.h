#ifndef ATN_LH_SCENE_H
#define ATN_LH_SCENE_H

#include "atn/LoadHandle.h"

namespace atn {

class Camera;
class Light;

class LH_Scene : public LoadHandle {
public:
    virtual void VFunc01(const char* name);

    Light* fn_80477FA4() const;  // 0x80477FA4
    Camera* fn_80477FC0() const;  // 0x80477FC0
    unsigned int fn_80477FDC() const;  // 0x80477FDC
    unsigned int fn_80477FF8() const;  // 0x80477FF8
};

} // namespace atn

#endif // ATN_LH_SCENE_H
