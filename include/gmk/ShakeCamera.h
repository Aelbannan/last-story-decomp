#ifndef GMK_SHAKECAMERA_H
#define GMK_SHAKECAMERA_H

#include "GimmickCommon.h"
#include "atn/SoundHandle.h"
#include "gs/GimmickPoint.h"

namespace gmk {

class ShakeCamera : public GimmickCommon {
public:
    ShakeCamera(atn::Task* parent, const gs::GimmickPoint* point)
        : GimmickCommon(parent, point->mGimmickId, point->mNo), mPoint(point) {
        mState = 0;
        mLoadState = 1;
    }
    virtual ~ShakeCamera();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Start();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool IsActive();
    virtual void SetMindows(atn::MindowsFolder* folder);

    static ShakeCamera* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80421454

private:
    const gs::GimmickPoint* mPoint; // +0xF4
    int mTimer;               // +0xF8
    float mShakeX;            // +0xFC
    float mShakeY;            // +0x100
    int mShakeFrame;          // +0x104
    int mWaitFrame;           // +0x108
    int mWaitFrameMin;        // +0x10C
    float mRateMax;           // +0x110
    float mRateMin;           // +0x114
};


} // namespace gmk

#endif // GMK_SHAKECAMERA_H
