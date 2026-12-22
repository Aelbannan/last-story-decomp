#ifndef GMK_DOORSEAL_H
#define GMK_DOORSEAL_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"

namespace gmk {

class DoorSeal : public GimmickCommon {
public:
    virtual ~DoorSeal();
    virtual bool Query();
    virtual void Draw();
    virtual bool Slot5();
    virtual atn::Model* GetCurrentModel();
    virtual void Slot26(int state);

private:
    atn::Model mModel;           // +0xF4, shown while the state is 1
    atn::Model mModel4C4;        // +0x4C4
    atn::ColliObject mColli;     // +0x894
    atn::EfpFile mEfp;           // +0x91C
};

} // namespace gmk

#endif // GMK_DOORSEAL_H
