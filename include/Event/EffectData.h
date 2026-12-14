#pragma once
#ifndef EVENT_EFFECTDATA_H
#define EVENT_EFFECTDATA_H

#include "Event/CommonData.h"

namespace Event {
class EffectData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check();
};
}  // namespace Event

#endif  // EVENT_EFFECTDATA_H
