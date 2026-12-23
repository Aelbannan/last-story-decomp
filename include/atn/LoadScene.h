#ifndef ATN_LOADSCENE_H
#define ATN_LOADSCENE_H

#include "atn/Camera.h"
#include "atn/Light.h"
#include "atn/LoadCore.h"
#include "atn/SimpleArray.h"

namespace atn {

class LoadScene : public LoadCore {
public:
    explicit LoadScene(const char* name) : LoadCore(name) {}
    virtual ~LoadScene();
    virtual void VFunc01();

    unsigned int mPad5C;              // +0x5C
    SimpleArray<Light> mLights;       // +0x60, filled by 0x804778DC
    SimpleArray<Camera> mCameras;     // +0x68, filled by 0x804778DC
};

} // namespace atn

#endif // ATN_LOADSCENE_H
