#pragma once
#ifndef GMK_MEETINGSPOT_H
#define GMK_MEETINGSPOT_H

#include "GimmickCommon.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x118 (allocation in 0x803FC8D8). Vtable 0x8078CFE8.
class MeetingSpot : public GimmickCommon {
public:
    MeetingSpot(atn::Task* parent, const gs::GimmickPoint* point)
        : GimmickCommon(parent, point->mGimmickId, point->mNo),
          mPoint(point),
          mUnk10C(0) {
        mState = 0;
        mLoadState = 1;
        for (int i = 0; i < 2; i++) {
            mUnkF8[i] = 0;
            mUnk100[i] = 0;
        }
    }
    virtual ~MeetingSpot();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();

    static MeetingSpot* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x803FC8D8

private:
    // Inlined into SetState; the name is descriptive.
    void SetCharaMotion(int index, int motionNo, float frame, int loop);
    CharaTask* FindNpc(CharaTask* exclude);      // 0x803FD0A0, name descriptive
    void SetState(int state);                    // 0x803FD328, name descriptive

    const gs::GimmickPoint* mPoint;  // +0xF4
    CharaTask* mUnkF8[2];            // +0xF8
    CharaTask* mUnk100[2];           // +0x100
    int mUnk108;                     // +0x108
    int mUnk10C;                     // +0x10C
    int mUnk110;                     // +0x110
    unsigned char mUnk114[4];        // +0x114, unknown
};

}  // namespace gmk

#endif  // GMK_MEETINGSPOT_H
