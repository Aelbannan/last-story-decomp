#ifndef GMK_SPARKCUBE_H
#define GMK_SPARKCUBE_H

#include "GimmickCommon.h"

namespace gmk {

struct SparkCubeEffect {
    unsigned char mPad00[0x3D0];
};

struct SparkCubeColli {
    unsigned char mPad00[0x88];
};

struct SparkCubePartB {
    unsigned char mPad00[0x0C];
};

class SparkCube : public GimmickCommon {
public:
    virtual int Slot21();
    virtual bool Slot22();

    // Public: mUnk920 is cleared by the code at 0x80352E44.
    SparkCubeEffect mFieldF4;    // +0xF4
    SparkCubeEffect mField4C4;   // +0x4C4
    int mField894;               // +0x894
    SparkCubeColli mSub898;      // +0x898
    float mUnk920;               // +0x920
    float mUnk924;               // +0x924
    SparkCubePartB mPartB928[5]; // +0x928
};

} // namespace gmk

#endif // GMK_SPARKCUBE_H
