#pragma once
#ifndef EVENT_EFFECTDATA_H
#define EVENT_EFFECTDATA_H

#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "Event/CommonData.h"

namespace Event {

class EffectData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

private:
    union {
        atn::EfpFile* mEfp; // mType 1, ".efp"
        atn::EffFile* mEff; // mType 2, ".eff"
    };
    int mType;
};

}  // namespace Event

#endif  // EVENT_EFFECTDATA_H
