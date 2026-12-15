#ifndef ATN_LOADMODEL_H
#define ATN_LOADMODEL_H

#include "atn/LoadCore.h"
#include "atn/LoadScene.h"

namespace atn {

struct ModelPoseHolder {
    unsigned int mCount;         // +0x00
    Event::PoseExtraOwner* mOwner; // +0x04

    ~ModelPoseHolder() {
        if (mOwner != 0) {
            mOwner->ReleaseExtra();
        }
        mOwner = 0;
        mCount = 0;
    }
};

struct ModelPoseArrayHolder {
    unsigned int mCount; // +0x00
    union {
        Event::PoseExtraOwner* mOwner;   // +0x04 (release view)
        Event::PoseExtraOwner** mArray;  // +0x04 (loop view)
    };

    ~ModelPoseArrayHolder() {
        if (mOwner != 0) {
            mOwner->ReleaseExtra();
        }
        mOwner = 0;
        mCount = 0;
    }
};

struct ModelPoseInnerHolder {
    unsigned int mCount;       // +0x00
    SceneExtraInner* mInner;   // +0x04

    ~ModelPoseInnerHolder() {
        if (mInner != 0) {
            if (mInner != 0) {
                static_cast<SceneExtraObject&>(*mInner).ReleaseExtra();
            }
        }
        mInner = 0;
        mCount = 0;
    }
};

class LoadModel : public LoadCore {
public:
    virtual ~LoadModel();
    virtual void VFunc01();

    unsigned char mPad5C[0x0C];              // +0x5C..+0x67
    ModelPoseInnerHolder mInnerHolder;       // +0x68
    ModelPoseHolder mPoseHolder70;           // +0x70
    unsigned int mPad78;                     // +0x78
    ModelPoseArrayHolder mArrayHolder;       // +0x7C
    ModelPoseHolder mPoseHolder84;           // +0x84
};

} // namespace atn

#endif // ATN_LOADMODEL_H
