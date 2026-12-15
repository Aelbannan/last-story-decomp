#ifndef GMK_PLAYEFFECT_H
#define GMK_PLAYEFFECT_H

#include "GimmickCommon.h"
#include "gmk/PlayEffectPart.h"

namespace gmk {

void DestroyPlayEffectElem(PlayEffectElem* elem);

struct PlayEffectContainer;
extern "C" void __destroy_arr(PlayEffectContainer* container, void (*destroyElem)(PlayEffectElem*), int elemSize, int count);

struct PlayEffectContainer {

    PlayEffectElem mItems[2]; // +0x00
};

void DestroyPlayEffectSub(PlayEffectSub* sub, int flag);

struct PlayEffectDrawGlobal {
    unsigned char mPad00[0x74];
    int mField74; // +0x74
};

extern PlayEffectDrawGlobal* gPlayEffectDrawGlobal;

int CheckEffectActive(atn::Task* obj);
void DrawPlayEffect(GimmickCommon* self, PlayEffectDrawGlobal* global);

class PlayEffect : public GimmickCommon {
public:
    PlayEffect(atn::Task* parent, int id, int field4C);
    virtual ~PlayEffect();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int Slot14(int* arg);
    virtual void Slot26(int arg);

private:
    void UpdateEffect(int mode);

    int mFieldF4;                    // +0xF4
    PlayEffectContainer mContainer;  // +0xF8
    PlayEffectSub mSub;              // +0x168
    int mField170;                   // +0x170
    atn::Task* mEffect;              // +0x174
};

} // namespace gmk

#endif // GMK_PLAYEFFECT_H
