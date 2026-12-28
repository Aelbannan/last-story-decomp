#pragma once
#ifndef GMK_DOORSEAL_H
#define GMK_DOORSEAL_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"

namespace gmk {

class DoorSeal : public GimmickCommon {
public:
    DoorSeal(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no), mModel(8, 0x20), mModelAfter(8, 0x20) {
        mState = 0;
    }
    virtual ~DoorSeal();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool IsLoadingResource();
    virtual void ParseFile();
    virtual void Start();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void SetGimmickState(int state);

    static DoorSeal* SetTask(atn::Task* parent, int id, int no);

private:
    atn::Model mModel;           // +0xF4, shown while the state is 1
    atn::Model mModelAfter;      // +0x4C4
    atn::ColliObject mColli;     // +0x894
    atn::EfpFile mEfp;           // +0x91C
};

} // namespace gmk

#endif // GMK_DOORSEAL_H
