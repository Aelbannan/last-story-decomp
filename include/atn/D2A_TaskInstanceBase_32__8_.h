#ifndef ATN_D2A_TASKINSTANCEBASE_32__8__H
#define ATN_D2A_TASKINSTANCEBASE_32__8__H

#include "atn/D2A_Task.h"

struct D2A_InstanceEntryA_32_8 {
    unsigned char mType;       // +0x00
    unsigned char mFlag;       // +0x01
    unsigned char mPad02[2];   // +0x02
    int mField04;              // +0x04
    float mField08;            // +0x08
};

struct D2A_InstanceEntryB_32_8;

struct D2A_InstanceElem_32_8 {
    unsigned int mField00;     // +0x00
    unsigned int mField04;     // +0x04
    unsigned int mField08;     // +0x08
    unsigned int mField0C;     // +0x0C
    ~D2A_InstanceElem_32_8();
};

struct D2A_InstanceElemArray_32_8 {
    int mCount;                            // +0x00
    D2A_InstanceElem_32_8 mItems[8];       // +0x04
};

struct D2A_InstanceContainerB_32_8 {
    D2A_InstanceElemArray_32_8 mInner;     // +0x00
};

struct D2A_InstanceList_32_8 {
    int mField0;
    atn::D2A_Task* mTask;
    int mRefCount;
};

struct D2A_InstanceListGlobal_32_8 {
    unsigned int mCount;
    D2A_InstanceList_32_8 mEntries[256];
};

namespace atn {
class D2A_TaskInstanceTask : public Task {
};

class D2A_TaskInstanceBase_32__8_ : public D2A_TaskInstanceTask {
public:
    virtual ~D2A_TaskInstanceBase_32__8_();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    // Store a variable for the task by the CRC of its name. The names of these methods are unknown.
    void fn_801F6C80(const char* name, float value);             // 0x801F6C80, float (entry type 0)
    void fn_801F6D7C(const char* name, float value, int index);  // 0x801F6D7C, one component of a position (type 1)
    void fn_801F837C(const char* name, const wchar_t* text);     // 0x801F837C, text
    void fn_801F6A98();                                          // 0x801F6A98, passes them on to the task

private:
    D2A_Task* volatile mTask;                                // +0x48
    unsigned char mField4C;                         // +0x4C
    unsigned char mField4D;                         // +0x4D
    unsigned char mField4E;                         // +0x4E
    unsigned char mPad4F;                           // +0x4F
    float mTimer;                                   // +0x50
    float mStep;                                    // +0x54
    unsigned int mCountA;                           // +0x58
    D2A_InstanceEntryA_32_8 mEntriesA[32];          // +0x5C
    D2A_InstanceContainerB_32_8 mContainerB;        // +0x1DC
};
}  // namespace atn

#endif  // ATN_D2A_TASKINSTANCEBASE_32__8__H
