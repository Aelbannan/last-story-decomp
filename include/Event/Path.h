#pragma once
#ifndef EVENT_PATH_H
#define EVENT_PATH_H

#include "Event/CommonData.h"
#include "Unk8032AF90.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace Event {
// Point of a path, sizeof 0x10. The class name is in LastWorld_tools.rso.
struct Point {
    atn::Vector3 mPosition;  // +0x00
    float mUnk0C;            // +0x0C
};

// Way through a list of points, sizeof 0x84.
class Path : public CommonData {
public:
    Path(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), mUnk18(1) {}

    virtual int check() const;
    virtual void release();
    virtual void load();

    void SetUnk1C(const char* text) { mUnk1C = text; }  // inlined at 0x8057B03C

    int mUnk18;                  // +0x18: starts as 1, then a number of the chunk PATH
    String mUnk1C;               // +0x1C: string of the chunk PANA
    std::vector<Point> mPoints;  // +0x28
    Unk8032AF90 mCurve;          // +0x34: made from the points (0x80548760)
};
}  // namespace Event

#endif  // EVENT_PATH_H
