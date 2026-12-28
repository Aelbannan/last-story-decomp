#ifndef GMK_INTERACTIONSPOT_H
#define GMK_INTERACTIONSPOT_H

#include "GimmickCommon.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gs {
struct InteractionPoint;
}  // namespace gs

namespace gmk {

// sizeof 0x120 (allocation in 0x80428B0C). Vtable 0x8078E5A8.
class InteractionSpot : public GimmickCommon {
public:
    InteractionSpot(atn::Task* parent, const gs::GimmickPoint* point)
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
    virtual ~InteractionSpot();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();

    static InteractionSpot* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80428B0C

private:
    int GetNearestPoint(const CharaTask* chara) const;
    void SetCharaMotion(int index, int motionNo, float frame, int loop, float blend);  // removed by the linker, see the source
    CharaTask* FindNpc(CharaTask* exclude);      // 0x8042917C, name descriptive
    void SetState(int state);                    // 0x8042952C, name descriptive

    const gs::GimmickPoint* mPoint;         // +0xF4
    CharaTask* mUnkF8[2];                   // +0xF8
    CharaTask* mUnk100[2];                  // +0x100
    int mUnk108;                            // +0x108
    int mUnk10C;                            // +0x10C
    int mUnk110;                            // +0x110
    const gs::InteractionPoint* mUnk114[2]; // +0x114
    int mUnk11C;                            // +0x11C
};

} // namespace gmk

#endif // GMK_INTERACTIONSPOT_H
