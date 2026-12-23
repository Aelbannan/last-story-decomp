#ifndef ATN_D2A_TASK_H
#define ATN_D2A_TASK_H

#include "atn/D2ARect.h"
#include "atn/LoadHandle.h"
#include "atn/SimpleVector.h"
#include "atn/Task.h"
#include "atn/Crc.h"
#include "atn/Vector4.h"

// crc32__3atnFPCc: names inside a layout are stored as the CRC-32 of the text.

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
// Sets the five components of a position variable.
void fn_801F4728(atn::D2A_Task* task, const char* name, const atn::D2ARect* rect);
// Sets a string variable to a number. A positive width pads it with spaces, a negative one with zeros.
// Sets the four components of a texture coordinate variable (0x801FED70 with index 0 to 3).
void fn_801F48C8(atn::D2A_Task* task, const char* name, const atn::Vector4* uv);
void fn_801F4CB4(atn::D2A_Task* task, const char* name, int value, int width);
atn::d2a::VarString* fn_801FEC74(atn::d2a::VarManager* vars, const char* name);
}

namespace atn {
namespace d2a {

// sizeof 0x48.
class VarManager {
public:
    VarString* GetVariableString(const char* name) { return fn_801FEC74(this, name); }
    // The index selects a component: x or y, or r, g, b, a. Unknown names are ignored.
    void SetVariableFloatCrc(unsigned int crc, float value);             // 0x801FECE0
    void SetVariablePosCrc(unsigned int crc, int index, float value);    // 0x801FED24
    void SetVariableColorCrc(unsigned int crc, int index, float value);  // 0x801FEDBC
    void SetVariableStringCrc(unsigned int crc, const wchar_t* text);    // 0x801FEE08

    // Inlined everywhere; the names are descriptive.
    void SetVariableFloat(const char* name, float value) { SetVariableFloatCrc(atn::crc32(name), value); }
    void SetVariablePos(const char* name, float value, int index) {
        SetVariablePosCrc(atn::crc32(name), index, value);
    }
    void SetVariableString(const char* name, const wchar_t* text) {
        SetVariableStringCrc(atn::crc32(name), text);
    }

private:
    SimpleVector<VarFloat*> mFloats;    // +0x00
    SimpleVector<VarPos*> mPositions;   // +0x0C, searched by 0x801FED24
    SimpleVector<VarUv*> mUvs;          // +0x18, searched by 0x801FED70
    SimpleVector<VarColor*> mColors;    // +0x24, searched by 0x801FEDBC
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
    // Draws the layout; the argument is 1 when an instance draws a shared layout. The name is unknown.
    void fn_801F465C(int arg0);                                          // 0x801F465C

    // Creates a layout task; the name is that of the layout file.
    static D2A_Task* SetTask(Task* parent, const char* name, int flag);  // 0x801F3FF8
    void SetVColor(const char* name, unsigned int argb);                 // 0x801F4998
    void SetVColorRGB(const char* name, float r, float g, float b);      // 0x801F4AA0
    void SetVString(const char* name, const char* text);                 // 0x801F4C14

    // Resumes a layout at the given speed. Inlined everywhere (0x804AC96C has the same code).
    static void Play(D2A_Task* task, float step, int loop) {
        if (task != 0) {
            task->SetTaskPause(0);
            task->mTimerStep = step;
            task->mFieldFC.mBits.mFlag28 = loop;
        }
    }
    D2ARect GetRect(const char* name) { return fn_801F4E8C(this, atn::crc32(name)); }
    void SetFlag4() { mFlags |= 4; }
    void ClearFlag4() { mFlags &= ~4; }
    float GetTimer() const { return mTimer; }
    void SetTimer(float timer) { mTimer = timer; }
    void SetTimerStep(float step) { mTimerStep = step; }
    void SetLoop(int loop) { mFieldFC.mBits.mFlag28 = loop; }
    float GetLastFrame() const { return mData.mField58; }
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
