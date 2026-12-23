#pragma once
#ifndef GMK_BULLETPOINT_H
#define GMK_BULLETPOINT_H

#include "GimmickCommon.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x100 (allocation in 0x8041B970). Vtable 0x8078DD20.
class BulletPoint : public GimmickCommon {
public:
    BulletPoint(atn::Task* parent, const gs::GimmickPoint* point)
        : GimmickCommon(parent, point->mGimmickId, point->mNo), mPoint(point), mUnkF8(0) {
        mState = 0;
        mLoadState = 3;
    }
    virtual ~BulletPoint();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();

    static BulletPoint* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8041B970

private:
    const gs::GimmickPoint* mPoint;  // +0xF4
    int mUnkF8;                      // +0xF8
    unsigned char mUnkFC[4];         // +0xFC, unknown
};

}  // namespace gmk

#endif  // GMK_BULLETPOINT_H
