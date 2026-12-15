#ifndef ATN_D2A_TASK_H
#define ATN_D2A_TASK_H

#include "atn/LoadHandle.h"
#include "atn/Task.h"

namespace atn {

class D2A_Data {
public:
    virtual ~D2A_Data();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();

    unsigned char mPad04[0x0C]; // +0x04..+0x0F
    unsigned char mSub10[0x48]; // +0x10..+0x57
    float mField58;             // +0x58
    float mField5C;             // +0x5C
    unsigned char mPad60[0x48]; // +0x60..+0xA7
};

class D2A_TaskHandle : public LoadHandle {
public:
    virtual ~D2A_TaskHandle() {}
    virtual void VFunc01(const char* name) {}
};

struct D2A_TaskGlobal {
    unsigned char mPad00[0x168];
    int mField168;                    // +0x168
    unsigned char mPad16C[0x3C];
    atn::Task* mTask1A8;              // +0x1A8
    atn::Task* mTask1AC;              // +0x1AC
};

struct D2A_DrawContext {
    unsigned char mPad00[0xA0];
    int mFieldA0;                     // +0xA0
};

union D2A_TaskFlags {
    unsigned int mRaw;
    struct {
        int mFlag31 : 1;
        int mFlag30 : 1;
        int mFlag29 : 1;
        int mFlag28 : 1;
        int mFlag27 : 1;
        int mRest : 27;
    } mBits;
};

class D2A_Task : public Task {
public:
    virtual ~D2A_Task();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    void AdvanceTimer();
    void SetFlag4() { mFlags |= 4; }
    D2A_Data mData;              // +0x48

private:
    D2A_TaskHandle mHandle;      // +0xF0
    int mState;                  // +0xF8
    D2A_TaskFlags mFieldFC;      // +0xFC
    float mTimer;                // +0x100
    float mTimerStep;            // +0x104
    int mField108;               // +0x108
};

}  // namespace atn

#endif  // ATN_D2A_TASK_H
