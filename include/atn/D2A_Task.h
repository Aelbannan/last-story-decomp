#ifndef ATN_D2A_TASK_H
#define ATN_D2A_TASK_H

#include "atn/D2ARect.h"
#include "atn/LoadHandle.h"
#include "atn/SimpleVector.h"
#include "atn/Task.h"

// crc32__3atnFPCc: names inside a layout are stored as the CRC-32 of the text.
extern "C" unsigned int fn_800DC6B4(const char* name);

namespace atn {

class D2A_Task;

namespace d2a {

// Animated variables of a layout. The class names, the six lists and their order come from
// LastWorld_tools.rso (the last VarBase<...> template argument is the list number).
struct VarFloat;
struct VarPos;
struct VarColor;
struct VarUv;
struct VarString;
struct VarInt;

class VarManager;

}  // namespace d2a
}  // namespace atn

extern "C" {
atn::D2ARect fn_801F4E8C(atn::D2A_Task* task, unsigned int crc);
atn::d2a::VarString* fn_801FEC74(atn::d2a::VarManager* vars, const char* name);
// SetVariablePosCrc__Q33atn3d2a10VarManagerFUifi
void fn_801FED24(atn::d2a::VarManager* vars, unsigned int crc, float value, int index);
// SetVariableStringCrc__Q33atn3d2a10VarManagerFUiPCw
void fn_801FEE08(atn::d2a::VarManager* vars, unsigned int crc, const wchar_t* text);
}

namespace atn {
namespace d2a {

// sizeof 0x48.
class VarManager {
public:
    VarString* GetVariableString(const char* name) { return fn_801FEC74(this, name); }
    void SetVariablePos(const char* name, float value, int index) {
        fn_801FED24(this, fn_800DC6B4(name), value, index);
    }
    void SetVariableString(const char* name, const wchar_t* text) {
        fn_801FEE08(this, fn_800DC6B4(name), text);
    }

private:
    SimpleVector<VarFloat*> mFloats;    // +0x00
    SimpleVector<VarPos*> mPositions;   // +0x0C, searched by 0x801FED24
    SimpleVector<VarColor*> mColors;    // +0x18
    SimpleVector<VarUv*> mUvs;          // +0x24
    SimpleVector<VarString*> mStrings;  // +0x30, searched by 0x801FEC74 and 0x801FEE08
    SimpleVector<VarInt*> mInts;        // +0x3C
};

}  // namespace d2a

class D2A_Data {
public:
    virtual ~D2A_Data();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();

    unsigned char mPad04[0x0C]; // +0x04..+0x0F
    d2a::VarManager mVars;      // +0x10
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
    // Resumes a layout at the given speed. Inlined everywhere (0x804AC96C has the same code).
    static void Play(D2A_Task* task, float step, int loop) {
        if (task != 0) {
            task->SetTaskPause(0);
            task->mTimerStep = step;
            task->mFieldFC.mBits.mFlag28 = loop;
        }
    }
    D2ARect GetRect(const char* name) { return fn_801F4E8C(this, fn_800DC6B4(name)); }
    void SetFlag4() { mFlags |= 4; }
    void ClearFlag4() { mFlags &= ~4; }
    float GetTimer() const { return mTimer; }
    void SetTimer(float timer) { mTimer = timer; }
    void SetTimerStep(float step) { mTimerStep = step; }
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
