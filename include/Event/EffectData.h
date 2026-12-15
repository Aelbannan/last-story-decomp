#pragma once
#ifndef EVENT_EFFECTDATA_H
#define EVENT_EFFECTDATA_H

#include "atn/LoadHandle.h"
#include "Event/CommonData.h"

namespace Event {

struct CommonSubObject : atn::LoadHandle {
    virtual void VFunc01(const char*);
};

struct EffectObject {
    char mPadding0[4];
    CommonSubObject mSub;
};

class EffectData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

private:
    EffectObject* mObject;
    int mType;
};

}  // namespace Event

#endif  // EVENT_EFFECTDATA_H
