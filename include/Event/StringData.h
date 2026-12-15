#pragma once
#ifndef EVENT_STRINGDATA_H
#define EVENT_STRINGDATA_H

#include "Event/CommonData.h"

namespace Event {
class StringData : public CommonData {
public:
    virtual int check() const;
    virtual void release();
    virtual void load();
};
}  // namespace Event

#endif  // EVENT_STRINGDATA_H
