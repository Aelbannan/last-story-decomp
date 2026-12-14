#ifndef GMK_RAINDROPS_H
#define GMK_RAINDROPS_H

#include "GimmickCommon.h"

namespace gmk {

class RainDrops;
struct PlayEffectGlobal {
    unsigned char mPad00[0xB8];
    int mFieldB8; // +0xB8
};

extern PlayEffectGlobal* gPlayEffectGlobal;
void BeginPlayEffect(PlayEffectGlobal* global, GimmickCommon* self, int a, int b);

struct RainDropsElem {
    int IsActiveB();
    int mField00; // +0x00
    unsigned char mPad04[8];
};

void DestroyRainDropsElem(RainDropsElem* elem);

extern "C" void __destroy_arr(RainDropsElem* elems, void (*destroyElem)(RainDropsElem*), int elemSize, int count);

class RainDropsTask : public atn::Task {
    friend class RainDrops;
};

struct RainDropsSub {
    unsigned int mField00;
    unsigned int mField04;
};

struct RainDropsParam {
    int mField00;
    int mField04;
    float mFloat08;
    float mFloat0C;
    float mFloat10;
    float mFloat14;
};

void RainDropsOnState(GimmickCommon* self, int state);
void PlayRainDropsEffect(PlayEffectGlobal* globalObj, RainDropsElem* elem, int a, int b, float* vecA, float* vecB, RainDropsParam* param, int flag, float pitch);

struct RainDropsContainer {
    ~RainDropsContainer() {
        __destroy_arr(mItems, &DestroyRainDropsElem, 0xC, 9);
    }

    RainDropsElem mItems[9];
};

class RainDrops : public GimmickCommon {
public:
    RainDrops(atn::Task* parent, int id, int field4C);
    virtual ~RainDrops();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int Slot14(int* arg);

private:
    int mPrevState;              // +0xF4
    RainDropsContainer mContainer; // +0xF8
    RainDropsTask* mPtrArray[9]; // +0x164
    unsigned char mPad188[0x424];
    int mField60C;               // +0x60C
    int mCount610;               // +0x610
    unsigned char mPad614[0xC];
    float mVec620[3];            // +0x620
    float mFloat62C;             // +0x62C
    RainDropsTask* mModel;       // +0x630
    RainDropsSub mSub;           // +0x634
    int mField638;               // +0x638
};

} // namespace gmk

#endif // GMK_RAINDROPS_H
