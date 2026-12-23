#pragma once
#ifndef EVENT_COMMONDATA_H
#define EVENT_COMMONDATA_H

#include "MapPartsCommon.h"
#include "atn/Task.h"

#include "PlacementNew.h"

#include "std/basic_string.h"

namespace Event {

typedef std::string String;

class Sequence;

// One resource of a sequence, sizeof 0x18.
class CommonData {
public:
    // Inlined in every function that adds a resource (0x80576F74).
    CommonData(Sequence* owner, const char* name, int id) : mOwner(owner), mName(name), mUnk14(id) {}

    virtual void load();
    virtual void release();
    virtual int check() const;

    const String& GetName() const { return mName; }
    void SetName(const String& name) { mName = name; }  // inlined at 0x80577578
    int GetUnk14() const { return mUnk14; }

    Sequence* mOwner;  // +0x04
    String mName;      // +0x08
    int mUnk14;  // +0x14: number that event actions look this up by (0x8055A404 for Actor)
};

}  // namespace Event

#endif  // EVENT_COMMONDATA_H
