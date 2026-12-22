#ifndef GMK_RAINDROPS_H
#define GMK_RAINDROPS_H

#include "gmk/PlayEffectPart.h"

namespace gmk {

class RainDrops;

struct RainDropsElem : atn::EfpFile {
    ~RainDropsElem();
};

extern "C" void fn_800EF73C(RainDropsElem* elem, int flag);
extern "C" void __destroy_arr(RainDropsElem* elems, void (*destroyElem)(RainDropsElem*, int), int elemSize, int count);

class RainDropsTask : public atn::Task {
    friend class RainDrops;
public:
    unsigned char mPad48[8];   // +0x48
    int mField50;              // +0x50
    unsigned char mField54[0x30]; // +0x54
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
struct RainDropsParamUnused { int a; int b; float c; float d; float e; float f; };

extern "C" void fn_80232B7C(GimmickCommon* self, int state);
extern "C" void PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(PlayEffectGlobal* globalObj, RainDropsElem* elem, atn::Task* task, int b, float* vecA, float* vecB, float* color, int c, int d, int e, float pitch);

struct RainDropsContainer {
    RainDropsElem mItems[9];
};

class RainDrops : public GimmickCommon {
public:
    RainDrops(atn::Task* parent, int id, int field4C);
    ~RainDrops();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int Slot14(int* arg);

private:
    int mPrevState;              // +0xF4
    RainDropsElem mItems[9];     // +0xF8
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
