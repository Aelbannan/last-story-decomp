#pragma once
#ifndef EVENT_DUMMYDATA_H
#define EVENT_DUMMYDATA_H

#include "Event/CommonData.h"
#include "atn/Matrix3x4.h"

namespace Event {
class DummyData : public CommonData {
public:
    DummyData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id) { mMatrix.SetIdentity(); }

    virtual int check() const;
    virtual void release();
    virtual void load();

private:
    atn::Matrix3x4 mMatrix;  // +0x18: starts as the identity (0x80578F58)
};
}  // namespace Event

#endif  // EVENT_DUMMYDATA_H
