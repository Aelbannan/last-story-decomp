#pragma once
#ifndef EVENT_PATH_H
#define EVENT_PATH_H

#include "Event/CommonData.h"

namespace Event {
class Path : public CommonData {
public:
    virtual int check() const;
    virtual void release();
    virtual void load();
};
}  // namespace Event

#endif  // EVENT_PATH_H
