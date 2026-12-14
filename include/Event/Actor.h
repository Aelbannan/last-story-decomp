// Auto-generated scaffold for Event::Actor
// primary vtable: 0x80775A28  (3 virtuals)
#pragma once
#ifndef SCAFFOLD_EVENT_ACTOR
#define SCAFFOLD_EVENT_ACTOR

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
    unsigned int mFlags;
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
struct ActorEquipField {
    unsigned char mReserved[12];
};
struct ActorEquipContext {
    unsigned char mReserved[8];
};
struct ActorEquipValue {
    int mField0;
    int mField4;
};
struct ActorEquipObject {
    unsigned char mReserved0[0x30];
    int mCount;
    unsigned char mReserved1[0x1C];
    ActorEquipContext* mEntries[1];
};
class Actor {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual int vfunc2();
    ActorField4* GetChara();

private:
    ActorField4* mChara;
    ActorNameString mName;
    unsigned char mReserved14[8];
    ActorObject* mObject;
    int mState;
    unsigned char mReserved24[0x88];
    ActorEquipEntry* mEntries;
    int mEntryCount;
    unsigned char mReservedB4[4];
    int mEquipValue0;
    int mEquipValue1;
    int mEquipValue2;
    unsigned char mReservedC4[0x94];
    ActorEquipField mEquipField158;
    ActorEquipField mEquipField164;
    ActorEquipField mEquipField170;
    ActorEquipField mEquipField17C;
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTOR
