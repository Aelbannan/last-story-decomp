#ifndef GMK_DOORSEAL_H
#define GMK_DOORSEAL_H

#include "GimmickCommon.h"

namespace gmk {

struct DoorSealHandle {
    unsigned char mPad00[8];
};

struct DoorSealModel {
    unsigned char mPad00[4];   // +0x00
    unsigned int mField04;     // +0x04
    unsigned char mVec08[0x30]; // +0x08
    unsigned char mPad38[0x1FC]; // +0x38
    float mField234;           // +0x234
    float mField238;           // +0x238
    unsigned char mPad23C[0x194]; // +0x23C
};

struct DoorSealColli {
    int mField00;              // +0x00
    int mField04;              // +0x04
    int mField08;              // +0x08
    unsigned char mPad0C[0x30]; // +0x0C
    DoorSealHandle mHandle;    // +0x3C
    int mField44;              // +0x44
    float mVec48[12];          // +0x48
    unsigned char mPad78[0x10]; // +0x78
};

struct DoorSealPartB {
    int mField00;              // +0x00
    DoorSealHandle mHandle;    // +0x04
};

class DoorSeal : public GimmickCommon {
public:
    virtual ~DoorSeal();
    virtual bool Query();
    virtual void Draw();
    virtual bool Slot5();
    virtual int Slot12();
    virtual void Slot26(int arg);

private:
    DoorSealModel mFieldF4;      // +0xF4
    DoorSealModel mField4C4;     // +0x4C4
    DoorSealColli mSub894;       // +0x894
    DoorSealPartB mPartB91C;     // +0x91C
};

} // namespace gmk

#endif // GMK_DOORSEAL_H
