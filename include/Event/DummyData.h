#pragma once
#ifndef EVENT_DUMMYDATA_H
#define EVENT_DUMMYDATA_H

#include "Event/CommonData.h"

namespace Event {
class DummyData : public CommonData {
public:
    virtual int check() const;
    virtual void release();
    virtual void load();
};
}  // namespace Event

#endif  // EVENT_DUMMYDATA_H
