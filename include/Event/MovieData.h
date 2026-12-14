#pragma once
#ifndef EVENT_MOVIEDATA_H
#define EVENT_MOVIEDATA_H

#include "Event/CommonData.h"

namespace Event {
class MovieData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check();
};
}  // namespace Event

#endif  // EVENT_MOVIEDATA_H
