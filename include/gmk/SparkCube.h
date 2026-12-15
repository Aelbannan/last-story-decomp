#ifndef GMK_SPARKCUBE_H
#define GMK_SPARKCUBE_H

#include "GimmickCommon.h"

namespace gmk {

struct SparkCubeEffect {
    unsigned char mPad00[0x3D0];
};

struct SparkCubeColli {
    unsigned char mPad00[0x90];
};

struct SparkCubePartB {
    unsigned char mPad00[0x0C];
};

class SparkCube : public GimmickCommon {
public:
    virtual int Slot21();
    virtual bool Slot22();

private:
    SparkCubeEffect mFieldF4;    // +0xF4
    SparkCubeEffect mField4C4;   // +0x4C4
    int mField894;               // +0x894
    SparkCubeColli mSub898;      // +0x898
    SparkCubePartB mPartB928[5]; // +0x928
};

} // namespace gmk

#endif // GMK_SPARKCUBE_H
