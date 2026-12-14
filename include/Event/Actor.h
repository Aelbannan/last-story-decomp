// Auto-generated scaffold for Event::Actor
// primary vtable: 0x80775A28  (3 virtuals)
// base:    Event::CommonData
#pragma once
#ifndef SCAFFOLD_EVENT_ACTOR
#define SCAFFOLD_EVENT_ACTOR

#include "Event/CommonData.h"

namespace Event {
struct ActorNameString {
    union {
        int mWord0;
        unsigned char mLength;
        char mInlineA[4];
    };
    union {
        int mCapacity;
        char mInlineB[4];
    };
    union {
        char* mPtr;
        char mInlineC[4];
    };
    int GetLength();
    char* GetAt(int index);
    bool Equals(const char* other);
};
struct ActorField4 {
    unsigned char mReserved[0x98];
    int mFlags;
};
struct ActorInner {
    unsigned char mReserved0[0x38];
    int mFlags;
    unsigned char mReserved1[0x70];
    int mFieldAC;
};
struct ActorObject {
    unsigned char mReserved[0x48];
    ActorInner* mInner;
};
struct ActorEquipEntry {
    int mField0;
    int mField4;
};
class Actor : public Event::CommonData {
private:
    ActorField4* mChara;
    ActorNameString mName;
    unsigned char mReserved14[8];
    ActorObject* mObject;
    int mState;
    unsigned char mReserved24[0x88];
    ActorEquipEntry* mEntries;
    int mEntryCount;

public:
    ActorField4* GetChara();
    virtual void vfunc0();
    virtual void vfunc1();
    virtual int vfunc2();
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTOR
