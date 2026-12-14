#ifndef GIMMICKCOMMON_H
#define GIMMICKCOMMON_H

#include "atn/Task.h"

struct __declspec(align(8)) FloatPair {
    float x;
    float y;
};

struct FloatVec3 {
    FloatPair xy;
    float z;
};

namespace Event {

class PoseObj {
public:
    virtual ~PoseObj();

    unsigned int mField04;  // +0x04
    int mField08;           // +0x08
    FloatVec3 mVec0C;     // +0x0C
    float mFloats18[6];     // +0x18
    float mVec30[3];        // +0x30
    int mField3C;           // +0x3C
    int mField40;           // +0x40
    int mField44;           // +0x44
    int mField48;           // +0x48
    int mField4C;           // +0x4C
};

} // namespace Event

struct GimmickParam16 {
    int mField00;
    int mField04;
    int mField08;
    int mField0C;
    int mField10;
    float mFloat14;
    float mFloat18;
    float mFloat1C;
};

class GimmickCommon : public atn::Task {
public:
    GimmickCommon(atn::Task* parent, int id, int field4C);
    virtual ~GimmickCommon();

    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual int Slot12();
    virtual void Slot13();
    virtual int Slot14(int* arg);
    virtual int Slot15();
    virtual void Slot16(GimmickParam16* param);
    virtual void Slot17();
    virtual int Slot18();
    virtual int Slot19();
    virtual int Slot20();
    virtual int Slot21();
    virtual bool Slot22();
    virtual int Slot23();
    virtual void Slot24();
    virtual void Slot25(atn::Task* arg);
    void UpdateCommonEffect(atn::Task* obj, int flag);
    virtual void Slot26(int arg);

protected:
    int CheckCommonState();
    int CheckCommonTask();
    void MakeNameKey(char* buf);

    int mId;             // +0x48
    int mField4C;        // +0x4C
    int mField50;        // +0x50
    int mState;          // +0x54
    int mField58;        // +0x58
    int mField5C;        // +0x5C
    Event::PoseObj mPoseObj; // +0x60
    unsigned char mSubB0[0x34]; // +0xB0
    int* mFieldE4;       // +0xE4
    int mFieldE8;        // +0xE8
    int mFieldEC;        // +0xEC
    atn::Task* mFieldF0; // +0xF0
};

#endif // GIMMICKCOMMON_H
