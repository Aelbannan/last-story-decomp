#ifndef GMK_PLAYEFFECT_H
#define GMK_PLAYEFFECT_H

#include "GimmickCommon.h"
#include "atn/SoundHandle.h"
#include "gmk/PlayEffectPart.h"

namespace gmk {

class PlayEffect : public GimmickCommon {
public:
    PlayEffect(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no), mFieldF4(0), mField170(1), mModel(0) {
        mState = 0;
    }
    virtual ~PlayEffect();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot26(int state);

    static PlayEffect* SetTask(atn::Task* parent, int id, int no);

private:
    void UpdateEffect(int mode);

    int mFieldF4;                    // +0xF4
    PlayEffectElem mItems[2];         // +0xF8
    atn::SoundHandle mSound;         // +0x168
    unsigned int mFlags16C;          // +0x16C, 1: EFF_REFLECT; not set by the constructor
    int mField170;                   // +0x170
    atn::Model* mModel;              // +0x174
};

} // namespace gmk

#endif // GMK_PLAYEFFECT_H
